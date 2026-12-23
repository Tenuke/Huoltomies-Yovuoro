#ifndef SHIFT_VIEW_H
#define SHIFT_VIEW_H

/* Maintenance log view (K) and shift summary view. Drawing reads the
   state from shift.c. */

/* screen 0 = task list (sel = selected task),
   screen 1 = log entries of task (sel = selected entry). */
void log_view_draw(int screen, int task, int sel);
void log_view_show(void);

void summary_view_draw(void);
void summary_view_show(void);

#endif
