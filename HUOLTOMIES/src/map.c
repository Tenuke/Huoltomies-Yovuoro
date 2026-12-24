#include <stdio.h>
#include "map.h"
#include "video.h"
#include "font.h"
#include "player.h"
#include "shift.h"

/* Room maps.
   # = wall, . = floor, M = machine, T = shelf, C = tool cart,
   R = radiator, B = meter board, D = door, w = window, s = stairs,
   b = bed, f = sofa, k = kitchen counter, a = table, h = bath fixture,
   c = cabinet, p = plant, t = tile floor, u = rug. */
static const char * const room_rows[ROOM_COUNT][MAP_ROWS] = {
    {
        /* PIHA: talon julkisivu ja piha */
        "####################",
        "####################",
        "####################",
        "####################",
        "####################",
        "#....D........D....#",
        "#..................#",
        "#..................#",
        "#.#......#.......#.#",
        "#..................#",
        "#..................#",
        "####################"
    },
    {
        /* PORRASH. A, 1. KRS */
        "##w##w########w##w##",
        "#...........p......#",
        "#..................#",
        "#...............sss#",
        "#...............sssD",
        "#...............sss#",
        "#..................#",
        "#sss...............#",
        "Dsss...............#",
        "#sss.....u.........#",
        "#........u..p......#",
        "####D####D#####D####"
    },
    {
        /* PORRASH. A, 2. KRS */
        "##w##w########w##w##",
        "#...........p......#",
        "#..................#",
        "#sss............sss#",
        "Dsss............sssD",
        "#sss............sss#",
        "#..................#",
        "#..................#",
        "#..................#",
        "#........u.........#",
        "#........u..p......#",
        "####D##########D####"
    },
    {
        /* PORRASH. A, 3. KRS */
        "##w##w########w##w##",
        "#...........p......#",
        "#..................#",
        "#sss...............#",
        "Dsss..............pw",
        "#sss...............#",
        "#..................#",
        "#..................#",
        "#..................#",
        "#........u.........#",
        "#........u..p......#",
        "####D##########D####"
    },
    {
        /* PORRASH. B, 1. KRS */
        "##w##w########w##w##",
        "#...........p......#",
        "#..................#",
        "#...............sss#",
        "#...............sssD",
        "#...............sss#",
        "#..................#",
        "#..................#",
        "w.p................#",
        "#........u.........#",
        "#........u..p......#",
        "####D####D#####D####"
    },
    {
        /* PORRASH. B, 2. KRS */
        "##w##w########w##w##",
        "#...........p......#",
        "#..................#",
        "#sss............sss#",
        "Dsss............sssD",
        "#sss............sss#",
        "#..................#",
        "#..................#",
        "#..................#",
        "#........u.........#",
        "#........u..p......#",
        "####D##########D####"
    },
    {
        /* PORRASH. B, 3. KRS */
        "##w##w########w##w##",
        "#...........p......#",
        "#..................#",
        "#sss...............#",
        "Dsss..............pw",
        "#sss...............#",
        "#..................#",
        "#..................#",
        "#..................#",
        "#........u.........#",
        "#........u..p......#",
        "####D##########D####"
    },
    {
        /* ASUNTO 1: pohja A */
        "##w##w########w##w##",
        "#.R..ff..#tkkkktttt#",
        "#........#ttttttttt#",
        "#...uau.c#tttaatttt#",
        "#...uuu...ttttttttt#",
        "#p.......#ttttttttc#",
        "########...#########",
        "#p.....#...#ttttttt#",
        "w.bb........thhttht#",
        "#....uu#.u.#ttttttt#",
        "#cc....#pu.#tttttct#",
        "#########D##########"
    },
    {
        /* ASUNTO 2: pohja A peilikuvana */
        "##w##w########w##w##",
        "#ttttkkkkt#..ff..R.#",
        "#ttttttttt#........#",
        "#ttttaattt#c.uau...#",
        "#ttttttttt...uuu...#",
        "#ctttttttt#.......p#",
        "#########...########",
        "#ttttttt#...#.....p#",
        "#thtthht........bb.w",
        "#ttttttt#.u.#uu....#",
        "#tcttttt#.up#....cc#",
        "##########D#########"
    },
    {
        /* ASUNTO 3: pohja B */
        "##w##w########w##w##",
        "#ttttth#tkkkktttttt#",
        "#thhttt#ttttttttttt#",
        "#tttttt#ttttttaattt#",
        "#tttttc#ttttttttttc#",
        "####.##.##.#########",
        "#p......#..p#.....c#",
        "wR.uuu..#...#.....c#",
        "#..uau.........bb..#",
        "#..uuu..#.u.#......#",
        "#.fff...#u..#p.uu..#",
        "#########D##########"
    },
    {
        /* ASUNTO 4: pohja B peilikuvana */
        "##w##w########w##w##",
        "#ttttttkkkkt#httttt#",
        "#ttttttttttt#ttthht#",
        "#tttaatttttt#tttttt#",
        "#ctttttttttt#cttttt#",
        "#########.##.##.####",
        "#c.....#p..#......p#",
        "#c.....#...#..uuu.Rw",
        "#..bb.........uau..#",
        "#......#.u.#..uuu..#",
        "#..uu.p#..u#...fff.#",
        "##########D#########"
    },
    {
        /* ASUNTO 5: pohja C */
        "##w##w########w##w##",
        "#.R..ff...c..tkkkkk#",
        "#............tttttk#",
        "#...uau......ttaatk#",
        "#...uuu......tttttt#",
        "#p.........p.tttttt#",
        "########...#########",
        "#p.....#...#ttttttt#",
        "w.bb........thhttht#",
        "#....uu#.u.#ttttttt#",
        "#cc....#pu.#tttttct#",
        "#########D##########"
    },
    {
        /* ASUNTO 6: pohja C peilikuvana */
        "##w##w########w##w##",
        "#kkkkkt..c...ff..R.#",
        "#kttttt............#",
        "#ktaatt......uau...#",
        "#tttttt......uuu...#",
        "#tttttt.p.........p#",
        "#########...########",
        "#ttttttt#...#.....p#",
        "#thtthht........bb.w",
        "#ttttttt#.u.#uu....#",
        "#tcttttt#.up#....cc#",
        "##########D#########"
    },
    {
        /* ASUNTO 7: pohja A peilikuvana */
        "##w##w########w##w##",
        "#ttttkkkkt#..ff..R.#",
        "#ttttttttt#........#",
        "#ttttaattt#c.uau...#",
        "#ttttttttt...uuu...#",
        "#ctttttttt#.......p#",
        "#########...########",
        "#ttttttt#...#.....p#",
        "#thtthht........bb.w",
        "#ttttttt#.u.#uu....#",
        "#tcttttt#.up#....cc#",
        "##########D#########"
    },
    {
        /* ASUNTO 8: pohja B */
        "##w##w########w##w##",
        "#ttttth#tkkkktttttt#",
        "#thhttt#ttttttttttt#",
        "#tttttt#ttttttaattt#",
        "#tttttc#ttttttttttc#",
        "####.##.##.#########",
        "#p......#..p#.....c#",
        "wR.uuu..#...#.....c#",
        "#..uau.........bb..#",
        "#..uuu..#.u.#......#",
        "#.fff...#u..#p.uu..#",
        "#########D##########"
    },
    {
        /* ASUNTO 9: pohja C */
        "##w##w########w##w##",
        "#.R..ff...c..tkkkkk#",
        "#............tttttk#",
        "#...uau......ttaatk#",
        "#...uuu......tttttt#",
        "#p.........p.tttttt#",
        "########...#########",
        "#p.....#...#ttttttt#",
        "w.bb........thhttht#",
        "#....uu#.u.#ttttttt#",
        "#cc....#pu.#tttttct#",
        "#########D##########"
    },
    {
        /* ASUNTO 10: pohja A */
        "##w##w########w##w##",
        "#.R..ff..#tkkkktttt#",
        "#........#ttttttttt#",
        "#...uau.c#tttaatttt#",
        "#...uuu...ttttttttt#",
        "#p.......#ttttttttc#",
        "########...#########",
        "#p.....#...#ttttttt#",
        "w.bb........thhttht#",
        "#....uu#.u.#ttttttt#",
        "#cc....#pu.#tttttct#",
        "#########D##########"
    },
    {
        /* ASUNTO 11: pohja B peilikuvana */
        "##w##w########w##w##",
        "#ttttttkkkkt#httttt#",
        "#ttttttttttt#ttthht#",
        "#tttaatttttt#tttttt#",
        "#ctttttttttt#cttttt#",
        "#########.##.##.####",
        "#c.....#p..#......p#",
        "#c.....#...#..uuu.Rw",
        "#..bb.........uau..#",
        "#......#.u.#..uuu..#",
        "#..uu.p#..u#...fff.#",
        "##########D#########"
    },
    {
        /* ASUNTO 12: pohja C (patteri kohdassa 2,1) */
        "##w##w########w##w##",
        "#.R..ff...c..tkkkkk#",
        "#............tttttk#",
        "#...uau......ttaatk#",
        "#...uuu......tttttt#",
        "#p.........p.tttttt#",
        "########...#########",
        "#p.....#...#ttttttt#",
        "w.bb........thhttht#",
        "#....uu#.u.#ttttttt#",
        "#cc....#pu.#tttttct#",
        "#########D##########"
    },
    {
        /* KELLARI */
        "##D##############D##",
        "#..................#",
        "#..................#",
        "#..................#",
        "#..................#",
        "#..................#",
        "D..................D",
        "#..................#",
        "#....TT......TT....#",
        "#..................#",
        "#.T..............T.#",
        "#########D##########"
    },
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
        "#...C..............#",
        "##D#################"
    },
    {
        /* ILMANVAIHTOKONEHUONE */
        "####################",
        "#..................#",
        "#.....MMMMMM...c...#",
        "#.....MMMMMM.......#",
        "#..................#",
        "#..................#",
        "#..................#",
        "#..................#",
        "#..................#",
        "#..................#",
        "#.TT...............#",
        "#################D##"
    },
    {
        /* SAHKOPAAKESKUS */
        "####################",
        "#..................#",
        "#.MMMMMMMM.MMMMMMM.#",
        "#..................#",
        "#..................#",
        "#..................#",
        "#..................D",
        "#..................#",
        "#..................#",
        "#..................#",
        "#.c................#",
        "####################"
    },
    {
        /* VARASTO */
        "####################",
        "#..................#",
        "#..TTTT....TTTT....#",
        "#..................#",
        "#..................#",
        "#..................#",
        "D..................#",
        "#..................#",
        "#..TTTT....TTTT....#",
        "#..................#",
        "#.TT..........cc...#",
        "####################"
    }
};

static const char * const room_names[ROOM_COUNT] = {
    "PIHA",
    "PORRASH. A, 1. KRS",
    "PORRASH. A, 2. KRS",
    "PORRASH. A, 3. KRS",
    "PORRASH. B, 1. KRS",
    "PORRASH. B, 2. KRS",
    "PORRASH. B, 3. KRS",
    "ASUNTO 1",
    "ASUNTO 2",
    "ASUNTO 3",
    "ASUNTO 4",
    "ASUNTO 5",
    "ASUNTO 6",
    "ASUNTO 7",
    "ASUNTO 8",
    "ASUNTO 9",
    "ASUNTO 10",
    "ASUNTO 11",
    "ASUNTO 12",
    "KELLARI",
    "LAMMONJAKOHUONE",
    "ILMANVAIHTOKONEHUONE",
    "SAHKOPAAKESKUS",
    "VARASTO"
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
    /* Piha ja sisäänkäynnit A ja B. */
    { ROOM_PIHA, 5, 5, ROOM_STAIR_A1, 9, 10, DIR_UP },
    { ROOM_STAIR_A1, 9, 11, ROOM_PIHA, 5, 6, DIR_DOWN },
    { ROOM_PIHA, 14, 5, ROOM_STAIR_B1, 9, 10, DIR_UP },
    { ROOM_STAIR_B1, 9, 11, ROOM_PIHA, 14, 6, DIR_DOWN },

    /* Portaat kerrosten valilla. */
    { ROOM_STAIR_A1, 19, 4, ROOM_STAIR_A2, 1, 4, DIR_RIGHT },
    { ROOM_STAIR_A2, 0, 4, ROOM_STAIR_A1, 18, 4, DIR_LEFT },
    { ROOM_STAIR_A2, 19, 4, ROOM_STAIR_A3, 1, 4, DIR_RIGHT },
    { ROOM_STAIR_A3, 0, 4, ROOM_STAIR_A2, 18, 4, DIR_LEFT },
    { ROOM_STAIR_B1, 19, 4, ROOM_STAIR_B2, 1, 4, DIR_RIGHT },
    { ROOM_STAIR_B2, 0, 4, ROOM_STAIR_B1, 18, 4, DIR_LEFT },
    { ROOM_STAIR_B2, 19, 4, ROOM_STAIR_B3, 1, 4, DIR_RIGHT },
    { ROOM_STAIR_B3, 0, 4, ROOM_STAIR_B2, 18, 4, DIR_LEFT },

    /* Kellarikerros: portaat, lammonjakohuone, IV, sahko, varasto. */
    { ROOM_STAIR_A1, 0, 8, ROOM_KELLARI, 9, 10, DIR_UP },
    { ROOM_KELLARI, 9, 11, ROOM_STAIR_A1, 1, 8, DIR_RIGHT },
    { ROOM_KELLARI, 2, 0, ROOM_HEAT, 2, 10, DIR_UP },
    { ROOM_HEAT, 2, 11, ROOM_KELLARI, 2, 1, DIR_DOWN },
    { ROOM_KELLARI, 17, 0, ROOM_VENT, 17, 10, DIR_UP },
    { ROOM_VENT, 17, 11, ROOM_KELLARI, 17, 1, DIR_DOWN },
    { ROOM_KELLARI, 0, 6, ROOM_ELECTRIC, 18, 6, DIR_LEFT },
    { ROOM_ELECTRIC, 19, 6, ROOM_KELLARI, 1, 6, DIR_RIGHT },
    { ROOM_KELLARI, 19, 6, ROOM_STORAGE, 1, 6, DIR_RIGHT },
    { ROOM_STORAGE, 0, 6, ROOM_KELLARI, 18, 6, DIR_LEFT },

    /* Asunnot: kaksi asuntoa kussakin porrashuoneessa. */
    { ROOM_STAIR_A1, 4, 11, ROOM_APT1, 9, 10, DIR_UP },
    { ROOM_APT1, 9, 11, ROOM_STAIR_A1, 4, 10, DIR_UP },
    { ROOM_STAIR_A1, 15, 11, ROOM_APT2, 10, 10, DIR_UP },
    { ROOM_APT2, 10, 11, ROOM_STAIR_A1, 15, 10, DIR_UP },
    { ROOM_STAIR_A2, 4, 11, ROOM_APT3, 9, 10, DIR_UP },
    { ROOM_APT3, 9, 11, ROOM_STAIR_A2, 4, 10, DIR_UP },
    { ROOM_STAIR_A2, 15, 11, ROOM_APT4, 10, 10, DIR_UP },
    { ROOM_APT4, 10, 11, ROOM_STAIR_A2, 15, 10, DIR_UP },
    { ROOM_STAIR_A3, 4, 11, ROOM_APT5, 9, 10, DIR_UP },
    { ROOM_APT5, 9, 11, ROOM_STAIR_A3, 4, 10, DIR_UP },
    { ROOM_STAIR_A3, 15, 11, ROOM_APT6, 10, 10, DIR_UP },
    { ROOM_APT6, 10, 11, ROOM_STAIR_A3, 15, 10, DIR_UP },
    { ROOM_STAIR_B1, 4, 11, ROOM_APT7, 10, 10, DIR_UP },
    { ROOM_APT7, 10, 11, ROOM_STAIR_B1, 4, 10, DIR_UP },
    { ROOM_STAIR_B1, 15, 11, ROOM_APT8, 9, 10, DIR_UP },
    { ROOM_APT8, 9, 11, ROOM_STAIR_B1, 15, 10, DIR_UP },
    { ROOM_STAIR_B2, 4, 11, ROOM_APT9, 9, 10, DIR_UP },
    { ROOM_APT9, 9, 11, ROOM_STAIR_B2, 4, 10, DIR_UP },
    { ROOM_STAIR_B2, 15, 11, ROOM_APT10, 9, 10, DIR_UP },
    { ROOM_APT10, 9, 11, ROOM_STAIR_B2, 15, 10, DIR_UP },
    { ROOM_STAIR_B3, 4, 11, ROOM_APT11, 10, 10, DIR_UP },
    { ROOM_APT11, 10, 11, ROOM_STAIR_B3, 4, 10, DIR_UP },
    { ROOM_STAIR_B3, 15, 11, ROOM_APT12, 9, 10, DIR_UP },
    { ROOM_APT12, 9, 11, ROOM_STAIR_B3, 15, 10, DIR_UP }
};

#define DOOR_COUNT (int)(sizeof(doors) / sizeof(doors[0]))

#define STYLE_APT   0
#define STYLE_STAIR 1
#define STYLE_BASE  2
#define STYLE_OUT   3

static int current_room = ROOM_HEAT;
static unsigned long visited_mask = 0;

void map_set_room(int room)
{
    if (room >= 0 && room < ROOM_COUNT)
        current_room = room;
}

void map_reset_visited(void)
{
    visited_mask = 0;
}

void map_visit_room(int room)
{
    if (room >= 0 && room < ROOM_COUNT)
        visited_mask |= (1UL << room);
}

int map_room_visited(int room)
{
    if (room < 0 || room >= ROOM_COUNT)
        return 0;
    return (visited_mask & (1UL << room)) ? 1 : 0;
}

int map_visited_count(void)
{
    int i, n;

    n = 0;
    for (i = 0; i < ROOM_COUNT; ++i)
        if (map_room_visited(i))
            ++n;
    return n;
}

unsigned long map_visited_mask(void)
{
    return visited_mask;
}

int map_set_visited_mask(unsigned long mask)
{
    if (mask >> ROOM_COUNT)
        return 0;
    visited_mask = mask;
    return 1;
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

static char char_at(int room, int col, int row)
{
    if (col < 0 || col >= MAP_COLS || row < 0 || row >= MAP_ROWS)
        return '#';
    return room_rows[room][row][col];
}

static unsigned char tile_for_char(char c)
{
    switch (c) {
    case '#': return TILE_WALL;
    case 'M': return TILE_MACHINE;
    case 'T': return TILE_SHELF;
    case 'R': return TILE_RADIATOR;
    case 'B': return TILE_BOARD;
    case 'D': return TILE_DOOR;
    case 'w': return TILE_WINDOW;
    case 's': return TILE_STAIRS;
    case 'b': return TILE_BED;
    case 'f': return TILE_SOFA;
    case 'k': return TILE_COUNTER;
    case 'a': return TILE_TABLE;
    case 'h': return TILE_BATH;
    case 'c': return TILE_CABINET;
    case 'p': return TILE_PLANT;
    case 't': return TILE_TILE;
    case 'u': return TILE_RUG;
    case 'C': return TILE_CART;
    default:  return TILE_FLOOR;
    }
}

static unsigned char tile_at(int col, int row)
{
    return tile_for_char(char_at(current_room, col, row));
}

unsigned char map_tile(int col, int row)
{
    return tile_at(col, row);
}

/* Same floor check for any room without changing the current room.
   Used when validating a saved player position. */
int map_room_is_solid(int room, int col, int row)
{
    unsigned char t;

    if (room < 0 || room >= ROOM_COUNT)
        return 1;
    t = tile_for_char(char_at(room, col, row));
    if (t == TILE_FLOOR || t == TILE_TILE || t == TILE_RUG ||
        t == TILE_STAIRS)
        return 0;
    return 1;
}

int map_is_solid(int col, int row)
{
    return map_room_is_solid(current_room, col, row);
}

static int room_style(int room)
{
    if (room == ROOM_PIHA)
        return STYLE_OUT;
    if (room >= ROOM_STAIR_A1 && room <= ROOM_STAIR_B3)
        return STYLE_STAIR;
    if (room >= ROOM_APT1 && room <= ROOM_APT12)
        return STYLE_APT;
    return STYLE_BASE;
}

/* Apartment number shown on a door, or 0 if the door is not an
   apartment door. */
static int door_apt_number(int room, int col, int row)
{
    int i;

    if (room >= ROOM_APT1 && room <= ROOM_APT12)
        return room - ROOM_APT1 + 1;
    for (i = 0; i < DOOR_COUNT; ++i) {
        if (doors[i].room == room && doors[i].col == col &&
            doors[i].row == row) {
            if (doors[i].to_room >= ROOM_APT1 &&
                doors[i].to_room <= ROOM_APT12)
                return doors[i].to_room - ROOM_APT1 + 1;
            return 0;
        }
    }
    return 0;
}

/* ---- Wall and floor styles ---- */

static void draw_wall_for(int x, int y, int style)
{
    if (style == STYLE_APT) {
        /* Light plaster wall with a wooden baseboard. */
        video_fill_rect(x, y, TILE_SIZE, TILE_SIZE, 7);
        video_fill_rect(x + 9, y + 9, 2, 2, 8);
        video_fill_rect(x + 21, y + 17, 2, 2, 8);
        video_fill_rect(x, y + 27, TILE_SIZE, 5, 6);
        video_fill_rect(x, y + 27, TILE_SIZE, 1, 8);
    } else if (style == STYLE_STAIR) {
        /* Blue-grey painted wall with a dark dado. */
        video_fill_rect(x, y, TILE_SIZE, TILE_SIZE, 9);
        video_fill_rect(x, y + 24, TILE_SIZE, 8, 8);
        video_fill_rect(x, y + 24, TILE_SIZE, 1, 7);
        video_fill_rect(x, y + 31, TILE_SIZE, 1, 0);
    } else {
        /* Basement and technical rooms: brick wall. */
        video_fill_rect(x, y, TILE_SIZE, TILE_SIZE, 6);
        video_fill_rect(x, y + 7, TILE_SIZE, 1, 8);
        video_fill_rect(x, y + 15, TILE_SIZE, 1, 8);
        video_fill_rect(x, y + 23, TILE_SIZE, 1, 8);
        video_fill_rect(x, y + 31, TILE_SIZE, 1, 8);
        video_fill_rect(x + 15, y, 1, 7, 8);
        video_fill_rect(x + 7, y + 8, 1, 7, 8);
        video_fill_rect(x + 23, y + 8, 1, 7, 8);
        video_fill_rect(x + 15, y + 16, 1, 7, 8);
        video_fill_rect(x + 7, y + 24, 1, 7, 8);
        video_fill_rect(x + 23, y + 24, 1, 7, 8);
    }
}

static void draw_floor_wood(int x, int y)
{
    int row, col;

    /* Long staggered parquet boards instead of brick-like blocks. */
    col = x / TILE_SIZE;
    video_fill_rect(x, y, TILE_SIZE, TILE_SIZE, 6);
    for (row = 0; row < 4; ++row) {
        video_fill_rect(x, y + row * 8, TILE_SIZE, 1, 12);
        video_fill_rect(x, y + row * 8 + 7, TILE_SIZE, 1, 8);
        if (((col + row * 5) & 3) == 0)
            video_fill_rect(x + 15, y + row * 8, 1, 7, 8);
    }
}

static void draw_floor_linoleum(int x, int y)
{
    video_fill_rect(x, y, TILE_SIZE, TILE_SIZE, 8);
    video_fill_rect(x + 4, y + 5, 3, 2, 7);
    video_fill_rect(x + 15, y + 3, 2, 2, 7);
    video_fill_rect(x + 24, y + 8, 3, 2, 7);
    video_fill_rect(x + 9, y + 14, 2, 3, 7);
    video_fill_rect(x + 19, y + 17, 3, 2, 7);
    video_fill_rect(x + 4, y + 24, 2, 2, 7);
    video_fill_rect(x + 14, y + 26, 3, 2, 7);
    video_fill_rect(x + 25, y + 23, 2, 3, 7);
}

static void draw_floor_concrete(int x, int y)
{
    video_fill_rect(x, y, TILE_SIZE, TILE_SIZE, 8);
    video_fill_rect(x + 5, y + 6, 2, 2, 7);
    video_fill_rect(x + 16, y + 4, 2, 2, 7);
    video_fill_rect(x + 25, y + 11, 2, 2, 7);
    video_fill_rect(x + 9, y + 17, 2, 2, 7);
    video_fill_rect(x + 20, y + 22, 2, 2, 7);
    video_fill_rect(x + 6, y + 27, 2, 2, 7);
    video_fill_rect(x + 27, y + 28, 2, 2, 7);
}

static void draw_floor_for(int x, int y, int style)
{
    if (style == STYLE_APT)
        draw_floor_wood(x, y);
    else if (style == STYLE_STAIR)
        draw_floor_linoleum(x, y);
    else
        draw_floor_concrete(x, y);
}

static void draw_tile_floor(int x, int y)
{
    video_fill_rect(x, y, TILE_SIZE, TILE_SIZE, 15);
    video_fill_rect(x + 16, y, 16, 16, 7);
    video_fill_rect(x, y + 16, 16, 16, 7);
    video_fill_rect(x, y, 1, TILE_SIZE, 8);
    video_fill_rect(x, y, TILE_SIZE, 1, 8);
    video_fill_rect(x + 16, y, 1, TILE_SIZE, 8);
    video_fill_rect(x, y + 16, TILE_SIZE, 1, 8);
}

static int on_tiled_floor(int room, int col, int row)
{
    static const int dc[5] = { 0, 1, -1, 0, 0 };
    static const int dr[5] = { 0, 0, 0, 1, -1 };
    int i;
    char c;

    for (i = 0; i < 5; ++i) {
        c = char_at(room, col + dc[i], row + dr[i]);
        if (c == 't' || c == 'h' || c == 'k')
            return 1;
    }
    return 0;
}

/* ---- Outside: back yard and building facade ---- */

/* Fill a part of the facade scene, clipped to one tile. */
static void p_fill(int tx, int ty, int gx, int gy, int gw, int gh,
                   unsigned char color)
{
    int x0, y0, x1, y1;

    if (gw <= 0 || gh <= 0)
        return;
    if (gx >= tx + TILE_SIZE || gy >= ty + TILE_SIZE ||
        gx + gw <= tx || gy + gh <= ty)
        return;
    x0 = gx < tx ? tx : gx;
    y0 = gy < ty ? ty : gy;
    x1 = gx + gw > tx + TILE_SIZE ? tx + TILE_SIZE : gx + gw;
    y1 = gy + gh > ty + TILE_SIZE ? ty + TILE_SIZE : gy + gh;
    video_fill_rect(x0, y0, x1 - x0, y1 - y0, color);
}

static void draw_outside_tree(int x, int y)
{
    video_fill_rect(x + 3, y + 29, 26, 3, 15);
    video_fill_rect(x + 14, y + 27, 4, 5, 6);
    video_fill_circle(x + 16, y + 23, 11, 2);
    video_fill_circle(x + 16, y + 15, 9, 2);
    video_fill_circle(x + 16, y + 8, 6, 2);
    video_fill_rect(x + 8, y + 20, 16, 2, 10);
    video_fill_rect(x + 10, y + 13, 12, 2, 15);
    video_fill_rect(x + 13, y + 7, 6, 2, 15);
}

static void draw_outside_snowman(int x, int y)
{
    video_fill_rect(x + 3, y + 29, 26, 3, 15);
    video_draw_line(x + 8, y + 20, x + 2, y + 15, 6);
    video_draw_line(x + 24, y + 20, x + 30, y + 15, 6);
    video_fill_circle(x + 17, y + 23, 9, 8);
    video_fill_circle(x + 16, y + 23, 8, 15);
    video_fill_circle(x + 17, y + 11, 6, 8);
    video_fill_circle(x + 16, y + 11, 5, 15);
    video_fill_rect(x + 9, y + 4, 14, 2, 0);
    video_fill_rect(x + 12, y, 8, 5, 0);
    video_fill_rect(x + 13, y + 10, 2, 2, 0);
    video_fill_rect(x + 18, y + 10, 2, 2, 0);
    video_fill_rect(x + 16, y + 12, 5, 2, 6);
    video_fill_rect(x + 10, y + 15, 12, 2, 4);
    video_fill_rect(x + 15, y + 18, 2, 2, 0);
    video_fill_rect(x + 15, y + 22, 2, 2, 0);
}

static void draw_outside_tile(int col, int row)
{
    static const int window_cols[6] = { 2, 5, 8, 11, 14, 17 };
    static const unsigned char window_lit[3][6] = {
        { 1, 0, 1, 0, 0, 1 },
        { 0, 1, 0, 1, 0, 0 },
        { 1, 0, 0, 1, 0, 0 }
    };
    int x, y, gy, gx, f, i, wc, wy, wx, lit, on_path;

    x = col * TILE_SIZE;
    y = row * TILE_SIZE;

    if (row <= 5) {
        /* Night sky with a few stars. */
        p_fill(x, y, 0, 0, 640, 192, 1);
        p_fill(x, y, 40, 3, 2, 2, 15);
        p_fill(x, y, 112, 5, 2, 2, 7);
        p_fill(x, y, 204, 2, 2, 2, 15);
        p_fill(x, y, 296, 5, 2, 2, 7);
        p_fill(x, y, 402, 3, 2, 2, 15);
        p_fill(x, y, 512, 5, 2, 2, 7);
        p_fill(x, y, 598, 2, 2, 2, 15);

        /* Snow-covered roof. */
        p_fill(x, y, 18, 10, 604, 10, 15);
        p_fill(x, y, 24, 20, 592, 3, 8);
        p_fill(x, y, 70, 7, 50, 4, 15);
        p_fill(x, y, 230, 8, 70, 3, 15);
        p_fill(x, y, 430, 7, 60, 4, 15);

        /* Building frame and facade. */
        p_fill(x, y, 24, 22, 8, 170, 8);
        p_fill(x, y, 608, 22, 8, 170, 8);
        p_fill(x, y, 32, 22, 576, 170, 6);
        for (gy = 24; gy < 184; gy += 8) {
            p_fill(x, y, 32, gy + 6, 576, 1, 8);
            for (gx = 32 + ((((gy - 24) / 8) & 1) ? 8 : 0); gx < 608;
                 gx += 16)
                p_fill(x, y, gx, gy, 1, 6, 8);
        }
        p_fill(x, y, 24, 184, 592, 8, 8);

        /* Windows on three floors; some are lit. */
        for (f = 0; f < 3; ++f) {
            wy = 36 + f * 49;
            for (i = 0; i < 6; ++i) {
                wc = window_cols[i];
                if (f == 2 && (wc == 5 || wc == 14))
                    continue;
                lit = window_lit[f][i];
                wx = wc * TILE_SIZE + 6;
                p_fill(x, y, wx - 2, wy - 2, 24, 26, 8);
                p_fill(x, y, wx - 1, wy - 1, 22, 24, 7);
                p_fill(x, y, wx, wy, 20, 22, lit ? 14 : 1);
                if (lit) {
                    p_fill(x, y, wx, wy, 3, 22, 12);
                    p_fill(x, y, wx + 17, wy, 3, 22, 12);
                } else {
                    p_fill(x, y, wx + 3, wy + 4, 7, 2, 9);
                    p_fill(x, y, wx + 7, wy + 9, 5, 2, 9);
                    p_fill(x, y, wx + 13, wy + 14, 4, 2, 9);
                }
                p_fill(x, y, wx + 9, wy, 2, 22, 7);
                p_fill(x, y, wx, wy + 10, 20, 2, 7);
                p_fill(x, y, wx - 3, wy + 22, 26, 3, 15);
            }
        }

        /* Entrance doors A and B in the row 5 tiles. */
        if (row == 5 && (col == 5 || col == 14)) {
            p_fill(x, y, x + 2, y + 2, 28, 30, 8);
            p_fill(x, y, x + 4, y + 4, 24, 28, 7);
            p_fill(x, y, x + 6, y + 6, 20, 26, 6);
            p_fill(x, y, x + 8, y + 7, 16, 10, 1);
            font_draw_text(x + 13, y + 8, col == 5 ? "A" : "B", 14, 1);
            p_fill(x, y, x + 8, y + 19, 16, 10, 8);
            p_fill(x, y, x + 9, y + 20, 14, 8, 6);
            p_fill(x, y, x + 23, y + 21, 2, 3, 14);
            p_fill(x, y, x + 12, y, 8, 2, 14);
            p_fill(x, y, x + 1, y + 30, 30, 2, 7);
        }
        return;
    }

    /* Yard: snow, shovelled paths, snow banks and decorations. */
    p_fill(x, y, 0, 192, 640, 160, 7);
    p_fill(x, y, 24, 192, 592, 6, 15);
    p_fill(x, y, 128, 192, 96, 160, 8);
    p_fill(x, y, 416, 192, 96, 160, 8);
    p_fill(x, y, 128, 320, 384, 32, 8);

    if (col >= 1 && col <= 18 && row >= 6 && row <= 10) {
        on_path = ((col >= 4 && col <= 6) || (col >= 13 && col <= 15) ||
                   (row == 10 && col >= 4 && col <= 15));
        if (on_path) {
            video_fill_rect(x + 4 + ((col + row) & 3) * 3, y + 7, 10, 2, 7);
            video_fill_rect(x + 17, y + 21, 9, 2, 7);
            video_fill_rect(x + 8, y + 15, 4, 1, 7);
        } else {
            video_fill_rect(x + 3 + ((col + row) & 3) * 3, y + 6, 9, 2, 15);
            video_fill_rect(x + 16, y + 19, 10, 2, 15);
            video_fill_rect(x + 6, y + 28, 5, 1, 15);
        }
    }

    if (row == 8 && (col == 2 || col == 17)) {
        draw_outside_tree(x, y);
        return;
    }
    if (row == 8 && col == 9) {
        draw_outside_snowman(x, y);
        return;
    }
    if (row == 11) {
        video_fill_rect(x, y, TILE_SIZE, TILE_SIZE, 7);
        video_fill_rect(x, y, TILE_SIZE, 12, 15);
        video_fill_rect(x, y + 12, TILE_SIZE, 2, 8);
        return;
    }
    if (col == 0 || col == 19) {
        video_fill_rect(x, y, TILE_SIZE, TILE_SIZE, 7);
        if (col == 0) {
            video_fill_rect(x + 16, y, 16, TILE_SIZE, 15);
            video_fill_rect(x + 14, y, 2, TILE_SIZE, 8);
            video_fill_rect(x + 20, y + 5, 8, 2, 15);
        } else {
            video_fill_rect(x, y, 16, TILE_SIZE, 15);
            video_fill_rect(x + 16, y, 2, TILE_SIZE, 8);
            video_fill_rect(x + 4, y + 8, 8, 2, 15);
        }
    }
}

/* ---- Interior tiles ---- */

static void draw_window(int x, int y)
{
    video_fill_rect(x + 2, y + 3, 28, 26, 8);
    video_fill_rect(x + 3, y + 4, 26, 24, 7);
    video_fill_rect(x + 5, y + 6, 22, 20, 1);
    video_fill_rect(x + 7, y + 9, 6, 2, 9);
    video_fill_rect(x + 9, y + 13, 4, 2, 9);
    video_fill_rect(x + 19, y + 9, 4, 2, 9);
    video_fill_rect(x + 5, y + 6, 3, 20, 12);
    video_fill_rect(x + 24, y + 6, 3, 20, 12);
    video_fill_rect(x + 15, y + 6, 2, 20, 7);
    video_fill_rect(x + 5, y + 15, 22, 2, 7);
    video_fill_rect(x + 1, y + 27, 30, 3, 15);
    video_fill_rect(x + 1, y + 29, 30, 1, 7);
}

static void draw_door(int x, int y, int room, int col, int row)
{
    int apt, tw, tx;
    char buf[4];

    draw_wall_for(x, y, room_style(room));
    video_fill_rect(x + 3, y + 1, 26, 31, 8);
    video_fill_rect(x + 5, y + 2, 22, 30, 7);
    video_fill_rect(x + 6, y + 4, 20, 28, 6);
    apt = door_apt_number(room, col, row);
    if (apt > 0) {
        /* Number plate on the upper panel. */
        video_fill_rect(x + 7, y + 6, 18, 12, 8);
        video_fill_rect(x + 8, y + 7, 16, 10, 15);
        sprintf(buf, "%d", apt);
        tw = font_text_width(buf, 1);
        tx = x + 8 + (16 - tw) / 2;
        font_draw_text(tx, y + 9, buf, 0, 1);
    } else {
        video_fill_rect(x + 8, y + 7, 16, 10, 8);
        video_fill_rect(x + 9, y + 8, 14, 8, 1);
        video_fill_rect(x + 11, y + 10, 3, 2, 9);
    }
    video_fill_rect(x + 8, y + 19, 16, 10, 8);
    video_fill_rect(x + 9, y + 20, 14, 8, 6);
    video_fill_rect(x + 23, y + 22, 2, 3, 14);
}

static void draw_machine(int x, int y, int room)
{
    int i;

    if (room == ROOM_VENT) {
        /* Air handling unit: grey metal box with grille and fan. */
        video_fill_rect(x + 1, y + 1, 30, 30, 8);
        video_fill_rect(x + 2, y + 2, 28, 28, 7);
        video_fill_rect(x + 2, y + 2, 28, 2, 15);
        for (i = 0; i < 4; ++i)
            video_fill_rect(x + 5, y + 7 + i * 4, 14, 2, 0);
        video_fill_circle(x + 24, y + 13, 5, 0);
        video_fill_circle(x + 24, y + 13, 4, 8);
        video_fill_rect(x + 23, y + 9, 2, 8, 7);
        video_fill_rect(x + 20, y + 12, 8, 2, 7);
        video_fill_rect(x + 5, y + 25, 5, 4, 10);
        video_fill_rect(x + 12, y + 25, 5, 4, 14);
        video_fill_rect(x + 2, y + 29, 28, 1, 8);
    } else if (room == ROOM_ELECTRIC) {
        /* Switchgear cabinet: grey door with indicator lights. */
        video_fill_rect(x + 2, y + 1, 28, 30, 8);
        video_fill_rect(x + 3, y + 2, 26, 28, 7);
        video_fill_rect(x + 15, y + 2, 2, 28, 8);
        video_fill_rect(x + 6, y + 6, 4, 4, 14);
        video_fill_rect(x + 11, y + 6, 3, 4, 10);
        video_fill_rect(x + 19, y + 5, 7, 7, 14);
        video_fill_rect(x + 21, y + 7, 3, 3, 0);
        video_fill_rect(x + 11, y + 15, 2, 6, 8);
        video_fill_rect(x + 19, y + 15, 2, 6, 8);
        video_fill_rect(x + 6, y + 24, 7, 2, 0);
        video_fill_rect(x + 19, y + 24, 7, 2, 0);
    } else {
        /* Heat distribution room: blue machine or meter. */
        video_fill_rect(x, y, TILE_SIZE, TILE_SIZE, 1);
        video_fill_rect(x + 2, y + 2, TILE_SIZE - 4, 2, 15);
        video_fill_rect(x + 2, y + TILE_SIZE - 4, TILE_SIZE - 4, 2, 15);
        video_fill_rect(x + 2, y + 2, 2, TILE_SIZE - 4, 15);
        video_fill_rect(x + TILE_SIZE - 4, y + 2, 2, TILE_SIZE - 4, 15);
        video_fill_rect(x + 6, y + 6, 8, 8, 14);
        video_fill_rect(x + 18, y + 18, 8, 8, 13);
    }
}

static void draw_shelf(int x, int y)
{
    video_fill_rect(x, y, TILE_SIZE, TILE_SIZE, 6);
    video_fill_rect(x, y, TILE_SIZE, 2, 8);
    video_fill_rect(x, y + TILE_SIZE - 2, TILE_SIZE, 2, 8);
    video_fill_rect(x, y, 2, TILE_SIZE, 8);
    video_fill_rect(x + TILE_SIZE - 2, y, 2, TILE_SIZE, 8);
    video_fill_rect(x + 2, y + 10, 28, 2, 8);
    video_fill_rect(x + 2, y + 21, 28, 2, 8);
    video_fill_rect(x + 4, y + 3, 6, 6, 7);
    video_fill_rect(x + 12, y + 2, 7, 7, 14);
    video_fill_rect(x + 22, y + 4, 5, 5, 9);
    video_fill_rect(x + 5, y + 12, 8, 8, 9);
    video_fill_rect(x + 15, y + 13, 6, 7, 15);
    video_fill_rect(x + 23, y + 12, 5, 8, 4);
    video_fill_rect(x + 4, y + 23, 7, 6, 14);
    video_fill_rect(x + 13, y + 23, 8, 6, 7);
    video_fill_rect(x + 23, y + 23, 5, 6, 2);
}

static void draw_cart(int x, int y)
{
    video_fill_rect(x + 4, y + 7, 24, 18, 4);
    video_fill_rect(x + 4, y + 7, 24, 3, 12);
    video_fill_rect(x + 4, y + 16, 24, 1, 8);
    video_fill_rect(x + 11, y + 11, 10, 2, 14);
    video_fill_rect(x + 11, y + 20, 10, 2, 14);
    video_fill_rect(x + 26, y + 4, 3, 7, 8);
    video_fill_rect(x + 22, y + 4, 7, 2, 8);
    video_fill_circle(x + 9, y + 27, 4, 8);
    video_fill_circle(x + 9, y + 27, 2, 0);
    video_fill_circle(x + 23, y + 27, 4, 8);
    video_fill_circle(x + 23, y + 27, 2, 0);
}

static void draw_radiator(int x, int y, int style)
{
    int i;

    draw_floor_for(x, y, style);
    video_fill_rect(x + 2, y + 8, 28, 18, 15);
    for (i = 0; i < 28; i += 4)
        video_fill_rect(x + 2 + i, y + 10, 2, 14, 7);
    video_fill_rect(x + 2, y + 8, 28, 2, 15);
    video_fill_rect(x + 2, y + 24, 28, 2, 15);
    video_fill_rect(x + 4, y + 26, 4, 4, 8);
    video_fill_rect(x + 24, y + 26, 4, 4, 8);
    video_fill_rect(x + 14, y + 2, 4, 6, 7);
}

static void draw_board(int x, int y, int style)
{
    draw_wall_for(x, y, style);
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

static void draw_rug_pattern(int x, int y)
{
    video_fill_rect(x, y, TILE_SIZE, TILE_SIZE, 4);
    video_fill_rect(x + 4, y + 4, 24, 24, 12);
    video_fill_rect(x + 8, y + 8, 16, 16, 4);
    video_fill_rect(x + 12, y + 12, 8, 8, 14);
}

static void draw_stairs(int x, int y, int col, int row)
{
    int i, y0;

    /* Four steps per tile: shadow, grey tread, dark riser and a
       light nosing. Rails run along the outer edges of the flight. */
    for (i = 0; i < 4; ++i) {
        y0 = y + i * 8;
        video_fill_rect(x, y0, TILE_SIZE, 1, 8);
        video_fill_rect(x, y0 + 1, TILE_SIZE, 3, 7);
        video_fill_rect(x, y0 + 4, TILE_SIZE, 3, 8);
        video_fill_rect(x, y0 + 7, TILE_SIZE, 1, 15);
    }
    video_fill_rect(x, y + 31, TILE_SIZE, 1, 0);
    if (tile_at(col - 1, row) != TILE_STAIRS) {
        video_fill_rect(x, y, 3, TILE_SIZE, 0);
        video_fill_rect(x + 1, y, 1, TILE_SIZE, 7);
    }
    if (tile_at(col + 1, row) != TILE_STAIRS) {
        video_fill_rect(x + 29, y, 3, TILE_SIZE, 0);
        video_fill_rect(x + 30, y, 1, TILE_SIZE, 7);
    }
}

static void draw_bed(int x, int y)
{
    video_fill_rect(x + 2, y + 1, 28, 30, 6);
    video_fill_rect(x + 4, y + 3, 24, 26, 15);
    video_fill_rect(x + 5, y + 5, 22, 8, 8);
    video_fill_rect(x + 6, y + 6, 20, 6, 15);
    video_fill_rect(x + 4, y + 15, 24, 14, 1);
    video_fill_rect(x + 4, y + 15, 24, 2, 9);
    video_fill_rect(x + 4, y + 22, 24, 1, 9);
}

static void draw_sofa(int x, int y)
{
    video_fill_rect(x + 1, y + 4, 30, 10, 1);
    video_fill_rect(x + 1, y + 4, 30, 2, 9);
    video_fill_rect(x + 1, y + 12, 5, 17, 1);
    video_fill_rect(x + 26, y + 12, 5, 17, 1);
    video_fill_rect(x + 6, y + 13, 20, 15, 9);
    video_fill_rect(x + 15, y + 13, 1, 15, 1);
    video_fill_rect(x + 6, y + 26, 20, 3, 1);
    video_fill_rect(x + 2, y + 29, 3, 3, 0);
    video_fill_rect(x + 27, y + 29, 3, 3, 0);
}

static void draw_counter(int x, int y, int col, int row)
{
    video_fill_rect(x + 1, y + 2, 30, 29, 7);
    video_fill_rect(x + 1, y + 2, 30, 1, 15);
    video_fill_rect(x + 1, y + 20, 30, 11, 6);
    video_fill_rect(x + 1, y + 20, 30, 1, 8);
    video_fill_rect(x + 15, y + 21, 1, 9, 8);
    video_fill_rect(x + 12, y + 23, 2, 4, 14);
    video_fill_rect(x + 18, y + 23, 2, 4, 14);
    if (((col + row) & 1) == 0) {
        /* Sink. */
        video_fill_rect(x + 7, y + 5, 18, 13, 8);
        video_fill_rect(x + 9, y + 7, 14, 9, 9);
        video_fill_rect(x + 15, y + 10, 2, 2, 0);
        video_fill_rect(x + 15, y + 2, 2, 5, 8);
        video_fill_rect(x + 13, y + 2, 6, 2, 8);
    } else {
        /* Stove. */
        video_fill_rect(x + 4, y + 4, 24, 15, 0);
        video_fill_circle(x + 10, y + 8, 2, 8);
        video_fill_circle(x + 22, y + 8, 2, 8);
        video_fill_circle(x + 10, y + 15, 2, 8);
        video_fill_circle(x + 22, y + 15, 2, 8);
        video_fill_rect(x + 25, y + 5, 2, 2, 14);
    }
}

static void draw_table(int x, int y)
{
    video_fill_rect(x + 2, y + 5, 28, 22, 8);
    video_fill_rect(x + 4, y + 7, 24, 18, 6);
    video_fill_rect(x + 5, y + 8, 22, 1, 12);
    video_fill_circle(x + 13, y + 16, 4, 15);
    video_fill_circle(x + 13, y + 16, 2, 7);
    video_fill_rect(x + 20, y + 10, 5, 5, 14);
    video_fill_rect(x + 21, y + 9, 3, 1, 8);
}

static void draw_bath(int x, int y, int col, int row)
{
    if (((col + row) & 1) == 0) {
        /* Wash basin. */
        video_fill_rect(x + 3, y + 8, 26, 19, 8);
        video_fill_rect(x + 5, y + 10, 22, 15, 15);
        video_fill_rect(x + 8, y + 12, 16, 11, 9);
        video_fill_rect(x + 15, y + 17, 2, 2, 0);
        video_fill_rect(x + 15, y + 4, 2, 7, 8);
        video_fill_rect(x + 11, y + 4, 10, 2, 8);
    } else {
        /* Toilet. */
        video_fill_rect(x + 8, y + 3, 16, 11, 15);
        video_fill_rect(x + 8, y + 3, 16, 2, 7);
        video_fill_rect(x + 8, y + 12, 16, 2, 7);
        video_fill_circle(x + 16, y + 21, 9, 8);
        video_fill_circle(x + 16, y + 21, 8, 15);
        video_fill_circle(x + 16, y + 22, 4, 9);
    }
}

static void draw_cabinet(int x, int y)
{
    video_fill_rect(x + 2, y + 2, 28, 29, 6);
    video_fill_rect(x + 4, y + 4, 24, 26, 7);
    video_fill_rect(x + 14, y + 4, 2, 26, 8);
    video_fill_rect(x + 6, y + 6, 7, 22, 15);
    video_fill_rect(x + 17, y + 6, 7, 22, 15);
    video_fill_rect(x + 12, y + 16, 2, 4, 14);
    video_fill_rect(x + 18, y + 16, 2, 4, 14);
}

static void draw_plant(int x, int y)
{
    int i;

    video_fill_rect(x + 11, y + 22, 10, 8, 6);
    video_fill_rect(x + 10, y + 21, 12, 2, 4);
    video_fill_circle(x + 16, y + 14, 9, 2);
    video_fill_circle(x + 11, y + 12, 5, 2);
    video_fill_circle(x + 21, y + 12, 5, 2);
    video_fill_circle(x + 16, y + 8, 5, 2);
    video_fill_circle(x + 12, y + 10, 3, 10);
    video_fill_circle(x + 20, y + 14, 3, 10);
    for (i = 0; i < 2; ++i)
        video_fill_rect(x + 16 + i * 3, y + 16, 2, 2, 10);
}

void map_draw_tile(int col, int row)
{
    int x, y, style, bg, room;
    unsigned char t;

    if (col < 0 || col >= MAP_COLS || row < 0 || row >= MAP_ROWS)
        return;
    x = col * TILE_SIZE;
    y = row * TILE_SIZE;
    room = current_room;
    if (room == ROOM_PIHA) {
        draw_outside_tile(col, row);
        return;
    }
    style = room_style(room);
    t = tile_at(col, row);
    switch (t) {
    case TILE_WALL:
        draw_wall_for(x, y, style);
        break;
    case TILE_WINDOW:
        draw_wall_for(x, y, style);
        draw_window(x, y);
        break;
    case TILE_DOOR:
        draw_door(x, y, room, col, row);
        break;
    case TILE_MACHINE:
        draw_floor_for(x, y, style);
        draw_machine(x, y, room);
        break;
    case TILE_SHELF:
        draw_floor_for(x, y, style);
        draw_shelf(x, y);
        break;
    case TILE_CART:
        draw_floor_for(x, y, style);
        draw_cart(x, y);
        break;
    case TILE_RADIATOR:
        draw_radiator(x, y, style);
        break;
    case TILE_BOARD:
        draw_board(x, y, style);
        break;
    case TILE_TILE:
        draw_tile_floor(x, y);
        break;
    case TILE_RUG:
        draw_floor_for(x, y, style);
        draw_rug_pattern(x, y);
        break;
    case TILE_STAIRS:
        draw_floor_for(x, y, style);
        draw_stairs(x, y, col, row);
        break;
    case TILE_COUNTER:
        draw_tile_floor(x, y);
        draw_counter(x, y, col, row);
        break;
    case TILE_BATH:
        draw_tile_floor(x, y);
        draw_bath(x, y, col, row);
        break;
    case TILE_BED:
        bg = (style == STYLE_APT && on_tiled_floor(room, col, row));
        if (bg)
            draw_tile_floor(x, y);
        else
            draw_floor_for(x, y, style);
        draw_bed(x, y);
        break;
    case TILE_SOFA:
        bg = (style == STYLE_APT && on_tiled_floor(room, col, row));
        if (bg)
            draw_tile_floor(x, y);
        else
            draw_floor_for(x, y, style);
        draw_sofa(x, y);
        break;
    case TILE_TABLE:
        bg = (style == STYLE_APT && on_tiled_floor(room, col, row));
        if (bg)
            draw_tile_floor(x, y);
        else
            draw_floor_for(x, y, style);
        draw_table(x, y);
        break;
    case TILE_CABINET:
        bg = (style == STYLE_APT && on_tiled_floor(room, col, row));
        if (bg)
            draw_tile_floor(x, y);
        else
            draw_floor_for(x, y, style);
        draw_cabinet(x, y);
        break;
    case TILE_PLANT:
        bg = (style == STYLE_APT && on_tiled_floor(room, col, row));
        if (bg)
            draw_tile_floor(x, y);
        else
            draw_floor_for(x, y, style);
        draw_plant(x, y);
        break;
    default:
        draw_floor_for(x, y, style);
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

/* Night number on a small plate in the top right corner. */
static void draw_night_label(void)
{
    char buf[12];
    int w, x;

    shift_night_text(buf);
    w = font_text_width(buf, 2) + 20;
    x = VGA_WIDTH - w - 8;
    video_fill_rect(x, 5, w, 22, 0);
    video_fill_rect(x, 5, w, 1, 7);
    video_fill_rect(x, 26, w, 1, 7);
    video_fill_rect(x, 5, 1, 22, 7);
    video_fill_rect(x + w - 1, 5, 1, 22, 7);
    font_draw_text(x + 10, 9, buf, 14, 2);
}

void map_draw(void)
{
    int col, row;

    video_clear(0);
    for (row = 0; row < MAP_ROWS; ++row)
        for (col = 0; col < MAP_COLS; ++col)
            map_draw_tile(col, row);
    draw_room_label();
    draw_night_label();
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
