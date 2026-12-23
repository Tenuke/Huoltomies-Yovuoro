#ifndef MAP_H
#define MAP_H

#define MAP_COLS 20
#define MAP_ROWS 12
#define TILE_SIZE 32

#define TILE_FLOOR    0
#define TILE_WALL     1
#define TILE_MACHINE  2
#define TILE_SHELF    3
#define TILE_RADIATOR 4
#define TILE_BOARD    5
#define TILE_DOOR     6

/* Rooms in the building. */
#define ROOM_HEAT     0   /* lammonjakohuone */
#define ROOM_CORRIDOR 1   /* kaytava */
#define ROOM_APT12    2   /* asunto 12 */
#define ROOM_COUNT    3

/* Current room. Drawing and collisions use the current room's map. */
void map_set_room(int room);
int map_room(void);
const char *map_room_name(int room);

void map_draw(void);
void map_draw_tile(int col, int row);
void map_redraw_area(int x, int y, int w, int h);
unsigned char map_tile(int col, int row);
int map_is_solid(int col, int row);

/* Is there a door in the current room at (col, row)? If yes, fill the
   destination room, the tile where the player appears and the facing
   direction, and return 1. */
int map_door_target(int col, int row, int *to_room, int *to_col,
                    int *to_row, int *to_dir);

#endif
