#ifndef SHIFT_H
#define SHIFT_H

/* Night shift logic: clock, faults, timed progression, maintenance
   log and shift summary. Kept separate from graphics. */

#define SHIFT_TASK_COUNT 6
#define SHIFT_NIGHTS     3    /* campaign length */
#define SHIFT_ELAPSED_MAX 479 /* last minute of the shift, 22:00 -> 06:00 */

/* Urgency classes of a phone report (the resident's initial estimate). */
#define SHIFT_URG_NOW    0   /* valiton */
#define SHIFT_URG_URGENT 1   /* kiireellinen */
#define SHIFT_URG_NORMAL 2   /* normaali */
#define SHIFT_URG_LOW    3   /* ei kiireellinen */

/* Task states. */
#define SHIFT_TASK_OPEN    0   /* nothing done, no log entry */
#define SHIFT_TASK_DONE    1   /* fixed by the player */
#define SHIFT_TASK_LOGGED  2   /* short log entry only */
#define SHIFT_TASK_HANDED  3   /* careful handover entry */
#define SHIFT_TASK_ORDERED 4   /* professional ordered, work in progress */
#define SHIFT_TASK_PRO     5   /* fixed by an ordered professional */

/* Professionals (ammattilaiset). The order goes to one task at a time.
   The price is paid from the maintenance budget (huoltobudjetti). A
   proper handover log gives the base price; without fault isolation a
   search fee is added. The work happens in the background. */
#define SHIFT_BUDGET_START   1000  /* EUR / night, game balance */
#define SHIFT_PRO_ARRIVE_MIN 60    /* night call-out time */
#define SHIFT_PRO_SEARCH_FEE 50    /* EUR without fault isolation */

#define SHIFT_ORDER_NONE   0   /* no professional ordered */
#define SHIFT_ORDER_ACTIVE 1   /* ordered, on the way or working */
#define SHIFT_ORDER_DONE   2   /* work finished, fault repaired */

void shift_init(void);

/* Advance the clock from the real time (call once per frame). */
void shift_tick(void);
/* Spend game minutes (actions, log entries). Applies timed faults. */
void shift_advance_minutes(int minutes);

int shift_minutes_elapsed(void);
int shift_minutes_left(void);
int shift_is_over(void);
void shift_clock_text(char *buf);   /* "HH:MM", buf at least 6 bytes */

/* Night campaign (0.17.0). */
int shift_night(void);
void shift_night_text(char *buf);   /* "YO 1/3", buf at least 8 bytes */
int shift_is_last_night(void);
/* End the current night: finish active orders and collect the totals.
   Idempotent. Does not change the budget or the clock. */
void shift_finish_night(void);
/* Start the next night. Returns 1 if a new night started, 0 on the
   last night. Carries unfinished tasks and adds the next night's
   budget. Resets the clock and the fast-time mode. */
int shift_next_night(void);
int shift_task_carried(int task);   /* 1 if carried from an earlier night */
int shift_handled_total(void);      /* handled tasks over the campaign */
long shift_spent_total(void);       /* professional costs over the campaign */
const char *shift_campaign_grade_text(void);

/* Fast clock for testing: F toggles between normal speed and 8x. */
#define SHIFT_TIME_FAST 8
int shift_time_fast(void);          /* 1 if fast clock is on */
int shift_time_speed(void);         /* 1 or SHIFT_TIME_FAST */
void shift_toggle_time_fast(void);
/* Advance the clock by real seconds at the current speed. */
void shift_tick_seconds(int real_seconds);

/* Tasks. Task index is the task slot (0-5); its fault type comes from
   the night template and is kept when a task is carried over. */
int shift_task_count(void);
const char *shift_task_title(int task);
int shift_task_status(int task);
const char *shift_task_status_text(int task);

/* Phone reports: each task starts from a resident's report. Reports
   arrive during the shift. The urgency class is the resident's initial
   estimate, not the true severity of the fault. */
int shift_task_arrived(int task);       /* report time has passed */
int shift_active_count(void);           /* arrived tasks in report order */
int shift_active_task(int index);       /* display index -> task index */
int shift_report_minute(int task);      /* minutes from shift start */
void shift_report_time_text(int task, char *buf);  /* "HH:MM" */
const char *shift_report_place(int task);
const char *shift_report_line(int task, int line); /* 0, 1 or "" */
int shift_task_urgency(int task);
const char *shift_urgency_text(int urgency);
int shift_urgency_color(int urgency);   /* VGA text color */
int shift_pending_report(void);         /* newest unopened report or -1 */
void shift_ack_report(int task);        /* mark report as opened */

/* Log entries: option 0 = short (1 min), option 1 = careful handover (3 min). */
int shift_log_option_count(int task);
const char *shift_log_option_text(int task, int opt);
int shift_log_option_minutes(int task, int opt);
int shift_log_option_good(int task, int opt);
void shift_log_task(int task, int opt);
int shift_task_logged(int task);
const char *shift_task_log_text(int task);

/* Professionals. */
const char *shift_pro_name(int task);
int shift_pro_base_price(int task);      /* price with a proper log entry */
int shift_pro_price_now(int task);       /* price if ordered now */
int shift_pro_work_minutes(int task);
int shift_pro_has_good_log(int task);    /* fault isolated in log */
int shift_pro_arrive_minutes(void);
int shift_order_state(int task);         /* NONE / ACTIVE / DONE */
int shift_order_price(int task);         /* charged or quoted price */
int shift_order_arrived(int task);       /* professional at the site */
int shift_order_can_order(int task);
int shift_order_do(int task);            /* 1 if ordered, budget charged */
int shift_order_can_cancel(int task);    /* only before arrival */
int shift_order_cancel(int task);        /* 1 if cancelled, refunded */
int shift_order_finish_minute(int task); /* elapsed minutes, -1 if none */
void shift_order_arrive_time_text(int task, char *buf); /* "HH:MM" */
void shift_order_finish_time_text(int task, char *buf); /* "HH:MM" */
int shift_budget_start(void);
long shift_budget_spent(void);
long shift_budget_left(void);
long shift_budget_available(void);       /* this night's total budget */
int shift_pending_pro_event(void);       /* task done, popup not seen */
void shift_ack_pro_event(int task);
const char *shift_pro_event_line(int task, int line); /* 0, 1 or "" */

/* Called when the player restarts the pump from its panel. */
void shift_notify_pump_restarted(void);

/* Summary notes (0-terminated list via count/text). */
int shift_note_count(void);
const char *shift_note_text(int index);
const char *shift_grade_text(void);

/* Full shift state for saving and loading (0.16.0, campaign fields
   0.17.0). The format is version 1 and carries all three nights. */
typedef struct {
    int night;
    int elapsed_min;
    int next_pump_stop;
    long budget_left;
    long budget_spent;
    long spent_total;
    int handled_total;
    int defs[SHIFT_TASK_COUNT];
    int log_opt[SHIFT_TASK_COUNT];
    int report_acked[SHIFT_TASK_COUNT];
    int order_state[SHIFT_TASK_COUNT];
    int order_arrive[SHIFT_TASK_COUNT];
    int order_finish[SHIFT_TASK_COUNT];
    int order_price[SHIFT_TASK_COUNT];
    int pro_event_pending[SHIFT_TASK_COUNT];
    int carried[SHIFT_TASK_COUNT];
} ShiftState;

void shift_get_state(ShiftState *state);
int shift_set_state(const ShiftState *state);

#endif
