#ifndef METER_VIEW_H
#define METER_VIEW_H

/* Full-screen meter view of the heating substation (640 x 480).
   Drawing only: all values are read from heating.c. */
void meter_view_draw(void);

/* Draw the view and wait until the player closes it (Esc or Enter). */
void meter_view_show(void);

#endif
