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
#define TILE_WINDOW   7
#define TILE_STAIRS   8
#define TILE_BED      9
#define TILE_SOFA     10
#define TILE_COUNTER  11
#define TILE_TABLE    12
#define TILE_BATH     13
#define TILE_CABINET  14
#define TILE_PLANT    15
#define TILE_TILE     16   /* laattalattia, ei este */
#define TILE_RUG      17   /* matto, ei este */
#define TILE_CART     18   /* tyokalukarry */

/* Rooms in the building. */
#define ROOM_PIHA        0   /* piha ja talon julkisivu */
#define ROOM_STAIR_A1    1   /* porrashuone A, 1. krs */
#define ROOM_STAIR_A2    2   /* porrashuone A, 2. krs */
#define ROOM_STAIR_A3    3   /* porrashuone A, 3. krs */
#define ROOM_STAIR_B1    4   /* porrashuone B, 1. krs */
#define ROOM_STAIR_B2    5   /* porrashuone B, 2. krs */
#define ROOM_STAIR_B3    6   /* porrashuone B, 3. krs */
#define ROOM_APT1        7   /* asunto 1 */
#define ROOM_APT2        8   /* asunto 2 */
#define ROOM_APT3        9   /* asunto 3 */
#define ROOM_APT4        10  /* asunto 4 */
#define ROOM_APT5        11  /* asunto 5 */
#define ROOM_APT6        12  /* asunto 6 */
#define ROOM_APT7        13  /* asunto 7 */
#define ROOM_APT8        14  /* asunto 8 */
#define ROOM_APT9        15  /* asunto 9 */
#define ROOM_APT10       16  /* asunto 10 */
#define ROOM_APT11       17  /* asunto 11 */
#define ROOM_APT12       18  /* asunto 12 */
#define ROOM_KELLARI     19  /* kellarikaytava */
#define ROOM_HEAT        20  /* lammonjakohuone */
#define ROOM_VENT        21  /* ilmanvaihtokonehuone */
#define ROOM_ELECTRIC    22  /* sahkopaakeskus */
#define ROOM_STORAGE     23  /* varasto */
#define ROOM_COUNT       24

/* Current room. Drawing and collisions use the current room's map. */
void map_set_room(int room);
int map_room(void);
const char *map_room_name(int room);

/* Visited rooms for the floor map view (0.22.0). The mask has one bit
   per room (bit 0 = ROOM_PIHA). A new game clears the mask; entering a
   room marks it visited. */
void map_reset_visited(void);
void map_visit_room(int room);
int map_room_visited(int room);
int map_visited_count(void);
unsigned long map_visited_mask(void);
int map_set_visited_mask(unsigned long mask);

void map_draw(void);
void map_draw_tile(int col, int row);
void map_redraw_area(int x, int y, int w, int h);
unsigned char map_tile(int col, int row);
int map_is_solid(int col, int row);
int map_room_is_solid(int room, int col, int row);

/* Is there a door in the current room at (col, row)? If yes, fill the
   destination room, the tile where the player appears and the facing
   direction, and return 1. */
int map_door_target(int col, int row, int *to_room, int *to_col,
                    int *to_row, int *to_dir);

#endif
