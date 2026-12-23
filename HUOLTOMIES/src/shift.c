#include <stdio.h>
#include <string.h>
#include <time.h>
#include "shift.h"
#include "heating.h"

/* Shift: 22:00 -> 06:00. One real second is one game minute (8 min real). */
#define SHIFT_START_MIN  (22 * 60)
#define SHIFT_END_MIN    (SHIFT_ELAPSED_MAX + 1) /* 22:00 -> 06:00 */
#define PUMP_STOP_MIN    240      /* noisy pump stops at 02:00 */
#define PUMP_RESTART_MIN 120      /* time to the next stop after a restart */
#define NO_MORE_STOP     30000    /* fits in 16-bit int */

static unsigned long last_real;
static int time_fast;
static int night;
static int elapsed_min;
static int next_pump_stop;
static int log_opt[SHIFT_TASK_COUNT];
static int report_acked[SHIFT_TASK_COUNT];
static int task_defs[SHIFT_TASK_COUNT];
static int carried[SHIFT_TASK_COUNT];

/* Professionals: order state, schedule, charged price and budget.
   Budget values are long so a save can carry values up to 100000
   even on 16-bit DOS. */
static long budget_left;
static long budget_spent;
static long spent_total;
static int handled_total;
static int order_state[SHIFT_TASK_COUNT];
static int order_arrive[SHIFT_TASK_COUNT];
static int order_finish[SHIFT_TASK_COUNT];
static int order_price[SHIFT_TASK_COUNT];
static int pro_event_pending[SHIFT_TASK_COUNT];

static char text_buf[96];

/* Task titles come from the resident's report, not from the fault. */
static const char *task_titles[SHIFT_TASK_COUNT] = {
    "1. PATTERI ON KYLMA (ASUNTO 12)",
    "2. PATTERIT VIILEITA (ASUNTO 7)",
    "3. KOLINAA SEINAN TAKANA (ASUNTO 9)",
    "4. PATTERIT OVAT KYLMIA (ASUNTO 5)",
    "5. PATTERIT OVAT HAALEITA (ASUNTO 8)",
    "6. LAMMIN VESI ON KYLMAA (ASUNTO 3)"
};

/* Phone reports: arrival time (minutes from 22:00), the resident's
   initial urgency, place and the resident's own words. */
static const int report_min[SHIFT_TASK_COUNT] = { 0, 10, 30, 60, 90, 120 };
static const int report_urg[SHIFT_TASK_COUNT] = {
    SHIFT_URG_NORMAL, SHIFT_URG_NORMAL, SHIFT_URG_NOW, SHIFT_URG_URGENT,
    SHIFT_URG_URGENT, SHIFT_URG_NOW
};
static const char *report_places[SHIFT_TASK_COUNT] = {
    "ASUNTO 12", "ASUNTO 7", "ASUNTO 9", "ASUNTO 5", "ASUNTO 8", "ASUNTO 3"
};
static const char *report_lines[SHIFT_TASK_COUNT][2] = {
    { "OLOHUONEEN PATTERI ON KYLMA.", "MUUT HUONEET OVAT LAMPIA." },
    { "PATTERIT TUNTUVAT VIILEILTA.", "LAMPINTA VETTA TULEE NORMAAALISTI." },
    { "KOVA KOLINA SEINAN TAKAA!", "KOHTA HAJOAA KAIKKI!" },
    { "KAIKKI PATTERIT OVAT KYLMIA.", "NE OLIVAT LAMPIMIA VIELA ALKUILLASTA." },
    { "ULKONA ON KOVA PAKKANEN.", "PATTERIT OVAT VAIN HAALEITA." },
    { "SUIHKUSSA TULEE VAIN KYLMAA VETTA.", "LAMMINVETTA EI TULE OLLENKAAN." }
};
static const char *urgency_texts[4] = {
    "VALITON", "KIIREELLINEN", "NORMAALI", "EI KIIREELLINEN"
};
static const int urgency_colors[4] = { 12, 14, 15, 7 };

static const char *status_texts[6] = {
    "AVOIN", "VALMIS", "KIRJATTU", "LUOVUTETTU", "TILATTU", "HOIDETTU"
};

/* One suitable professional per task. Prices, work times and the
   call-out time are game balance, not real-life cost estimates. */
static const char *pro_names[SHIFT_TASK_COUNT] = {
    "LVI-ASENTAJA", "LVI-ASENTAJA", "LVI-ASENTAJA", "AUTOMAATIOASENTAJA",
    "AUTOMAATIOASENTAJA", "AUTOMAATIOASENTAJA"
};
static const int pro_base_prices[SHIFT_TASK_COUNT] = {
    150, 190, 250, 160, 140, 110
};
static const int pro_work_mins[SHIFT_TASK_COUNT] = {
    60, 120, 150, 60, 60, 45
};
static const char *pro_event_lines[SHIFT_TASK_COUNT][2] = {
    { "PATTERIVENTTIILI AVATTU.", "PATTERI LAMPENEE." },
    { "PAINE LISATTY JA VUOTO ETSITTY.", "PAINE ON NORMAALI." },
    { "PUMPPU KORJATTU.", "AANI ON TASAINEN." },
    { "MENOVEDEN LAMPOTILA-ANTURI VAIHDETTU.", "SAATO TOIMII JALLEEN." },
    { "ULKOLAMPOTILA-ANTURI VAIHDETTU.", "SAATOKAYRA TOIMII JALLEEN." },
    { "KAYTTOVEDEN LAMPOTILA-ANTURI VAIHDETTU.", "LAMMINVESI LAMPENEE." }
};

static void minute_clock_text(int elapsed, char *buf)
{
    int total;

    total = SHIFT_START_MIN + elapsed;
    if (total >= 24 * 60)
        total -= 24 * 60;
    sprintf(buf, "%02d:%02d", total / 60, total % 60);
}

/* A proper handover log isolates the fault and keeps the base price. */
static int task_good_log(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return 0;
    return log_opt[task] >= 0 && shift_log_option_good(task, log_opt[task]);
}

/* The professional has finished the job: repair the fault. */
static void complete_order(int task)
{
    order_state[task] = SHIFT_ORDER_DONE;
    pro_event_pending[task] = 1;
    if (task == 0) {
        heating_open_radiator_valve();
    } else if (task == 1) {
        heating_set_pressure_fault(0);
    } else if (task == 2) {
        heating_set_pump_noise(0);
        heating_set_pump_stopped(0);
        next_pump_stop = NO_MORE_STOP;
    } else if (task == 3) {
        heating_set_supply_sensor_fault(0);
    } else if (task == 4) {
        heating_set_outdoor_sensor_fault(0);
    } else if (task == 5) {
        heating_set_dhw_sensor_fault(0);
    }
}

/* Stop the noisy pump once its time has come. The fault progresses by
   itself; logging or other work does not stop it. */
static void update_faults(void)
{
    int i;

    if (elapsed_min >= next_pump_stop && heating_pump_running()) {
        heating_set_pump_stopped(1);
        next_pump_stop = NO_MORE_STOP;
    }
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        if (order_state[i] == SHIFT_ORDER_ACTIVE &&
            elapsed_min >= order_finish[i])
            complete_order(i);
    }
}

void shift_init(void)
{
    int i;

    /* Six faults at the start of the shift:
       radiator valve closed (from heating_init), low network pressure,
       a noisy circulation pump, a faulty supply temperature sensor, a
       faulty outdoor temperature sensor and a faulty hot water sensor. */
    heating_init();
    heating_set_pressure_fault(1);
    heating_set_pump_noise(1);
    heating_set_supply_sensor_fault(1);
    heating_set_outdoor_sensor_fault(1);
    heating_set_dhw_sensor_fault(1);

    last_real = (unsigned long)time(0);
    time_fast = 0;
    night = 1;
    elapsed_min = 0;
    next_pump_stop = PUMP_STOP_MIN;
    budget_left = SHIFT_BUDGET_START;
    budget_spent = 0;
    spent_total = 0;
    handled_total = 0;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        task_defs[i] = i;
        log_opt[i] = -1;
        report_acked[i] = 0;
        order_state[i] = SHIFT_ORDER_NONE;
        order_arrive[i] = -1;
        order_finish[i] = -1;
        order_price[i] = 0;
        pro_event_pending[i] = 0;
        carried[i] = 0;
    }
}

int shift_time_fast(void)
{
    return time_fast;
}

int shift_time_speed(void)
{
    return time_fast ? SHIFT_TIME_FAST : 1;
}

void shift_toggle_time_fast(void)
{
    time_fast = time_fast ? 0 : 1;
}

/* Advance the clock by real seconds at the current speed. Actions and
   log entries still add their own game minutes via
   shift_advance_minutes(). */
void shift_tick_seconds(int real_seconds)
{
    int add;

    if (real_seconds <= 0 || elapsed_min >= SHIFT_END_MIN)
        return;
    add = real_seconds * (time_fast ? SHIFT_TIME_FAST : 1);
    if (add > SHIFT_END_MIN - elapsed_min)
        add = SHIFT_END_MIN - elapsed_min;
    elapsed_min += add;
    update_faults();
}

void shift_tick(void)
{
    unsigned long now;
    unsigned long secs;

    if (elapsed_min >= SHIFT_END_MIN)
        return;
    now = (unsigned long)time(0);
    secs = now - last_real;
    if (secs == 0)
        return;
    last_real = now;
    shift_tick_seconds((int)secs);
}

void shift_advance_minutes(int minutes)
{
    if (minutes <= 0)
        return;
    elapsed_min += minutes;
    if (elapsed_min > SHIFT_END_MIN)
        elapsed_min = SHIFT_END_MIN;
    update_faults();
}

int shift_minutes_elapsed(void)
{
    return elapsed_min;
}

int shift_minutes_left(void)
{
    return SHIFT_END_MIN - elapsed_min;
}

int shift_is_over(void)
{
    return elapsed_min >= SHIFT_END_MIN;
}

void shift_clock_text(char *buf)
{
    int total;

    total = SHIFT_START_MIN + elapsed_min;
    if (total >= 24 * 60)
        total -= 24 * 60;
    sprintf(buf, "%02d:%02d", total / 60, total % 60);
}

int shift_task_count(void)
{
    return SHIFT_TASK_COUNT;
}

int shift_task_arrived(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return 0;
    return elapsed_min >= report_min[task];
}

int shift_active_count(void)
{
    int i, n;

    n = 0;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i)
        if (shift_task_arrived(i))
            ++n;
    return n;
}

int shift_active_task(int index)
{
    int i, n;

    n = 0;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        if (!shift_task_arrived(i))
            continue;
        if (n == index)
            return i;
        ++n;
    }
    return -1;
}

int shift_report_minute(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return 0;
    return report_min[task];
}

void shift_report_time_text(int task, char *buf)
{
    int total;

    if (task < 0 || task >= SHIFT_TASK_COUNT) {
        strcpy(buf, "--:--");
        return;
    }
    total = SHIFT_START_MIN + report_min[task];
    if (total >= 24 * 60)
        total -= 24 * 60;
    sprintf(buf, "%02d:%02d", total / 60, total % 60);
}

const char *shift_report_place(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return "";
    return report_places[task];
}

const char *shift_report_line(int task, int line)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT || line < 0 || line > 1)
        return "";
    return report_lines[task][line];
}

int shift_task_urgency(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return SHIFT_URG_NORMAL;
    return report_urg[task];
}

const char *shift_urgency_text(int urgency)
{
    if (urgency < 0 || urgency > SHIFT_URG_LOW)
        return "";
    return urgency_texts[urgency];
}

int shift_urgency_color(int urgency)
{
    if (urgency < 0 || urgency > SHIFT_URG_LOW)
        return 7;
    return urgency_colors[urgency];
}

int shift_pending_report(void)
{
    int i;

    for (i = SHIFT_TASK_COUNT - 1; i >= 0; --i)
        if (shift_task_arrived(i) && !report_acked[i])
            return i;
    return -1;
}

void shift_ack_report(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return;
    report_acked[task] = 1;
}

const char *shift_task_title(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return "";
    return task_titles[task];
}

int shift_log_option_count(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return 0;
    return 2;
}

const char *shift_log_option_text(int task, int opt)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT || opt < 0 || opt > 1)
        return "";
    if (task == 0) {
        if (heating_radiator_heats()) {
            if (opt == 0)
                return "PATTERI KUNNOSSA, ASUNTO 12.";
            return "PATTERIVENTTIILI AVATTU. PATTERI ALKAA LAMPETA. VALMIS.";
        }
        if (opt == 0)
            return "PATTERI KYLMA, ASUNTO 12.";
        return "PATTERI KYLMA, ASUNTO 12. VENTTIILI TODENNAKOISESTI KIINNI. AVAA PATTERIVENTTIILI.";
    }
    if (task == 1) {
        if (opt == 0)
            return "VERKON PAINE ALHAALLA.";
        return "PAINE 0.7 BAR, PAINEHALYTYS. EI NAHTAVAA VUOTOA. LISAA VETTA JA ETSI VUOTO.";
    }
    if (task == 3) {
        if (opt == 0)
            return "MENOVEDEN LAMPOTILA-ANTURI NAYTTAA VIRHEELLISESTI.";
        return "AUTOMAATIO NAYTTAA MENOVETTA 45 C, MITTARI 22 C. ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA.";
    }
    if (task == 4) {
        if (opt == 0)
            return "ULKOLAMPOTILA-ANTURI NAYTTAA +10 C.";
        return "ULKOLAMPO +10 C, PATTERIT HAALEITA. ULKOLAMPOTILA-ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA.";
    }
    if (task == 5) {
        if (opt == 0)
            return "LAMMIN KAYTTOVESI ON KYLMAA.";
        return "KAYTTOVESI 22 C, AUTOMAATIO 58 C. ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA.";
    }
    if (opt == 0)
        return "PUMPPU PITAA KOLINAA.";
    if (!heating_pump_running())
        return "PUMPPU SEISOO, KAYNNISTETTY UUDELLEEN. PITAA KOLINAA. TILAA ASENTAJA.";
    return "PUMPPU PITAA KOLINAA. TILAA ASENTAJA SEURAAVAAN VUOROON.";
}

int shift_log_option_minutes(int task, int opt)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT || opt < 0 || opt > 1)
        return 0;
    return (opt == 0) ? 1 : 3;
}

int shift_log_option_good(int task, int opt)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT || opt < 0 || opt > 1)
        return 0;
    if (opt == 1)
        return 1;
    /* A short note is enough when the radiator is already fixed. */
    if (task == 0 && heating_radiator_heats())
        return 1;
    return 0;
}

void shift_log_task(int task, int opt)
{
    int minutes;

    if (task < 0 || task >= SHIFT_TASK_COUNT || opt < 0 || opt > 1)
        return;
    log_opt[task] = opt;
    minutes = shift_log_option_minutes(task, opt);
    shift_advance_minutes(minutes);
}

int shift_task_logged(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return 0;
    return log_opt[task] >= 0;
}

const char *shift_task_log_text(int task)
{
    if (!shift_task_logged(task))
        return "";
    return shift_log_option_text(task, log_opt[task]);
}

int shift_task_status(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return SHIFT_TASK_OPEN;
    if (order_state[task] == SHIFT_ORDER_DONE)
        return SHIFT_TASK_PRO;
    if (task == 0 && heating_radiator_heats())
        return SHIFT_TASK_DONE;
    if (order_state[task] == SHIFT_ORDER_ACTIVE)
        return SHIFT_TASK_ORDERED;
    if (log_opt[task] < 0)
        return SHIFT_TASK_OPEN;
    return shift_log_option_good(task, log_opt[task]) ?
           SHIFT_TASK_HANDED : SHIFT_TASK_LOGGED;
}

const char *shift_task_status_text(int task)
{
    return status_texts[shift_task_status(task)];
}

void shift_notify_pump_restarted(void)
{
    next_pump_stop = elapsed_min + PUMP_RESTART_MIN;
}

const char *shift_pro_name(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return "";
    return pro_names[task];
}

int shift_pro_base_price(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return 0;
    return pro_base_prices[task];
}

int shift_pro_work_minutes(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return 0;
    return pro_work_mins[task];
}

int shift_pro_has_good_log(int task)
{
    return task_good_log(task);
}

int shift_pro_price_now(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return 0;
    if (task_good_log(task))
        return pro_base_prices[task];
    return pro_base_prices[task] + SHIFT_PRO_SEARCH_FEE;
}

int shift_pro_arrive_minutes(void)
{
    return SHIFT_PRO_ARRIVE_MIN;
}

int shift_order_state(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return SHIFT_ORDER_NONE;
    return order_state[task];
}

int shift_order_price(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return 0;
    if (order_state[task] != SHIFT_ORDER_NONE)
        return order_price[task];
    return shift_pro_price_now(task);
}

int shift_order_arrived(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return 0;
    return order_state[task] == SHIFT_ORDER_ACTIVE &&
           elapsed_min >= order_arrive[task];
}

int shift_order_finish_minute(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT ||
        order_state[task] != SHIFT_ORDER_ACTIVE)
        return -1;
    return order_finish[task];
}

void shift_order_arrive_time_text(int task, char *buf)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT ||
        order_state[task] == SHIFT_ORDER_NONE) {
        strcpy(buf, "--:--");
        return;
    }
    minute_clock_text(order_arrive[task], buf);
}

void shift_order_finish_time_text(int task, char *buf)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT ||
        order_state[task] == SHIFT_ORDER_NONE) {
        strcpy(buf, "--:--");
        return;
    }
    minute_clock_text(order_finish[task], buf);
}

int shift_budget_start(void)
{
    return SHIFT_BUDGET_START;
}

long shift_budget_spent(void)
{
    return budget_spent;
}

long shift_budget_left(void)
{
    return budget_left;
}

int shift_order_can_order(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return 0;
    if (order_state[task] != SHIFT_ORDER_NONE)
        return 0;
    if (!shift_task_arrived(task))
        return 0;
    if (task == 0 && heating_radiator_heats())
        return 0;
    if ((long)shift_pro_price_now(task) > budget_left)
        return 0;
    return 1;
}

int shift_order_do(int task)
{
    if (!shift_order_can_order(task))
        return 0;
    order_price[task] = shift_pro_price_now(task);
    budget_spent += order_price[task];
    budget_left -= order_price[task];
    order_arrive[task] = elapsed_min + SHIFT_PRO_ARRIVE_MIN;
    order_finish[task] = order_arrive[task] + pro_work_mins[task];
    order_state[task] = SHIFT_ORDER_ACTIVE;
    return 1;
}

int shift_order_can_cancel(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return 0;
    return order_state[task] == SHIFT_ORDER_ACTIVE &&
           elapsed_min < order_arrive[task];
}

int shift_order_cancel(int task)
{
    if (!shift_order_can_cancel(task))
        return 0;
    budget_spent -= order_price[task];
    budget_left += order_price[task];
    order_price[task] = 0;
    order_state[task] = SHIFT_ORDER_NONE;
    order_arrive[task] = -1;
    order_finish[task] = -1;
    return 1;
}

int shift_pending_pro_event(void)
{
    int i;

    for (i = 0; i < SHIFT_TASK_COUNT; ++i)
        if (pro_event_pending[i])
            return i;
    return -1;
}

void shift_ack_pro_event(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return;
    pro_event_pending[task] = 0;
}

const char *shift_pro_event_line(int task, int line)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT || line < 0 || line > 1)
        return "";
    return pro_event_lines[task][line];
}

int shift_note_count(void)
{
    int i, n;

    n = 0;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        if (shift_task_status(i) == SHIFT_TASK_OPEN ||
            shift_task_status(i) == SHIFT_TASK_LOGGED)
            ++n;
        if (order_state[i] == SHIFT_ORDER_ACTIVE)
            ++n;
    }
    ++n;    /* pump condition */
    if (heating_pressure_dbar() < HEATING_PRESSURE_MIN_DBAR)
        ++n;
    if (heating_supply_sensor_fault())
        ++n;
    if (heating_outdoor_sensor_fault())
        ++n;
    if (heating_dhw_sensor_fault())
        ++n;
    if (budget_spent > 0)
        ++n;
    return n;
}

const char *shift_note_text(int index)
{
    int i, n, st;

    n = 0;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        st = shift_task_status(i);
        if (st == SHIFT_TASK_OPEN) {
            if (index == n) {
                sprintf(text_buf,
                        "TEHTAVA %d: EI TOIMENPITEITA EIKA KIRJAUSTA.", i + 1);
                return text_buf;
            }
            ++n;
        } else if (st == SHIFT_TASK_LOGGED) {
            if (index == n) {
                sprintf(text_buf,
                        "TEHTAVA %d: KIRJAUS ON PUUTTEELLINEN.", i + 1);
                return text_buf;
            }
            ++n;
        }
        if (order_state[i] == SHIFT_ORDER_ACTIVE) {
            if (index == n) {
                sprintf(text_buf,
                        "TEHTAVA %d: ASENTAJA TILATTU, TYO KESKEN.", i + 1);
                return text_buf;
            }
            ++n;
        }
    }
    if (index == n) {
        if (!heating_pump_running())
            return "KIERTOVESIPUMPPU SEISOO. LAMMITYSVERKKO JAHTYY.";
        if (heating_pump_noise())
            return "KIERTOVESIPUMPPU KAY POIKKEAVALLA AANELLA.";
        return "KIERTOVESIPUMPPU KAY NORMAALISTI.";
    }
    ++n;
    if (heating_pressure_dbar() < HEATING_PRESSURE_MIN_DBAR) {
        if (index == n)
            return "VERKON PAINE ON ALHAALLA. LAMMONSIIRTO ON HEIKENTYNYT.";
        ++n;
    }
    if (heating_supply_sensor_fault()) {
        if (index == n)
            return "MENOVEDEN LAMPOTILA-ANTURI NAYTTAA VIRHEELLISESTI.";
        ++n;
    }
    if (heating_outdoor_sensor_fault()) {
        if (index == n)
            return "ULKOLAMPOTILA-ANTURI NAYTTAA VIRHEELLISESTI.";
        ++n;
    }
    if (heating_dhw_sensor_fault()) {
        if (index == n)
            return "KAYTTOVEDEN LAMPOTILA-ANTURI NAYTTAA VIRHEELLISESTI.";
        ++n;
    }
    if (budget_spent > 0 && index == n) {
        sprintf(text_buf,
                "AMMATTILAISKULUT %ld EUR, BUDJETTIA JALJELLA %ld EUR.",
                budget_spent, budget_left);
        return text_buf;
    }
    return 0;
}

const char *shift_grade_text(void)
{
    int i, handled, st;

    handled = 0;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        st = shift_task_status(i);
        if (st == SHIFT_TASK_DONE || st == SHIFT_TASK_HANDED ||
            st == SHIFT_TASK_ORDERED || st == SHIFT_TASK_PRO)
            ++handled;
    }
    if (handled == SHIFT_TASK_COUNT && heating_pump_running())
        return "YOVUORO HOIDETTU HYVIN.";
    if (handled == SHIFT_TASK_COUNT)
        return "TEHTAVAT HOIDETTU. HUOMIOI JALJELLA OLEVAT VIAT.";
    return "OSA TEHTAVISTA JAETTUI AVOIMEEKSI.";
}

void shift_get_state(ShiftState *state)
{
    int i;

    if (state == 0)
        return;
    state->night = night;
    state->elapsed_min = elapsed_min;
    state->next_pump_stop = next_pump_stop;
    state->budget_left = budget_left;
    state->budget_spent = budget_spent;
    state->spent_total = spent_total;
    state->handled_total = handled_total;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        state->defs[i] = task_defs[i];
        state->log_opt[i] = log_opt[i];
        state->report_acked[i] = report_acked[i];
        state->order_state[i] = order_state[i];
        state->order_arrive[i] = order_arrive[i];
        state->order_finish[i] = order_finish[i];
        state->order_price[i] = order_price[i];
        state->pro_event_pending[i] = pro_event_pending[i];
        state->carried[i] = carried[i];
    }
}

int shift_set_state(const ShiftState *state)
{
    int i, j;

    if (state == 0)
        return 0;
    if (state->night < 1 || state->night > SHIFT_NIGHTS)
        return 0;
    if (state->elapsed_min < 0 || state->elapsed_min > SHIFT_ELAPSED_MAX)
        return 0;
    if (state->next_pump_stop < 0 || state->next_pump_stop > NO_MORE_STOP)
        return 0;
    if (state->budget_left < 0 || state->budget_left > 100000L)
        return 0;
    if (state->budget_spent < 0 || state->budget_spent > 100000L)
        return 0;
    if (state->spent_total < 0 || state->spent_total > 100000L)
        return 0;
    if (state->handled_total < 0 ||
        state->handled_total > SHIFT_NIGHTS * SHIFT_TASK_COUNT)
        return 0;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        if (state->defs[i] < 0 || state->defs[i] > 9)
            return 0;
        for (j = i + 1; j < SHIFT_TASK_COUNT; ++j)
            if (state->defs[i] == state->defs[j])
                return 0;
    }
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        if (state->log_opt[i] < -1 || state->log_opt[i] > 1)
            return 0;
        if (state->report_acked[i] < 0 || state->report_acked[i] > 1)
            return 0;
        if (state->order_state[i] < SHIFT_ORDER_NONE ||
            state->order_state[i] > SHIFT_ORDER_DONE)
            return 0;
        if (state->order_arrive[i] < -1 || state->order_arrive[i] > 30000)
            return 0;
        if (state->order_finish[i] < -1 || state->order_finish[i] > 30000)
            return 0;
        if (state->order_price[i] < 0 || state->order_price[i] > 1000)
            return 0;
        if (state->pro_event_pending[i] < 0 ||
            state->pro_event_pending[i] > 1)
            return 0;
        if (state->carried[i] < 0 || state->carried[i] > 1)
            return 0;
    }

    night = state->night;
    elapsed_min = state->elapsed_min;
    next_pump_stop = state->next_pump_stop;
    budget_left = state->budget_left;
    budget_spent = state->budget_spent;
    spent_total = state->spent_total;
    handled_total = state->handled_total;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        task_defs[i] = state->defs[i];
        log_opt[i] = state->log_opt[i];
        report_acked[i] = state->report_acked[i];
        order_state[i] = state->order_state[i];
        order_arrive[i] = state->order_arrive[i];
        order_finish[i] = state->order_finish[i];
        order_price[i] = state->order_price[i];
        pro_event_pending[i] = state->pro_event_pending[i];
        carried[i] = state->carried[i];
    }
    time_fast = 0;
    last_real = (unsigned long)time(0);
    return 1;
}
