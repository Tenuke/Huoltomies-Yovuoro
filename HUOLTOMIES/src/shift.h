#ifndef SHIFT_H
#define SHIFT_H

/* Night shift logic: clock, faults, timed progression, maintenance
   log and shift summary. Kept separate from graphics. */

#define SHIFT_TASK_COUNT 7    /* task slots; slot 6 is unused on nights 1-3 */
#define SHIFT_DEF_COUNT  36   /* fault types 0-35 */
#define SHIFT_NIGHTS     7    /* campaign length (night 7 added 0.23.0) */
#define SHIFT_CAMPAIGN_TASKS 46 /* 6+6+6+7+7+7+7 tasks in the campaign */
#define SHIFT_ELAPSED_MAX 479 /* last minute of the shift, 22:00 -> 06:00 */

/* Weather change during the night (0.21.0): the frost deepens after
   02:00 from -5 C to -18 C by 06:00. */
#define SHIFT_WEATHER_START_MIN 240
#define SHIFT_WEATHER_START_C   (-5)
#define SHIFT_WEATHER_END_C     (-18)

/* Consequence of an untreated severe fault at the end of the night
   (0.21.0). The cost is charged from the maintenance budget. */
#define SHIFT_CONS_NONE  0
#define SHIFT_CONS_WATER 1   /* water damage, 150 EUR (leaking radiator valve) */
#define SHIFT_CONS_SCALD 2   /* scald hazard, 80 EUR (75 C domestic hot water) */
#define SHIFT_CONS_VENT  3   /* ventilation outage, 60 EUR (IV unit stopped) */
#define SHIFT_CONS_APT   4   /* water damage, 200 EUR (apartment water leak) */
#define SHIFT_CONS_WATER_FEE 150
#define SHIFT_CONS_SCALD_FEE 80
#define SHIFT_CONS_VENT_FEE  60
#define SHIFT_CONS_APT_FEE   200

/* Delay of the resident's call back (0.21.0, neighbour report). */
#define SHIFT_CALLBACK_DELAY 15

/* Urgency classes of a phone report (the resident's initial estimate). */
#define SHIFT_URG_NOW    0   /* valiton */
#define SHIFT_URG_URGENT 1   /* kiireellinen */
#define SHIFT_URG_NORMAL 2   /* normaali */
#define SHIFT_URG_LOW    3   /* ei kiireellinen */

/* Task states. */
#define SHIFT_TASK_OPEN    0   /* nothing done, no log entry */
#define SHIFT_TASK_DONE    1   /* fixed by the player (or checked: no fault) */
#define SHIFT_TASK_LOGGED  2   /* short log entry only */
#define SHIFT_TASK_HANDED  3   /* careful handover entry */
#define SHIFT_TASK_ORDERED 4   /* professional ordered, work in progress */
#define SHIFT_TASK_PRO     5   /* fixed by an ordered professional */

/* Difficulty levels chosen when a new game starts (0.20.0). The game
   does not use random numbers: each level is a fixed set of rules.
   Report times may vary by a seed (0.21.0) but the seed is saved. */
#define SHIFT_DIFF_CALM   0   /* rauhallinen: 1200 EUR/night, pro in 45 min */
#define SHIFT_DIFF_NORMAL 1   /* tavallinen: 1000 EUR/night, pro in 60 min */
#define SHIFT_DIFF_BUSY   2   /* kiireinen: 900 EUR/night, pro in 90 min,
                                 reports arrive twice as fast */
#define SHIFT_DIFF_COUNT  3

/* Professionals (ammattilaiset). The order goes to one task at a time.
   The price is paid from the maintenance budget (huoltobudjetti). A
   proper handover log gives the base price; without fault isolation a
   search fee is added. The work happens in the background. */
#define SHIFT_BUDGET_START     1000  /* EUR / night, game balance */
#define SHIFT_BUDGET_CALM      1200  /* EUR / night, calm level */
#define SHIFT_BUDGET_BUSY      900   /* EUR / night, busy level */
#define SHIFT_PRO_ARRIVE_MIN   60    /* night call-out time */
#define SHIFT_PRO_ARRIVE_CALM  45
#define SHIFT_PRO_ARRIVE_BUSY  90
#define SHIFT_PRO_SEARCH_FEE   50    /* EUR without fault isolation */
#define SHIFT_WORSENED_FEE     50    /* EUR extra for a fault left untreated */

#define SHIFT_ORDER_NONE   0   /* no professional ordered */
#define SHIFT_ORDER_ACTIVE 1   /* ordered, on the way or working */
#define SHIFT_ORDER_DONE   2   /* work finished, fault repaired */

/* Colleague (tyokaveri) on call (0.23.0): a cheaper helper for simple
   self-fixable tasks only. A call costs SHIFT_COL_FEE from the
   maintenance budget, the colleague arrives after SHIFT_COL_ARRIVE
   minutes and handles at most a few tasks per night (calm 2, normal 1,
   busy 1). */
#define SHIFT_COL_FEE        90
#define SHIFT_COL_ARRIVE     50
#define SHIFT_COL_LIMIT_CALM 2
#define SHIFT_COL_NONE   0
#define SHIFT_COL_ACTIVE 1
#define SHIFT_COL_DONE   2

/* Duty challenges (paivystyshaasteet, 0.23.0). Each challenge is a
   fixed setup with fixed report times (seed 0) and a clear goal. */
#define SHIFT_CH_NONE   0
#define SHIFT_CH_POOR   1   /* KOYHA YO: night 4, 400 EUR, 6/7 tasks */
#define SHIFT_CH_CLEAN  2   /* PUHDAS POYTA: night 5, no extra bills */
#define SHIFT_CH_FULL   3   /* KOKO KAMPANJA: 43/46 tasks, max 3500 EUR */
#define SHIFT_CH_COUNT  3
#define SHIFT_POOR_NIGHT  4
#define SHIFT_POOR_BUDGET 400
#define SHIFT_POOR_GOAL   6
#define SHIFT_CLEAN_NIGHT 5
#define SHIFT_FULL_GOAL   43
#define SHIFT_FULL_SPENT  3500

void shift_init(void);

/* Seed for varied report times (0.21.0). Set before shift_init() when
   a new game starts. Seed 0 keeps the old fixed report times (tests
   and old saves). The seed is saved with the game. */
void shift_set_seed(unsigned long seed);
unsigned long shift_seed(void);

/* Starting night for practice mode (0.21.0). Set before shift_init().
   Night 1 is the full campaign; starting later skips the earlier
   nights. Practice games are not added to the statistics. */
void shift_set_start_night(int night);
int shift_start_night(void);
int shift_campaign_tasks(void);   /* tasks from the starting night to the end */
int shift_nights_played(void);    /* nights from the starting night to the end */

/* Advance the clock from the real time (call once per frame). */
void shift_tick(void);
/* Spend game minutes (actions, log entries). Applies timed faults. */
void shift_advance_minutes(int minutes);

int shift_minutes_elapsed(void);
int shift_minutes_left(void);
int shift_is_over(void);
void shift_clock_text(char *buf);   /* "HH:MM", buf at least 6 bytes */

/* Difficulty. Set before shift_init() when a new game starts. */
int shift_difficulty(void);
void shift_set_difficulty(int difficulty);
const char *shift_difficulty_text(int difficulty);
const char *shift_difficulty_line(int difficulty);

/* Night campaign (0.17.0, four nights 0.20.0, five nights 0.21.0,
   six nights 0.22.0, seven nights 0.23.0). */
int shift_night(void);
void shift_night_text(char *buf);   /* "YO 1/7", buf at least 8 bytes */
int shift_is_last_night(void);
/* End the current night: finish active orders and collect the totals.
   Idempotent. Does not change the budget or the clock. */
void shift_finish_night(void);
/* Start the next night. Returns 1 if a new night started, 0 on the
   last night. Carries unfinished tasks (marked as worsened) and adds
   the next night's budget. Resets the clock and the fast-time mode. */
int shift_next_night(void);
int shift_task_carried(int task);   /* 1 if carried from an earlier night */
int shift_task_worsened(int task);  /* 1 if left untreated over a night */
int shift_handled_total(void);      /* handled tasks over the campaign */
int shift_best_night_handled(void); /* most handled tasks in one night */
long shift_spent_total(void);       /* costs over the campaign */
const char *shift_campaign_grade_text(void);
const char *shift_consequence_text(int task);

/* Fast clock for testing: F toggles between normal speed and 8x. */
#define SHIFT_TIME_FAST 8
int shift_time_fast(void);          /* 1 if fast clock is on */
int shift_time_speed(void);         /* 1 or SHIFT_TIME_FAST */
void shift_toggle_time_fast(void);
/* Advance the clock by real seconds at the current speed. */
void shift_tick_seconds(int real_seconds);

/* Tasks. Task index is the task slot (0-6); its fault type comes from
   the night template and is kept when a task is carried over. A slot
   with fault type -1 is empty (slot 6 on nights 1-3). */
int shift_task_count(void);
const char *shift_task_title(int task);
int shift_task_status(int task);
const char *shift_task_status_text(int task);

/* Is the fault an immediate danger (0.21.0)? A careful handover log
   alone is not enough for these: the fault must be fixed or a
   professional ordered. */
int shift_task_severe(int task);
int shift_task_consequence(int task); /* SHIFT_CONS_* after the night */

/* Room (ROOM_* in map.h) where the task's fault is fixed, or -1 for
   an empty slot. Used by the floor map view (0.22.0). */
int shift_task_room(int task);

/* Phone reports: each task starts from a resident's report. Reports
   arrive during the shift. The urgency class is the resident's initial
   estimate, not the true severity of the fault. */
int shift_task_arrived(int task);       /* report time has passed */
int shift_active_count(void);           /* arrived tasks in report order */
int shift_active_task(int index);       /* display index -> task index */
int shift_report_minute(int task);      /* minutes from shift start */
void shift_report_time_text(int task, char *buf);  /* "HH:MM" */
const char *shift_report_place(int task);
const char *shift_report_location(int task); /* stairwell/floor or room */
const char *shift_report_tone(int task); /* resident type label */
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
int shift_pro_base_price(int task);      /* list price with a proper log entry */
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

/* Spend from the maintenance budget (0.20.0 tools, 0.23.0 general
   fee such as the spare bulb). Returns 1 and charges the budget when
   there is enough money left. */
int shift_spend_tools(int cost);
int shift_spend_fee(int cost);

/* Called when the player restarts the pump from its panel. */
void shift_notify_pump_restarted(void);

/* Summary notes (0-terminated list via count/text). */
int shift_note_count(void);
const char *shift_note_text(int index);
const char *shift_grade_text(void);

/* Duty challenges (0.23.0). Set before shift_init(). A challenge
   fixes the starting night, difficulty, budget and report times
   (seed 0). shift_challenge_passed() tells the result after the last
   night: 1 = passed, 0 = failed, -1 = not a challenge. */
void shift_set_challenge(int id);
int shift_challenge(void);
const char *shift_challenge_name(int id);
const char *shift_challenge_code(int id);
const char *shift_challenge_line(int id);
const char *shift_challenge_goal_text(void);
int shift_challenge_end_night(void);
int shift_challenge_passed(void);
int shift_counts_in_stats(void);   /* 1 if the game is recorded in HUOLTO.REC */

/* Night reports (0.23.0): one short record of every finished night
   for the campaign diary. */
typedef struct {
    int night;              /* night number 1..SHIFT_NIGHTS */
    int handled;            /* tasks handled that night */
    int tasks;              /* tasks that night */
    long spent;             /* money spent that night, EUR */
    int consequence_count;  /* untreated severe faults that caused a bill */
    int consequence_fee;    /* extra bills of that night, EUR */
} NightReport;
int shift_report_count(void);
const NightReport *shift_night_report(int index);
const char *shift_report_grade_text(const NightReport *report);
const char *shift_report_note_text(const NightReport *report);

/* Morning feedback (0.23.0): 2-4 resident comments derived from the
   real events of the night, plus verbal assessments. No new scoring:
   the comments and assessments come from handled tasks, consequences
   and open faults. */
int shift_feedback_count(void);
const char *shift_feedback_speaker(int index);
const char *shift_feedback_line(int index, int line);
const char *shift_satisfaction_text(void);
const char *shift_condition_text(void);
const char *shift_campaign_satisfaction_text(void);
const char *shift_campaign_condition_text(void);

/* Colleague on call (0.23.0): delegation of simple tasks (A in the
   task list). Returns 1 when the call succeeded and the fee was
   charged from the maintenance budget. */
int shift_colleague_limit(void);
int shift_colleague_used(void);
int shift_colleague_eligible(int task);
int shift_colleague_can(int task);
const char *shift_colleague_deny_text(int task);
int shift_colleague_do(int task);
int shift_colleague_state(int task);
int shift_colleague_price(int task);
int shift_colleague_finish_minute(int task);
void shift_colleague_finish_text(int task, char *buf);
int shift_pending_col_event(void);      /* task done by colleague, popup not seen */
void shift_ack_col_event(int task);

/* Full shift state for saving and loading (0.16.0, campaign fields
   0.17.0, difficulty/worsened/best night 0.20.0, seed/report times/
   consequences 0.21.0, night reports/challenge/colleague 0.23.0). */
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
    int report_min[SHIFT_TASK_COUNT];
    int order_state[SHIFT_TASK_COUNT];
    int order_arrive[SHIFT_TASK_COUNT];
    int order_finish[SHIFT_TASK_COUNT];
    int order_price[SHIFT_TASK_COUNT];
    int pro_event_pending[SHIFT_TASK_COUNT];
    int carried[SHIFT_TASK_COUNT];
    int worsened[SHIFT_TASK_COUNT];
    int consequence[SHIFT_TASK_COUNT];
    int difficulty;
    int best_night_handled;
    int start_night;
    unsigned long seed;
    int challenge;
    int night_report_count;
    NightReport reports[SHIFT_NIGHTS];
    int colleague_used;
    int col_state[SHIFT_TASK_COUNT];
    int col_finish[SHIFT_TASK_COUNT];
    int col_fee[SHIFT_TASK_COUNT];
    int col_event[SHIFT_TASK_COUNT];
} ShiftState;

void shift_get_state(ShiftState *state);
int shift_set_state(const ShiftState *state);

#endif
