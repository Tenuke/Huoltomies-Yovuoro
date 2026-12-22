#ifndef MAP_H
#define MAP_H

#define MAP_COLS 20
#define MAP_ROWS 12
#define TILE_SIZE 32

#define TILE_FLOOR   0
#define TILE_WALL    1
#define TILE_MACHINE 2
#define TILE_SHELF   3
#define TILE_RADIATOR 4
#define TILE_BOARD    5

void map_draw(void);
void map_draw_tile(int col, int row);
void map_redraw_area(int x, int y, int w, int h);
unsigned char map_tile(int col, int row);
int map_is_solid(int col, int row);

#endif
