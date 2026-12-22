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

static int px, py;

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
    px = tile_col * TILE_SIZE + (TILE_SIZE - PLAYER_SIZE) / 2;
    py = tile_row * TILE_SIZE + (TILE_SIZE - PLAYER_SIZE) / 2;
}

void player_move(int dx, int dy)
{
    int step;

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
}

void player_draw(void)
{
    video_draw_sprite(px, py, player_sprite, PLAYER_SIZE, PLAYER_SIZE, 255);
}

int player_x(void)
{
    return px;
}

int player_y(void)
{
    return py;
}
