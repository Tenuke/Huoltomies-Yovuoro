#include "map.h"
#include "video.h"
#include "font.h"
#include "player.h"

/* Room maps: # = wall, . = floor, M = machine or meter,
   T = tool shelf, R = radiator, B = meter board, D = door. */
static const char * const room_rows[ROOM_COUNT][MAP_ROWS] = {
    {
        /* LAMMONJAKOHUONE */
        "####################",
        "#................M.#",
        "#................M.#",
        "#....####........M.#",
        "#................M.#",
        "#.........#......M.#",
        "#................B.#",
        "#..................#",
        "#.......#..........#",
        "#..................#",
        "#.T................#",
        "##########D#########"
    },
    {
        /* KAYTAVA */
        "####################",
        "#..................#",
        "#..................#",
        "#..................#",
        "#....##....##......#",
        "#....##....##......#",
        "#..................#",
        "#..................#",
        "#..................#",
        "#..................#",
        "#..................#",
        "######D#######D#####"
    },
    {
        /* ASUNTO 12 */
        "#########D##########",
        "#.R................#",
        "#..................#",
        "#..................#",
        "#....#######.......#",
        "#..................#",
        "#..................#",
        "#..................#",
        "#..................#",
        "#..................#",
        "#..................#",
        "####################"
    }
};

static const char * const room_names[ROOM_COUNT] = {
    "LAMMONJAKOHUONE", "KAYTAVA", "ASUNTO 12"
};

typedef struct {
    int room;
    int col;
    int row;
    int to_room;
    int to_col;
    int to_row;
    int to_dir;
} MapDoor;

/* Each door leads to the matching door in another room. The player
   appears on the floor tile in front of that door and faces into the
   room. */
static const MapDoor doors[] = {
    { ROOM_HEAT,     10, 11, ROOM_CORRIDOR,  6, 10, DIR_UP },
    { ROOM_CORRIDOR,  6, 11, ROOM_HEAT,     10, 10, DIR_UP },
    { ROOM_CORRIDOR, 14, 11, ROOM_APT12,     9,  1, DIR_DOWN },
    { ROOM_APT12,     9,  0, ROOM_CORRIDOR, 14, 10, DIR_UP }
};

#define DOOR_COUNT 4

static int current_room = ROOM_HEAT;

void map_set_room(int room)
{
    if (room >= 0 && room < ROOM_COUNT)
        current_room = room;
}

int map_room(void)
{
    return current_room;
}

const char *map_room_name(int room)
{
    if (room < 0 || room >= ROOM_COUNT)
        return "";
    return room_names[room];
}

int map_door_target(int col, int row, int *to_room, int *to_col,
                    int *to_row, int *to_dir)
{
    int i;

    for (i = 0; i < DOOR_COUNT; ++i) {
        if (doors[i].room == current_room &&
            doors[i].col == col && doors[i].row == row) {
            if (to_room != 0)
                *to_room = doors[i].to_room;
            if (to_col != 0)
                *to_col = doors[i].to_col;
            if (to_row != 0)
                *to_row = doors[i].to_row;
            if (to_dir != 0)
                *to_dir = doors[i].to_dir;
            return 1;
        }
    }
    return 0;
}

static unsigned char tile_at(int col, int row)
{
    char c;

    if (col < 0 || col >= MAP_COLS || row < 0 || row >= MAP_ROWS)
        return TILE_WALL;
    c = room_rows[current_room][row][col];
    if (c == '#')
        return TILE_WALL;
    if (c == 'M')
        return TILE_MACHINE;
    if (c == 'T')
        return TILE_SHELF;
    if (c == 'R')
        return TILE_RADIATOR;
    if (c == 'B')
        return TILE_BOARD;
    if (c == 'D')
        return TILE_DOOR;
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
    video_fill_rect(x + TILE_SIZE / 2 - 2, y + TILE_SIZE / 2 - 2, 4, 4, 7);
}

static void draw_wall(int x, int y)
{
    int i;

    video_fill_rect(x, y, TILE_SIZE, TILE_SIZE, 6);
    for (i = 7; i < TILE_SIZE; i += 8)
        video_fill_rect(x, y + i, TILE_SIZE, 1, 4);
    video_fill_rect(x + 15, y, 1, 7, 4);
    video_fill_rect(x + 7, y + 8, 1, 7, 4);
    video_fill_rect(x + 23, y + 8, 1, 7, 4);
    video_fill_rect(x + 15, y + 16, 1, 7, 4);
    video_fill_rect(x + 7, y + 24, 1, 7, 4);
    video_fill_rect(x + 23, y + 24, 1, 7, 4);
}

/* Door set in a wall: frame, wooden leaf and a handle. */
static void draw_door(int x, int y)
{
    video_fill_rect(x, y, TILE_SIZE, TILE_SIZE, 8);
    video_fill_rect(x + 4, y + 2, 24, 30, 6);
    video_fill_rect(x + 4, y + 2, 24, 2, 14);
    video_fill_rect(x + 8, y + 7, 16, 8, 8);
    video_fill_rect(x + 10, y + 9, 12, 4, 6);
    video_fill_rect(x + 8, y + 18, 16, 8, 8);
    video_fill_rect(x + 10, y + 20, 12, 4, 6);
    video_fill_rect(x + 24, y + 14, 3, 3, 14);
}

static void draw_machine(int x, int y)
{
    video_fill_rect(x, y, TILE_SIZE, TILE_SIZE, 1);
    video_fill_rect(x + 2, y + 2, TILE_SIZE - 4, 2, 15);
    video_fill_rect(x + 2, y + TILE_SIZE - 4, TILE_SIZE - 4, 2, 15);
    video_fill_rect(x + 2, y + 2, 2, TILE_SIZE - 4, 15);
    video_fill_rect(x + TILE_SIZE - 4, y + 2, 2, TILE_SIZE - 4, 15);
    video_fill_rect(x + 6, y + 6, 8, 8, 14);
    video_fill_rect(x + 18, y + 18, 8, 8, 13);
}

static void draw_shelf(int x, int y)
{
    video_fill_rect(x, y, TILE_SIZE, TILE_SIZE, 2);
    video_fill_rect(x + 2, y + 2, TILE_SIZE - 4, 2, 15);
    video_fill_rect(x + 2, y + TILE_SIZE - 4, TILE_SIZE - 4, 2, 15);
    video_fill_rect(x + 2, y + 2, 2, TILE_SIZE - 4, 15);
    video_fill_rect(x + TILE_SIZE - 4, y + 2, 2, TILE_SIZE - 4, 15);
    video_fill_rect(x + 6, y + 8, 6, 16, 7);
    video_fill_rect(x + 18, y + 8, 6, 16, 14);
    video_fill_rect(x + 4, y + 14, 24, 2, 0);
}

static void draw_radiator(int x, int y)
{
    int i;

    draw_floor(x, y);
    video_fill_rect(x + 2, y + 8, 28, 18, 7);
    for (i = 0; i < 28; i += 4)
        video_fill_rect(x + 2 + i, y + 10, 2, 14, 8);
    video_fill_rect(x + 2, y + 8, 28, 2, 15);
    video_fill_rect(x + 2, y + 24, 28, 2, 15);
    video_fill_rect(x + 4, y + 26, 4, 4, 8);
    video_fill_rect(x + 24, y + 26, 4, 4, 8);
}

/* Meter board on the wall: a blue panel with three small dials. */
static void draw_board(int x, int y)
{
    draw_wall(x, y);
    video_fill_rect(x + 4, y + 4, 24, 24, 1);
    video_fill_rect(x + 4, y + 4, 24, 2, 15);
    video_fill_rect(x + 4, y + 26, 24, 2, 15);
    video_fill_rect(x + 4, y + 4, 2, 24, 15);
    video_fill_rect(x + 26, y + 4, 2, 24, 15);
    video_fill_circle(x + 10, y + 16, 3, 7);
    video_fill_circle(x + 16, y + 16, 3, 7);
    video_fill_circle(x + 22, y + 16, 3, 7);
    video_fill_rect(x + 9, y + 15, 2, 1, 4);
    video_fill_rect(x + 15, y + 15, 2, 1, 4);
    video_fill_rect(x + 21, y + 15, 2, 1, 4);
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
    case TILE_DOOR:
        draw_door(x, y);
        break;
    case TILE_MACHINE:
        draw_machine(x, y);
        break;
    case TILE_SHELF:
        draw_shelf(x, y);
        break;
    case TILE_RADIATOR:
        draw_radiator(x, y);
        break;
    case TILE_BOARD:
        draw_board(x, y);
        break;
    default:
        draw_floor(x, y);
        break;
    }
}

/* Name of the current room on a small plate on the top wall. The
   top wall is solid, so the player can never cover the plate. */
static void draw_room_label(void)
{
    const char *name;
    int w, x;

    name = room_names[current_room];
    w = font_text_width(name, 2) + 20;
    x = (VGA_WIDTH - w) / 2;
    video_fill_rect(x, 5, w, 22, 0);
    video_fill_rect(x, 5, w, 1, 7);
    video_fill_rect(x, 26, w, 1, 7);
    video_fill_rect(x, 5, 1, 22, 7);
    video_fill_rect(x + w - 1, 5, 1, 22, 7);
    font_draw_text(x + 10, 9, name, 14, 2);
}

void map_draw(void)
{
    int col, row;

    video_clear(0);
    for (row = 0; row < MAP_ROWS; ++row)
        for (col = 0; col < MAP_COLS; ++col)
            map_draw_tile(col, row);
    draw_room_label();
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
