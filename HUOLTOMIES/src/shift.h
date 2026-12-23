#ifndef SHIFT_H
#define SHIFT_H

/* Night shift logic: clock, three faults, timed progression, maintenance
   log and shift summary. Kept separate from graphics. */

#define SHIFT_TASK_COUNT 3

/* Task states. */
#define SHIFT_TASK_OPEN   0   /* nothing done, no log entry */
#define SHIFT_TASK_DONE   1   /* fixed by the player */
#define SHIFT_TASK_LOGGED 2   /* short log entry only */
#define SHIFT_TASK_HANDED 3   /* careful handover entry */

void shift_init(void);

/* Advance the clock from the real time (call once per frame). */
void shift_tick(void);
/* Spend game minutes (actions, log entries). Applies timed faults. */
void shift_advance_minutes(int minutes);

int shift_minutes_elapsed(void);
int shift_minutes_left(void);
int shift_is_over(void);
void shift_clock_text(char *buf);   /* "HH:MM", buf at least 6 bytes */

/* Tasks. */
int shift_task_count(void);
const char *shift_task_title(int task);
int shift_task_status(int task);
const char *shift_task_status_text(int task);

/* Log entries: option 0 = short (1 min), option 1 = careful handover (3 min). */
int shift_log_option_count(int task);
const char *shift_log_option_text(int task, int opt);
int shift_log_option_minutes(int task, int opt);
int shift_log_option_good(int task, int opt);
void shift_log_task(int task, int opt);
int shift_task_logged(int task);
const char *shift_task_log_text(int task);

/* Called when the player restarts the pump from its panel. */
void shift_notify_pump_restarted(void);

/* Summary notes (0-terminated list via count/text). */
int shift_note_count(void);
const char *shift_note_text(int index);
const char *shift_grade_text(void);

#endif
