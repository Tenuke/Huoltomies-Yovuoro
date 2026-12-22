#include "map.h"
#include "video.h"

/* Test room: # = wall, . = floor, M = machine. */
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
    "#..................#",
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

void map_draw(void)
{
    int col, row, x, y;

    video_clear(0);
    for (row = 0; row < MAP_ROWS; ++row) {
        y = row * TILE_SIZE;
        for (col = 0; col < MAP_COLS; ++col) {
            x = col * TILE_SIZE;
            switch (tile_at(col, row)) {
            case TILE_WALL:
                draw_wall(x, y);
                break;
            case TILE_MACHINE:
                draw_machine(x, y);
                break;
            default:
                draw_floor(x, y);
                break;
            }
        }
    }
}
