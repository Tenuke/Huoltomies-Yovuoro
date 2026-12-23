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
/* Work buffer for the area covered by the old and the new sprite. */
#define U_MAX_WIDTH  6
#define U_MAX_HEIGHT 32
static unsigned char ubuf[4 * U_MAX_HEIGHT * U_MAX_WIDTH];

static int window_bytes(int x)
{
    return ((x + PLAYER_SIZE - 1) >> 3) - (x >> 3) + 1;
}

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
    bg_valid = 0;
}

void player_place(int x, int y, int dir)
{
    build_sprite();
    px = x;
    py = y;
    facing = dir;
    bg_valid = 0;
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

void player_forget(void)
{
    bg_valid = 0;
}

/* Draw the player without a blank moment. The area covered by the old
   sprite and the new sprite is built in memory: clean background with
   the pixels of the new sprite on top, and then written to the screen
   in one pass. The clean background under the old sprite comes from the
   saved buffer; outside it the screen already shows the background. */
void player_draw(void)
{
    int nbx0, nbytes, nbx1, ny0, ny1;
    int obx0 = 0, obytes = 0, obx1 = -1, oy0 = 0, oy1 = -1;
    int ubx0, ubx1, ubytes, uy0, uy1, uh;
    int plane, row, i, sx, sy, color, bx, bit;

    nbx0 = px >> 3;
    nbytes = window_bytes(px);
    nbx1 = nbx0 + nbytes - 1;
    ny0 = py;
    ny1 = py + PLAYER_SIZE - 1;

    if (bg_valid) {
        obx0 = bg_x >> 3;
        obytes = window_bytes(bg_x);
        obx1 = obx0 + obytes - 1;
        oy0 = bg_y;
        oy1 = bg_y + PLAYER_SIZE - 1;
        ubx0 = (obx0 < nbx0) ? obx0 : nbx0;
        ubx1 = (obx1 > nbx1) ? obx1 : nbx1;
        uy0 = (oy0 < ny0) ? oy0 : ny0;
        uy1 = (oy1 > ny1) ? oy1 : ny1;
    } else {
        ubx0 = nbx0;
        ubx1 = nbx1;
        uy0 = ny0;
        uy1 = ny1;
    }
    ubytes = ubx1 - ubx0 + 1;
    uh = uy1 - uy0 + 1;

    /* Read the current screen for the whole area. */
    video_save_block(ubx0 * 8, uy0, ubytes * 8, uh, ubuf);

    /* Replace the old sprite area with the clean background saved
       when the old sprite was drawn. */
    if (bg_valid) {
        for (plane = 0; plane < 4; ++plane) {
            for (row = 0; row < PLAYER_SIZE; ++row) {
                for (i = 0; i < obytes; ++i) {
                    ubuf[(plane * uh + (oy0 + row - uy0)) * ubytes +
                         (obx0 + i - ubx0)] =
                        player_bg[(plane * PLAYER_SIZE + row) * obytes + i];
                }
            }
        }
    }

    /* Remember the clean background under the new sprite. */
    for (plane = 0; plane < 4; ++plane) {
        for (row = 0; row < PLAYER_SIZE; ++row) {
            for (i = 0; i < nbytes; ++i) {
                player_bg[(plane * PLAYER_SIZE + row) * nbytes + i] =
                    ubuf[(plane * uh + (ny0 + row - uy0)) * ubytes +
                         (nbx0 + i - ubx0)];
            }
        }
    }
    bg_x = px;
    bg_y = py;
    bg_valid = 1;

    /* Put the new sprite on top of the clean background. */
    for (sy = 0; sy < PLAYER_SIZE; ++sy) {
        for (sx = 0; sx < PLAYER_SIZE; ++sx) {
            color = player_sprite24[sy * PLAYER_SIZE + sx];
            if (color == 255)
                continue;
            bx = ((px + sx) >> 3) - ubx0;
            row = (py + sy) - uy0;
            bit = 0x80 >> ((px + sx) & 7);
            for (plane = 0; plane < 4; ++plane) {
                if (color & (1 << plane))
                    ubuf[(plane * uh + row) * ubytes + bx] |=
                        (unsigned char)bit;
                else
                    ubuf[(plane * uh + row) * ubytes + bx] &=
                        (unsigned char)~bit;
            }
        }
    }

    /* Write the whole area in one pass. */
    video_restore_block(ubx0 * 8, uy0, ubytes * 8, uh, ubuf);
}

int player_x(void)
{
    return px;
}

int player_y(void)
{
    return py;
}
