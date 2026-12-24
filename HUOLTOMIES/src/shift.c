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
#define SHIFT_DEF_COUNT  14       /* fault types 0-13 */

typedef struct {
    const char *title;
    int report_min;
    int urgency;
    const char *place;
    const char *line[2];
    const char *pro_name;
    int base_price;
    int work_min;
    const char *event[2];
    const char *log[2];
} DefectDef;

/* Fault type definitions 0-13. Names are added to the title by the
   slot number (e.g. "1. ..."). Types 0-5 are night 1's faults;
   6-13 are the new faults U1-U8 on nights 2 and 3. Each device keeps
   its home slot, so a carried fault from the previous night can never
   clash with a new fault of the same sensor or pump. */
static const DefectDef defects[SHIFT_DEF_COUNT] = {
    {
        "PATTERI ON KYLMA (ASUNTO 12)", 0, SHIFT_URG_NORMAL, "ASUNTO 12",
        { "OLOHUONEEN PATTERI ON KYLMA.", "MUUT HUONEET OVAT LAMPIA." },
        "LVI-ASENTAJA", 150, 60,
        { "PATTERIVENTTIILI AVATTU.", "PATTERI LAMPENEE." },
        { "PATTERI KYLMA, ASUNTO 12.",
          "PATTERI KYLMA, ASUNTO 12. VENTTIILI TODENNAKOISESTI KIINNI. AVAA PATTERIVENTTIILI." }
    },
    {
        "PATTERIT VIILEITA (ASUNTO 7)", 10, SHIFT_URG_NORMAL, "ASUNTO 7",
        { "PATTERIT TUNTUVAT VIILEILTA.", "LAMPINTA VETTA TULEE NORMAAALISTI." },
        "LVI-ASENTAJA", 190, 120,
        { "PAINE LISATTY JA VUOTO ETSITTY.", "PAINE ON NORMAALI." },
        { "VERKON PAINE ALHAALLA.",
          "PAINE 0.7 BAR, PAINEHALYTYS. EI NAHTAVAA VUOTOA. LISAA VETTA JA ETSI VUOTO." }
    },
    {
        "KOLINAA SEINAN TAKANA (ASUNTO 9)", 30, SHIFT_URG_NOW, "ASUNTO 9",
        { "KOVA KOLINA SEINAN TAKAA!", "KOHTA HAJOAA KAIKKI!" },
        "LVI-ASENTAJA", 250, 150,
        { "PUMPPU KORJATTU.", "AANI ON TASAINEN." },
        { "PUMPPU PITAA KOLINAA.",
          "PUMPPU PITAA KOLINAA. TILAA ASENTAJA SEURAAVAAN VUOROON." }
    },
    {
        "PATTERIT OVAT KYLMIA (ASUNTO 5)", 60, SHIFT_URG_URGENT, "ASUNTO 5",
        { "KAIKKI PATTERIT OVAT KYLMIA.", "NE OLIVAT LAMPIMIA VIELA ALKUILLASTA." },
        "AUTOMAATIOASENTAJA", 160, 60,
        { "MENOVEDEN LAMPOTILA-ANTURI VAIHDETTU.", "SAATO TOIMII JALLEEN." },
        { "MENOVEDEN LAMPOTILA-ANTURI NAYTTAA VIRHEELLISESTI.",
          "AUTOMAATIO NAYTTAA MENOVETTA 45 C, MITTARI 22 C. ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA." }
    },
    {
        "PATTERIT OVAT HAALEITA (ASUNTO 8)", 90, SHIFT_URG_URGENT, "ASUNTO 8",
        { "ULKONA ON KOVA PAKKANEN.", "PATTERIT OVAT VAIN HAALEITA." },
        "AUTOMAATIOASENTAJA", 140, 60,
        { "ULKOLAMPOTILA-ANTURI VAIHDETTU.", "SAATOKAYRA TOIMII JALLEEN." },
        { "ULKOLAMPOTILA-ANTURI NAYTTAA +10 C.",
          "ULKOLAMPO +10 C, PATTERIT HAALEITA. ULKOLAMPOTILA-ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA." }
    },
    {
        "LAMMIN VESI ON KYLMAA (ASUNTO 3)", 120, SHIFT_URG_NOW, "ASUNTO 3",
        { "SUIHKUSSA TULEE VAIN KYLMAA VETTA.", "LAMMINVETTA EI TULE OLLENKAAN." },
        "AUTOMAATIOASENTAJA", 110, 45,
        { "KAYTTOVEDEN LAMPOTILA-ANTURI VAIHDETTU.", "LAMMINVESI LAMPENEE." },
        { "LAMMIN KAYTTOVESI ON KYLMAA.",
          "KAYTTOVESI 22 C, AUTOMAATIO 58 C. ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA." }
    },
    {
        "PATTERIT EIVAT LAMPEA (ASUNTO 6)", 0, SHIFT_URG_URGENT, "ASUNTO 6",
        { "PATTERIT OVAT AIVAN KYLMIA.", "EIKA LAMPOA TUNNU TULEVAN." },
        "LVI-ASENTAJA", 150, 60,
        { "SAATOVENTTIILI VAIHDETTU.", "VESI KIERTAA JALLEEN." },
        { "SAATOVENTTIILI EI LIIKU.",
          "TAVOITE 42 C, MENOVESI 22 C, VENTTIILI 0 %. SAATOVENTTIILI JUMMISSA. TILAA LVI-ASENTAJA." }
    },
    {
        "PATTERIT OVAT HAALEITA (ASUNTO 2)", 30, SHIFT_URG_NORMAL, "ASUNTO 2",
        { "PATTERIT OVAT VAIN HAALEITA.", "LAMPINTA VETTA TULEE KYLLA." },
        "AUTOMAATIOASENTAJA", 110, 45,
        { "PALUUVEDEN LAMPOTILA-ANTURI VAIHDETTU.", "SAATO TOIMII TAAS OIKEIN." },
        { "PALUUVEDEN LAMPOTILA-ANTURI NAYTTAA 45 C.",
          "AUTOMAATIO NAYTTAA PALUUVETTA 45 C, MITTARI 31 C. ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA." }
    },
    {
        "PATTERIT HEHKUVAT (ASUNTO 11)", 90, SHIFT_URG_NORMAL, "ASUNTO 11",
        { "ASUNNOISSA ON LIIAN KUUMAA.", "ULKONA ON VAIN -5 C." },
        "AUTOMAATIOASENTAJA", 140, 60,
        { "ULKOLAMPOTILA-ANTURI VAIHDETTU.", "LAMPO PALAA NORMAALIKSI." },
        { "ULKOLAMPOTILA-ANTURI NAYTTAA -25 C.",
          "ULKOLAMPO -25 C, ULKONA -5 C. TAVOITE 58 C. ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA." }
    },
    {
        "KUUMA VESI POLTTAA (ASUNTO 1)", 120, SHIFT_URG_NOW, "ASUNTO 1",
        { "HANASTA TULEE KIEHUVA VETTA.", "VESI POLTTAA KASIA." },
        "AUTOMAATIOASENTAJA", 110, 45,
        { "KAYTTOVEDEN LAMPOTILA-ANTURI VAIHDETTU.", "LAMMINVESI VIILENEE." },
        { "KAYTTOVESI ON LIIAN KUUMAA.",
          "KAYTTOVESI 75 C, AUTOMAATIO 22 C. ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA." }
    },
    {
        "PUMPPU SEISOO (ASUNTO 4)", 45, SHIFT_URG_URGENT, "ASUNTO 4",
        { "PATTERIT OVAT KYLMIA.", "MISTAAN EI KUULU MITAAN AANIA." },
        "LVI-ASENTAJA", 250, 90,
        { "PUMPPU KAYNNISTETTY.", "VESI KIERTAA JALLEEN." },
        { "PUMPPU SEISOO.",
          "PUMPPU SEISOO. PATTERIT KYLMIA. TILAA LVI-ASENTAJA." }
    },
    {
        "PATTERIT LIIAN KUUMIA (ASUNTO 4)", 20, SHIFT_URG_NORMAL, "ASUNTO 4",
        { "ASUNNOSSA ON LIIAN KUUMAA.", "LAPSI HERASI HIKISENA." },
        "AUTOMAATIOASENTAJA", 150, 60,
        { "PALUUVEDEN LAMPOTILA-ANTURI VAIHDETTU.", "SAATO TOIMII JALLEEN." },
        { "PALUUVEDEN LAMPOTILA-ANTURI NAYTTAA 25 C.",
          "AUTOMAATIO NAYTTAA PALUUVETTA 25 C, MITTARI 51 C. ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA." }
    },
    {
        "KUUMA VESI POLTTAA (ASUNTO 10)", 120, SHIFT_URG_NOW, "ASUNTO 10",
        { "HANASTA TULEE KIEHUVA VETTA.", "VESI POLTTAA KASIA." },
        "AUTOMAATIOASENTAJA", 190, 75,
        { "KAYTTOVEDEN LAMPOTILA-ANTURI VAIHDETTU.", "LAMMINVESI VIILENEE." },
        { "KAYTTOVESI ON LIIAN KUUMAA.",
          "KAYTTOVESI 75 C, AUTOMAATIO 45 C. ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA." }
    },
    {
        "PATTERIT OVAT KYLMIA (ASUNTO 7)", 60, SHIFT_URG_URGENT, "ASUNTO 7",
        { "PATTERIT OVAT AIVAN KYLMIA.", "LAMMINTAA EI TUNNU TULEVAN." },
        "AUTOMAATIOASENTAJA", 200, 90,
        { "MENOVEDEN LAMPOTILA-ANTURI VAIHDETTU.", "SAATO TOIMII JALLEEN." },
        { "MENOVEDEN LAMPOTILA-ANTURI NAYTTAA 60 C.",
          "AUTOMAATIO NAYTTAA MENOVETTA 60 C, MITTARI 22 C. ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA." }
    }
};

/* Fault type in each task slot on nights 1, 2 and 3. Nights 2 and 3
   each have four new faults and two old ones. */
static const int night_templates[SHIFT_NIGHTS][SHIFT_TASK_COUNT] = {
    { 0, 1, 2, 3, 4, 5 },
    { 6, 7, 10, 3, 4, 12 },
    { 0, 11, 2, 13, 8, 9 }
};

static unsigned long last_real;
static int time_fast;
static int night;
static int night_finalized;
static int elapsed_min;
static int next_pump_stop;
static int task_defs[SHIFT_TASK_COUNT];
static int log_opt[SHIFT_TASK_COUNT];
static int report_acked[SHIFT_TASK_COUNT];
static int carried[SHIFT_TASK_COUNT];
static char title_buf[SHIFT_TASK_COUNT][56];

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

static char text_buf[128];

static const char *urgency_texts[4] = {
    "VALITON", "KIIREELLINEN", "NORMAALI", "EI KIIREELLINEN"
};
static const int urgency_colors[4] = { 12, 14, 15, 7 };

static const char *status_texts[6] = {
    "AVOIN", "VALMIS", "KIRJATTU", "LUOVUTETTU", "TILATTU", "HOIDETTU"
};

static int task_def(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return -1;
    if (task_defs[task] < 0 || task_defs[task] >= SHIFT_DEF_COUNT)
        return -1;
    return task_defs[task];
}

static void update_title(int task)
{
    int def;

    def = task_def(task);
    if (def < 0)
        title_buf[task][0] = 0;
    else
        sprintf(title_buf[task], "%d. %s", task + 1, defects[def].title);
}

static void update_all_titles(void)
{
    int i;

    for (i = 0; i < SHIFT_TASK_COUNT; ++i)
        update_title(i);
}

/* Set the fault of a new task on the heating system. */
static void apply_fault(int def)
{
    if (def == 0)
        heating_set_radiator_valve_open(0);
    else if (def == 1)
        heating_set_pressure_fault(1);
    else if (def == 2) {
        heating_set_pump_noise(1);
        heating_set_pump_stopped(0);
        next_pump_stop = PUMP_STOP_MIN;
    } else if (def == 3)
        heating_set_supply_sensor_fault(1);
    else if (def == 4)
        heating_set_outdoor_sensor_mode(1);
    else if (def == 5)
        heating_set_dhw_sensor_mode(1);
    else if (def == 6)
        heating_set_valve_stuck(1);
    else if (def == 7)
        heating_set_return_sensor_fault(1);
    else if (def == 8)
        heating_set_outdoor_sensor_mode(2);
    else if (def == 9)
        heating_set_dhw_sensor_mode(2);
    else if (def == 10) {
        heating_set_pump_noise(0);
        heating_set_pump_stopped(1);
        next_pump_stop = NO_MORE_STOP;
    } else if (def == 11)
        heating_set_return_sensor_mode(2);
    else if (def == 12)
        heating_set_dhw_sensor_mode(3);
    else if (def == 13)
        heating_set_supply_sensor_mode(2);
}

/* Repair the fault of a task when its professional finishes. */
static void repair_fault(int def)
{
    if (def == 0)
        heating_open_radiator_valve();
    else if (def == 1)
        heating_set_pressure_fault(0);
    else if (def == 2) {
        heating_set_pump_noise(0);
        heating_set_pump_stopped(0);
        next_pump_stop = NO_MORE_STOP;
    } else if (def == 3)
        heating_set_supply_sensor_fault(0);
    else if (def == 4)
        heating_set_outdoor_sensor_mode(0);
    else if (def == 5)
        heating_set_dhw_sensor_mode(0);
    else if (def == 6)
        heating_set_valve_stuck(0);
    else if (def == 7)
        heating_set_return_sensor_fault(0);
    else if (def == 8)
        heating_set_outdoor_sensor_mode(0);
    else if (def == 9)
        heating_set_dhw_sensor_mode(0);
    else if (def == 10) {
        heating_set_pump_noise(0);
        heating_set_pump_stopped(0);
        next_pump_stop = NO_MORE_STOP;
    } else if (def == 11)
        heating_set_return_sensor_mode(0);
    else if (def == 12)
        heating_set_dhw_sensor_mode(0);
    else if (def == 13)
        heating_set_supply_sensor_mode(0);
}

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
    int def;

    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return;
    order_state[task] = SHIFT_ORDER_DONE;
    pro_event_pending[task] = 1;
    def = task_def(task);
    if (def >= 0)
        repair_fault(def);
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

    /* Start of night 1: six faults, including a closed radiator valve
       (heating_init) and the five other faults of the first template. */
    heating_init();

    last_real = (unsigned long)time(0);
    time_fast = 0;
    night = 1;
    night_finalized = 0;
    elapsed_min = 0;
    next_pump_stop = PUMP_STOP_MIN;
    budget_left = SHIFT_BUDGET_START;
    budget_spent = 0;
    spent_total = 0;
    handled_total = 0;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        task_defs[i] = night_templates[0][i];
        update_title(i);
        log_opt[i] = -1;
        report_acked[i] = 0;
        order_state[i] = SHIFT_ORDER_NONE;
        order_arrive[i] = -1;
        order_finish[i] = -1;
        order_price[i] = 0;
        pro_event_pending[i] = 0;
        carried[i] = 0;
        apply_fault(task_defs[i]);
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

int shift_night(void)
{
    return night;
}

void shift_night_text(char *buf)
{
    sprintf(buf, "YO %d/%d", night, SHIFT_NIGHTS);
}

int shift_is_last_night(void)
{
    return night >= SHIFT_NIGHTS;
}

int shift_task_carried(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return 0;
    return carried[task];
}

int shift_handled_total(void)
{
    return handled_total;
}

long shift_spent_total(void)
{
    return spent_total;
}

/* End the current night. Unfinished professional orders complete during
   the day, their popups are not shown, and the night's results are added
   to the campaign totals. Safe to call more than once. */
void shift_finish_night(void)
{
    int i, handled, st;

    if (night_finalized)
        return;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        if (order_state[i] == SHIFT_ORDER_ACTIVE)
            complete_order(i);
    }
    for (i = 0; i < SHIFT_TASK_COUNT; ++i)
        pro_event_pending[i] = 0;
    handled = 0;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        st = shift_task_status(i);
        if (st == SHIFT_TASK_DONE || st == SHIFT_TASK_HANDED ||
            st == SHIFT_TASK_PRO)
            ++handled;
    }
    handled_total += handled;
    spent_total += budget_spent;
    night_finalized = 1;
}

/* Start the next night. Unfinished tasks carry over with their fault
   type, log entry and status; fixed slots get the next night's template
   fault. Returns 1 if a new night started. */
int shift_next_night(void)
{
    int i, def, old_status[SHIFT_TASK_COUNT];

    if (!night_finalized)
        shift_finish_night();
    if (night >= SHIFT_NIGHTS)
        return 0;

    for (i = 0; i < SHIFT_TASK_COUNT; ++i)
        old_status[i] = shift_task_status(i);

    night = night + 1;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        if (old_status[i] == SHIFT_TASK_OPEN ||
            old_status[i] == SHIFT_TASK_LOGGED ||
            old_status[i] == SHIFT_TASK_HANDED) {
            carried[i] = 1;
            report_acked[i] = 1;
        } else {
            def = night_templates[night - 1][i];
            task_defs[i] = def;
            update_title(i);
            log_opt[i] = -1;
            report_acked[i] = 0;
            order_state[i] = SHIFT_ORDER_NONE;
            order_arrive[i] = -1;
            order_finish[i] = -1;
            order_price[i] = 0;
            pro_event_pending[i] = 0;
            carried[i] = 0;
            apply_fault(def);
        }
    }
    for (i = 0; i < SHIFT_TASK_COUNT; ++i)
        pro_event_pending[i] = 0;

    budget_left += SHIFT_BUDGET_START;
    budget_spent = 0;
    elapsed_min = 0;
    time_fast = 0;
    last_real = (unsigned long)time(0);
    night_finalized = 0;

    if (heating_pump_noise() && heating_pump_running())
        next_pump_stop = PUMP_STOP_MIN;
    else
        next_pump_stop = NO_MORE_STOP;
    return 1;
}

int shift_task_count(void)
{
    return SHIFT_TASK_COUNT;
}

/* Carried tasks count as arrived immediately, even if their original
   report time would be later in the night. */
int shift_task_arrived(int task)
{
    int def;

    def = task_def(task);
    if (def < 0)
        return 0;
    if (carried[task])
        return 1;
    return elapsed_min >= defects[def].report_min;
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
    int def;

    def = task_def(task);
    if (def < 0)
        return 0;
    return defects[def].report_min;
}

void shift_report_time_text(int task, char *buf)
{
    int def, total;

    def = task_def(task);
    if (def < 0) {
        strcpy(buf, "--:--");
        return;
    }
    total = SHIFT_START_MIN + defects[def].report_min;
    if (total >= 24 * 60)
        total -= 24 * 60;
    sprintf(buf, "%02d:%02d", total / 60, total % 60);
}

const char *shift_report_place(int task)
{
    int def;

    def = task_def(task);
    if (def < 0)
        return "";
    return defects[def].place;
}

const char *shift_report_line(int task, int line)
{
    int def;

    def = task_def(task);
    if (def < 0 || line < 0 || line > 1)
        return "";
    return defects[def].line[line];
}

int shift_task_urgency(int task)
{
    int def;

    def = task_def(task);
    if (def < 0)
        return SHIFT_URG_NORMAL;
    return defects[def].urgency;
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
    return title_buf[task];
}

int shift_log_option_count(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return 0;
    return 2;
}

const char *shift_log_option_text(int task, int opt)
{
    int def;

    if (task < 0 || task >= SHIFT_TASK_COUNT || opt < 0 || opt > 1)
        return "";
    def = task_def(task);
    if (def < 0)
        return "";
    if (def == 0) {
        if (heating_radiator_heats()) {
            if (opt == 0)
                return "PATTERI KUNNOSSA, ASUNTO 12.";
            return "PATTERIVENTTIILI AVATTU. PATTERI ALKAA LAMPETA. VALMIS.";
        }
        if (opt == 0)
            return "PATTERI KYLMA, ASUNTO 12.";
        return defects[0].log[1];
    }
    if (def == 10) {
        if (heating_pump_running()) {
            if (opt == 0)
                return "PUMPPU KAY, KAYNNISTETTY UUDELLEEN.";
            return "PUMPPU SEISOO. KAYNNISTIN PUMPUN PANEELISTA. PUMPPU KAY.";
        }
        return defects[def].log[opt];
    }
    if (def == 2) {
        if (opt == 0)
            return "PUMPPU PITAA KOLINAA.";
        if (!heating_pump_running())
            return "PUMPPU SEISOO, KAYNNISTETTY UUDELLEEN. PITAA KOLINAA. TILAA ASENTAJA.";
        return "PUMPPU PITAA KOLINAA. TILAA ASENTAJA SEURAAVAAN VUOROON.";
    }
    return defects[def].log[opt];
}

int shift_log_option_minutes(int task, int opt)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT || opt < 0 || opt > 1)
        return 0;
    return (opt == 0) ? 1 : 3;
}

int shift_log_option_good(int task, int opt)
{
    int def;

    if (task < 0 || task >= SHIFT_TASK_COUNT || opt < 0 || opt > 1)
        return 0;
    if (opt == 1)
        return 1;
    def = task_def(task);
    /* A short note is enough when the radiator or pump is already fixed. */
    if (def == 0 && heating_radiator_heats())
        return 1;
    if (def == 10 && heating_pump_running())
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
    int def;

    def = task_def(task);
    if (def < 0)
        return SHIFT_TASK_OPEN;
    if (order_state[task] == SHIFT_ORDER_DONE)
        return SHIFT_TASK_PRO;
    if (def == 0 && heating_radiator_heats())
        return SHIFT_TASK_DONE;
    if (def == 10 && heating_pump_running())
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
    /* A noisy pump stops again after two hours. A pump that was only
       stopped by a control fault keeps running after the restart. */
    if (heating_pump_noise())
        next_pump_stop = elapsed_min + PUMP_RESTART_MIN;
    else
        next_pump_stop = NO_MORE_STOP;
}

const char *shift_pro_name(int task)
{
    int def;

    def = task_def(task);
    if (def < 0)
        return "";
    return defects[def].pro_name;
}

int shift_pro_base_price(int task)
{
    int def;

    def = task_def(task);
    if (def < 0)
        return 0;
    return defects[def].base_price;
}

int shift_pro_work_minutes(int task)
{
    int def;

    def = task_def(task);
    if (def < 0)
        return 0;
    return defects[def].work_min;
}

int shift_pro_has_good_log(int task)
{
    return task_good_log(task);
}

int shift_pro_price_now(int task)
{
    int def;

    def = task_def(task);
    if (def < 0)
        return 0;
    if (task_good_log(task))
        return defects[def].base_price;
    return defects[def].base_price + SHIFT_PRO_SEARCH_FEE;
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

long shift_budget_available(void)
{
    return budget_left + budget_spent;
}

int shift_order_can_order(int task)
{
    int def;

    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return 0;
    if (order_state[task] != SHIFT_ORDER_NONE)
        return 0;
    if (!shift_task_arrived(task))
        return 0;
    def = task_def(task);
    if (def == 0 && heating_radiator_heats())
        return 0;
    if (def == 10 && heating_pump_running())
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
    order_finish[task] = order_arrive[task] + shift_pro_work_minutes(task);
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
    int def;

    def = task_def(task);
    if (def < 0 || line < 0 || line > 1)
        return "";
    return defects[def].event[line];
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
    if (heating_valve_stuck())
        ++n;
    if (heating_return_sensor_fault())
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
        if (index == n) {
            if (heating_supply_sensor_mode() == 2)
                return "MENOVEDEN LAMPOTILA-ANTURI NAYTTAA 60 C.";
            return "MENOVEDEN LAMPOTILA-ANTURI NAYTTAA VIRHEELLISESTI.";
        }
        ++n;
    }
    if (heating_outdoor_sensor_fault()) {
        if (index == n) {
            if (heating_outdoor_sensor_mode() == 2)
                return "ULKOLAMPOTILA-ANTURI NAYTTAA LIIAN KYLMAA.";
            return "ULKOLAMPOTILA-ANTURI NAYTTAA VIRHEELLISESTI.";
        }
        ++n;
    }
    if (heating_dhw_sensor_fault()) {
        if (index == n) {
            if (heating_dhw_sensor_mode() == 2)
                return "KAYTTOVEDEN LAMPOTILA-ANTURI NAYTTAA LIIAN KYLMAA.";
            if (heating_dhw_sensor_mode() == 3)
                return "KAYTTOVEDEN LAMPOTILA-ANTURI NAYTTAA 45 C.";
            return "KAYTTOVEDEN LAMPOTILA-ANTURI NAYTTAA VIRHEELLISESTI.";
        }
        ++n;
    }
    if (heating_valve_stuck()) {
        if (index == n)
            return "SAATOVENTTIILI ON JUMMISSA.";
        ++n;
    }
    if (heating_return_sensor_fault()) {
        if (index == n) {
            if (heating_return_sensor_mode() == 2)
                return "PALUUVEDEN LAMPOTILA-ANTURI NAYTTAA 25 C.";
            return "PALUUVEDEN LAMPOTILA-ANTURI NAYTTAA VIRHEELLISESTI.";
        }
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

const char *shift_campaign_grade_text(void)
{
    if (handled_total >= 16)
        return "KOLME YOTA HOIDETTU ERINOMAISESTI.";
    if (handled_total >= 12)
        return "KOLME YOTA HOIDETTU HYVIN.";
    if (handled_total >= 7)
        return "KAMPANJA MENI KOHTUULLISESTI.";
    return "KAMPANJA JAETTI LIIAN MONELTA OSIN KESKEN.";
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
        if (state->defs[i] < 0 || state->defs[i] >= SHIFT_DEF_COUNT)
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
    update_all_titles();
    night_finalized = 0;
    time_fast = 0;
    last_real = (unsigned long)time(0);
    return 1;
}
