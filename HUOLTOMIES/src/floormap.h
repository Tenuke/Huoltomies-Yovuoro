#ifndef FLOORMAP_H
#define FLOORMAP_H

/* Floor map view (P, 0.22.0). Shows the floors of the building, the
   player's own location, the stairs and open tasks. A room is shown
   by name only after the player has visited it. Drawing only: the
   state is read from map.c and shift.c. */
void floormap_draw(void);

/* Draw the map and wait until the player closes it (P, Enter or Esc). */
void floormap_show(void);

#endif
