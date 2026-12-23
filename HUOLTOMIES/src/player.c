#include "player.h"
#include "map.h"
#include "video.h"

/* 12 x 12 pixel sprite. 255 = transparent. */
#define K 0
#define B 1
#define R 4
#define W 7
#define Y 14
#define T 255

static const unsigned char player_sprite[PLAYER_SIZE * PLAYER_SIZE] = {
    T, T, T, K, K, K, K, K, K, T, T, T,
    T, T, K, R, R, R, R, R, R, K, T, T,
    T, T, K, Y, Y, Y, Y, Y, Y, K, T, T,
    T, T, K, Y, K, Y, Y, K, Y, K, T, T,
    T, T, K, Y, Y, Y, Y, Y, Y, K, T, T,
    T, T, T, K, K, K, K, K, K, T, T, T,
    T, T, K, W, W, W, W, W, W, K, T, T,
    T, K, W, W, B, B, B, B, W, W, K, T,
    T, K, W, W, B, B, B, B, W, W, K, T,
    T, K, W, W, B, B, B, B, W, W, K, T,
    T, T, K, W, W, K, K, W, W, K, T, T,
    T, T, K, K, T, T, T, T, K, K, T, T
};

#undef K
#undef B
#undef R
#undef W
#undef Y
#undef T

/* The 12 x 12 drawing is expanded to the 24 x 24 sprite at startup. */
static unsigned char player_sprite24[PLAYER_SIZE * PLAYER_SIZE];

static int px, py;
static int facing = DIR_DOWN;

/* Background under the player, 4 planes x 24 rows x 4 bytes. */
static unsigned char player_bg[4 * PLAYER_SIZE * 4];
static int bg_valid = 0;
static int bg_x = 0, bg_y = 0;

static void build_sprite(void)
{
    int x, y, sx, sy, dx, dy;

    for (y = 0; y < 12; ++y) {
        for (x = 0; x < 12; ++x) {
            for (sy = 0; sy < 2; ++sy) {
                for (sx = 0; sx < 2; ++sx) {
                    dx = x * 2 + sx;
                    dy = y * 2 + sy;
                    player_sprite24[dy * PLAYER_SIZE + dx] =
                        player_sprite[y * 12 + x];
                }
            }
        }
    }
}

static int can_stand(int x, int y)
{
    int right = x + PLAYER_SIZE - 1;
    int bottom = y + PLAYER_SIZE - 1;

    if (x < 0 || y < 0)
        return 0;
    if (map_is_solid(x / TILE_SIZE, y / TILE_SIZE))
        return 0;
    if (map_is_solid(right / TILE_SIZE, y / TILE_SIZE))
        return 0;
    if (map_is_solid(x / TILE_SIZE, bottom / TILE_SIZE))
        return 0;
    if (map_is_solid(right / TILE_SIZE, bottom / TILE_SIZE))
        return 0;
    return 1;
}

void player_init(int tile_col, int tile_row)
{
    build_sprite();
    px = tile_col * TILE_SIZE + (TILE_SIZE - PLAYER_SIZE) / 2;
    py = tile_row * TILE_SIZE + (TILE_SIZE - PLAYER_SIZE) / 2;
}

void player_move(int dx, int dy)
{
    int step;
    int old_x = px, old_y = py;

    if (dx > 0) {
        for (step = 0; step < dx; ++step)
            if (can_stand(px + 1, py))
                ++px;
    } else if (dx < 0) {
        for (step = 0; step < -dx; ++step)
            if (can_stand(px - 1, py))
                --px;
    }

    if (dy > 0) {
        for (step = 0; step < dy; ++step)
            if (can_stand(px, py + 1))
                ++py;
    } else if (dy < 0) {
        for (step = 0; step < -dy; ++step)
            if (can_stand(px, py - 1))
                --py;
    }

    if (px != old_x || py != old_y) {
        if (dx > 0)
            facing = DIR_RIGHT;
        else if (dx < 0)
            facing = DIR_LEFT;
        else if (dy > 0)
            facing = DIR_DOWN;
        else if (dy < 0)
            facing = DIR_UP;
    }
}

void player_set_dir(int dir)
{
    facing = dir;
}

int player_dir(void)
{
    return facing;
}

void player_erase(void)
{
    if (!bg_valid)
        return;
    video_restore_block(bg_x, bg_y, PLAYER_SIZE, PLAYER_SIZE, player_bg);
    bg_valid = 0;
}

void player_draw(void)
{
    video_save_block(px, py, PLAYER_SIZE, PLAYER_SIZE, player_bg);
    bg_x = px;
    bg_y = py;
    bg_valid = 1;
    video_draw_sprite(px, py, player_sprite24, PLAYER_SIZE, PLAYER_SIZE, 255);
}

int player_x(void)
{
    return px;
}

int player_y(void)
{
    return py;
}
