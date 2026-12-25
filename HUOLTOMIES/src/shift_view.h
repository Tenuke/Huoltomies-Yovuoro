#ifndef SHIFT_VIEW_H
#define SHIFT_VIEW_H

/* Maintenance log view (K) and shift summary view. Drawing reads the
   state from shift.c. */

/* screen 0 = task list (sel = selected task),
   screen 1 = log entries of task (sel = selected entry). */
void log_view_draw(int screen, int task, int sel);
void log_view_show(void);

/* Phone report (vika ilmoitus): resident's description and the initial
   urgency class. */
void report_view_draw(int task);
void report_view_show(int task);

/* Ordering a professional for a task (T in the log view). */
void order_view_draw(int task);
void order_view_show(int task);

/* Popup when an ordered professional has finished the work. */
void pro_event_view_draw(int task);
void pro_event_view_show(int task);

/* Popup when the colleague on call (0.23.0) has finished the work. */
void col_event_view_draw(int task);
void col_event_view_show(int task);

/* Campaign diary (0.23.0): one short report of every finished night. */
void diary_view_draw(void);
void diary_view_show(void);

void summary_view_draw(void);
/* Returns 1 for Enter (next night or final summary), 0 for Esc. */
int summary_view_show(void);

void final_view_draw(void);
void final_view_show(void);

#endif
