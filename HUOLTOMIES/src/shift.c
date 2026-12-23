#include <stdio.h>
#include <string.h>
#include <time.h>
#include "shift.h"
#include "heating.h"

/* Shift: 22:00 -> 06:00. One real second is one game minute (8 min real). */
#define SHIFT_START_MIN  (22 * 60)
#define SHIFT_END_MIN    480      /* 22:00 -> 06:00 */
#define PUMP_STOP_MIN    240      /* noisy pump stops at 02:00 */
#define PUMP_RESTART_MIN 120      /* time to the next stop after a restart */
#define NO_MORE_STOP     30000    /* fits in 16-bit int */

static unsigned long start_real;
static int manual_min;
static int elapsed_min;
static int next_pump_stop;
static int log_opt[SHIFT_TASK_COUNT];
static int report_acked[SHIFT_TASK_COUNT];

static char text_buf[96];

/* Task titles come from the resident's report, not from the fault. */
static const char *task_titles[SHIFT_TASK_COUNT] = {
    "1. PATTERI ON KYLMA (ASUNTO 12)",
    "2. PATTERIT VIILEITA (ASUNTO 7)",
    "3. KOLINAA SEINAN TAKANA (ASUNTO 9)"
};

/* Phone reports: arrival time (minutes from 22:00), the resident's
   initial urgency, place and the resident's own words. */
static const int report_min[SHIFT_TASK_COUNT] = { 0, 10, 30 };
static const int report_urg[SHIFT_TASK_COUNT] = {
    SHIFT_URG_NORMAL, SHIFT_URG_NORMAL, SHIFT_URG_NOW
};
static const char *report_places[SHIFT_TASK_COUNT] = {
    "ASUNTO 12", "ASUNTO 7", "ASUNTO 9"
};
static const char *report_lines[SHIFT_TASK_COUNT][2] = {
    { "OLOHUONEEN PATTERI ON KYLMA.", "MUUT HUONEET OVAT LAMPIA." },
    { "PATTERIT TUNTUVAT VIILEILTA.", "LAMPINTA VETTA TULEE NORMAAALISTI." },
    { "KOVA KOLINA SEINAN TAKAA!", "KOHTA HAJOAA KAIKKI!" }
};
static const char *urgency_texts[4] = {
    "VALITON", "KIIREELLINEN", "NORMAALI", "EI KIIREELLINEN"
};
static const int urgency_colors[4] = { 12, 14, 15, 7 };

static const char *status_texts[4] = {
    "AVOIN", "VALMIS", "KIRJATTU", "LUOVUTETTU"
};

/* Stop the noisy pump once its time has come. The fault progresses by
   itself; logging or other work does not stop it. */
static void update_faults(void)
{
    if (elapsed_min >= next_pump_stop && heating_pump_running()) {
        heating_set_pump_stopped(1);
        next_pump_stop = NO_MORE_STOP;
    }
}

void shift_init(void)
{
    int i;

    /* Three faults at the start of the shift:
       radiator valve closed (from heating_init), low network pressure
       and a noisy circulation pump. */
    heating_init();
    heating_set_pressure_fault(1);
    heating_set_pump_noise(1);

    start_real = (unsigned long)time(0);
    manual_min = 0;
    elapsed_min = 0;
    next_pump_stop = PUMP_STOP_MIN;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        log_opt[i] = -1;
        report_acked[i] = 0;
    }
}

void shift_tick(void)
{
    unsigned long secs;
    int target;

    if (elapsed_min >= SHIFT_END_MIN)
        return;
    secs = (unsigned long)time(0) - start_real;
    target = (int)secs + manual_min;
    if (target > SHIFT_END_MIN)
        target = SHIFT_END_MIN;
    if (target > elapsed_min)
        elapsed_min = target;
    update_faults();
}

void shift_advance_minutes(int minutes)
{
    if (minutes <= 0)
        return;
    manual_min += minutes;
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
    if (task == 0 && heating_radiator_heats())
        return SHIFT_TASK_DONE;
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

int shift_note_count(void)
{
    int i, n;

    n = 0;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        if (shift_task_status(i) == SHIFT_TASK_OPEN ||
            shift_task_status(i) == SHIFT_TASK_LOGGED)
            ++n;
    }
    ++n;    /* pump condition */
    if (heating_pressure_dbar() < HEATING_PRESSURE_MIN_DBAR)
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
    }
    return 0;
}

const char *shift_grade_text(void)
{
    int i, handled;

    handled = 0;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        if (shift_task_status(i) == SHIFT_TASK_DONE ||
            shift_task_status(i) == SHIFT_TASK_HANDED)
            ++handled;
    }
    if (handled == SHIFT_TASK_COUNT && heating_pump_running())
        return "YOVUORO HOIDETTU HYVIN.";
    if (handled == SHIFT_TASK_COUNT)
        return "TEHTAVAT HOIDETTU. HUOMIOI JALJELLA OLEVAT VIAT.";
    return "OSA TEHTAVISTA JAETTUI AVOIMEEKSI.";
}
