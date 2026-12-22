#include <stdio.h>
#include <string.h>
#include "video.h"
#include "input.h"
#include "map.h"
#include "player.h"

#define PLAYER_SPEED 2
#define GAME_VERSION "0.2.0"

static void run_test(void)
{
    int i;
    int x_wall, y_wall, y_block;

    /* Walk right into the east wall. */
    player_init(2, 2);
    for (i = 0; i < 150; ++i)
        player_move(PLAYER_SPEED, 0);
    x_wall = player_x();

    /* Walk down into the south wall. */
    for (i = 0; i < 100; ++i)
        player_move(0, PLAYER_SPEED);
    y_wall = player_y();

    /* Walk into the inner wall block. */
    player_init(2, 2);
    for (i = 0; i < 40; ++i)
        player_move(PLAYER_SPEED, 0);
    for (i = 0; i < 20; ++i)
        player_move(0, PLAYER_SPEED);
    y_block = player_y();

    map_draw();
    player_draw();
    video_save_raw("TESTIMG.RAW");

    video_set_mode(0x03);
    printf("TEST right wall x=%d (want 260)\n", x_wall);
    printf("TEST south wall y=%d (want 164)\n", y_wall);
    printf("TEST block y=%d (want 36)\n", y_block);
    if (x_wall == 260 && y_wall == 164 && y_block == 36)
        printf("TEST OK\n");
    else
        printf("TEST FAIL\n");
}

int main(int argc, char *argv[])
{
    int key;

    if (argc > 1 && strcmp(argv[1], "test") == 0) {
        video_set_mode(0x13);
        run_test();
        return 0;
    }

    video_set_mode(0x13);
    player_init(2, 2);

    for (;;) {
        key = input_read_key();
        if (key == KEY_ESC)
            break;
        if (key == KEY_UP)
            player_move(0, -PLAYER_SPEED);
        else if (key == KEY_DOWN)
            player_move(0, PLAYER_SPEED);
        else if (key == KEY_LEFT)
            player_move(-PLAYER_SPEED, 0);
        else if (key == KEY_RIGHT)
            player_move(PLAYER_SPEED, 0);

        map_draw();
        player_draw();
        video_wait_vsync();
    }

    video_set_mode(0x03);
    printf("HUOLTO.EXE %s - peli paattyi (Esc).\n", GAME_VERSION);
    return 0;
}
