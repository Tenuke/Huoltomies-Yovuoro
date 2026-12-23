#ifndef METER_VIEW_H
#define METER_VIEW_H

/* Full-screen meter view of the heating substation (640 x 480).
   Drawing only: all values are read from heating.c. */
void meter_view_draw(void);

/* Same view with a contact measurement result line at the bottom. */
void meter_view_draw_with_result(const char *result);

/* Draw the view and wait until the player closes it (Esc or Enter).
   L measures the pipes with the contact thermometer. */
void meter_view_show(void);

#endif
