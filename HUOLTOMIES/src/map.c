#include "map.h"
#include "video.h"

/* Test room: # = wall, . = floor, M = machine, T = tool shelf. */
static const char *map_rows[MAP_ROWS] = {
    "####################",
    "#................M.#",
    "#................M.#",
    "#....####..........#",
    "#..................#",
    "#.........#........#",
    "#..................#",
    "#..................#",
    "#.......#..........#",
    "#..................#",
    "#.T................#",
    "####################"
};

static unsigned char tile_at(int col, int row)
{
    if (col < 0 || col >= MAP_COLS || row < 0 || row >= MAP_ROWS)
        return TILE_WALL;
    if (map_rows[row][col] == '#')
        return TILE_WALL;
    if (map_rows[row][col] == 'M')
        return TILE_MACHINE;
    if (map_rows[row][col] == 'T')
        return TILE_SHELF;
    return TILE_FLOOR;
}

unsigned char map_tile(int col, int row)
{
    return tile_at(col, row);
}

int map_is_solid(int col, int row)
{
    return tile_at(col, row) != TILE_FLOOR;
}

static void draw_floor(int x, int y)
{
    video_fill_rect(x, y, TILE_SIZE, TILE_SIZE, 8);
    video_fill_rect(x + 7, y + 7, 2, 2, 7);
}

static void draw_wall(int x, int y)
{
    int i;

    video_fill_rect(x, y, TILE_SIZE, TILE_SIZE, 6);
    for (i = 3; i < TILE_SIZE; i += 4)
        video_fill_rect(x, y + i, TILE_SIZE, 1, 4);
    video_fill_rect(x, y + 10, TILE_SIZE, 1, 4);
}

static void draw_machine(int x, int y)
{
    video_fill_rect(x, y, TILE_SIZE, TILE_SIZE, 1);
    video_fill_rect(x + 1, y + 1, TILE_SIZE - 2, 1, 15);
    video_fill_rect(x + 1, y + 1, 1, TILE_SIZE - 2, 15);
    video_fill_rect(x + TILE_SIZE - 2, y + 1, 1, TILE_SIZE - 2, 15);
    video_fill_rect(x + 1, y + TILE_SIZE - 2, TILE_SIZE - 2, 1, 15);
    video_fill_rect(x + 3, y + 3, 4, 4, 14);
    video_fill_rect(x + 9, y + 9, 4, 4, 13);
}

static void draw_shelf(int x, int y)
{
    video_fill_rect(x, y, TILE_SIZE, TILE_SIZE, 2);
    video_fill_rect(x + 1, y + 1, TILE_SIZE - 2, 1, 15);
    video_fill_rect(x + 1, y + 1, 1, TILE_SIZE - 2, 15);
    video_fill_rect(x + TILE_SIZE - 2, y + 1, 1, TILE_SIZE - 2, 15);
    video_fill_rect(x + 1, y + TILE_SIZE - 2, TILE_SIZE - 2, 1, 15);
    video_fill_rect(x + 3, y + 4, 3, 8, 7);
    video_fill_rect(x + 9, y + 4, 3, 8, 14);
    video_fill_rect(x + 2, y + 7, 12, 1, 0);
}

void map_draw_tile(int col, int row)
{
    int x, y;

    if (col < 0 || col >= MAP_COLS || row < 0 || row >= MAP_ROWS)
        return;
    x = col * TILE_SIZE;
    y = row * TILE_SIZE;
    switch (tile_at(col, row)) {
    case TILE_WALL:
        draw_wall(x, y);
        break;
    case TILE_MACHINE:
        draw_machine(x, y);
        break;
    case TILE_SHELF:
        draw_shelf(x, y);
        break;
    default:
        draw_floor(x, y);
        break;
    }
}

void map_draw(void)
{
    int col, row;

    video_clear(0);
    for (row = 0; row < MAP_ROWS; ++row)
        for (col = 0; col < MAP_COLS; ++col)
            map_draw_tile(col, row);
}

/* Redraw the tiles that cover a screen area (used to erase the player). */
void map_redraw_area(int x, int y, int w, int h)
{
    int col, row;
    int c0, c1, r0, r1;

    if (w <= 0 || h <= 0)
        return;
    c0 = x / TILE_SIZE;
    c1 = (x + w - 1) / TILE_SIZE;
    r0 = y / TILE_SIZE;
    r1 = (y + h - 1) / TILE_SIZE;
    for (row = r0; row <= r1; ++row)
        for (col = c0; col <= c1; ++col)
            map_draw_tile(col, row);
}
