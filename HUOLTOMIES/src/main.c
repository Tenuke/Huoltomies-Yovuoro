#include <stdio.h>
#include <string.h>
#include "video.h"
#include "font.h"
#include "input.h"
#include "map.h"
#include "player.h"
#include "ui.h"
#include "world.h"
#include "heating.h"

#define PLAYER_SPEED 2
#define GAME_VERSION "0.4.2"

static const char *HUD_TEXT = "M=TEHTAVAT I=INVENTAARIO ESC=VALIKKO";
static char hud_shown[64] = "";

/* Object in the tile the player is facing, or -1. */
static int front_object(void)
{
    int col, row, dir;

    col = (player_x() + PLAYER_SIZE / 2) / TILE_SIZE;
    row = (player_y() + PLAYER_SIZE / 2) / TILE_SIZE;
    dir = player_dir();
    if (dir == DIR_UP)
        --row;
    else if (dir == DIR_DOWN)
        ++row;
    else if (dir == DIR_LEFT)
        --col;
    else if (dir == DIR_RIGHT)
        ++col;
    return world_object_at(col, row);
}

/* Redraw the bottom bar only when its text changes, unless forced. */
static void draw_hud(int force)
{
    char buf[64];
    int idx;

    idx = front_object();
    if (idx >= 0)
        sprintf(buf, "ENTER = TUTKI: %s", world_object_name(idx));
    else
        strcpy(buf, HUD_TEXT);
    if (!force && strcmp(buf, hud_shown) == 0)
        return;
    ui_draw_hud(buf);
    strcpy(hud_shown, buf);
}

static void draw_room(void)
{
    map_draw();
    player_draw();
    draw_hud(1);
}

static void draw_tasks_panel(void)
{
    int i, n;
    char buf[64];

    ui_panel(8, 24, 304, 120, "TEHTAVAT");
    n = world_task_count();
    for (i = 0; i < n; ++i)
        ui_text(18, 50 + i * 12, world_task_text(i), UI_TEXT);
    sprintf(buf, "AVOIMIA TYO: %d", n);
    ui_text(18, 50 + n * 12 + 6, buf, UI_TITLE);
    ui_text(18, 132, "ESC = SULJE", UI_HINT);
}

static void draw_inventory_panel(void)
{
    int i, n;

    ui_panel(8, 40, 304, 104, "INVENTAARIO");
    n = world_inventory_count();
    if (n == 0) {
        ui_text(18, 64, "TYHJA. TYOKALUT OVAT AUTOSSA.", UI_TEXT);
    } else {
        for (i = 0; i < n; ++i)
            ui_text(18, 64 + i * 12, world_inventory_item(i), UI_TEXT);
    }
    ui_text(18, 132, "ESC = SULJE", UI_HINT);
}

static void draw_object_panel(int index, int picked, const char *result)
{
    char hint[64];
    const char *label;

    ui_panel(8, 36, 304, 104, world_object_name(index));
    ui_text(18, 62, world_object_line(index, 0), UI_TEXT);
    if (picked) {
        char buf[64];

        sprintf(buf, "SAIT: %s", world_inventory_item(
                    world_inventory_count() - 1));
        ui_text(18, 76, buf, UI_TITLE);
    } else {
        ui_text(18, 76, world_object_line(index, 1), UI_TEXT);
    }
    if (result[0] != 0)
        ui_text(18, 90, result, UI_TITLE);
    label = world_object_action_label(index);
    if (label != 0) {
        sprintf(hint, "ENTER = %s ESC = SULJE", label);
        ui_text(18, 128, hint, UI_HINT);
    } else {
        ui_text(18, 128, "ENTER = SULJE", UI_HINT);
    }
}

static void wait_close_key(void)
{
    int key;

    for (;;) {
        key = ui_wait_key();
        if (key == KEY_ESC || key == KEY_ENTER)
            return;
    }
}

/* Object panel: Enter does the fixing action if there is one, Esc closes. */
static void show_object_panel(int index)
{
    int picked, key;
    const char *result;

    result = "";
    picked = world_use_object(index);
    for (;;) {
        draw_object_panel(index, picked, result);
        key = ui_wait_key();
        if (key == KEY_ESC)
            return;
        if (key != KEY_ENTER)
            continue;
        if (world_object_action_label(index) == 0)
            return;
        result = world_do_action(index);
        picked = 0;
    }
}

static void show_tasks_panel(void)
{
    draw_tasks_panel();
    wait_close_key();
}

static void show_inventory_panel(void)
{
    draw_inventory_panel();
    wait_close_key();
}

/* Returns 1 if the player chose to quit. */
static int run_menu(void)
{
    int key, sel;

    sel = 0;
    for (;;) {
        ui_panel(96, 52, 128, 96, "VALIKKO");
        ui_text(104, 80, ">", sel == 0 ? UI_TITLE : UI_BG);
        ui_text(116, 80, "JATKA", UI_TEXT);
        ui_text(104, 94, ">", sel == 1 ? UI_TITLE : UI_BG);
        ui_text(116, 94, "LOPETA", UI_TEXT);
        ui_text(104, 132, "ENTER = VALITSE", UI_HINT);

        key = ui_wait_key();
        if (key == KEY_UP || key == KEY_DOWN)
            sel = 1 - sel;
        else if (key == KEY_ENTER)
            return sel;
        else if (key == KEY_ESC)
            return 0;
    }
}

static void run_test(void)
{
    int i;
    int x_wall, y_wall, y_block;
    int obj, picked1, picked2, count1, count2, front;
    int heat_before, heat_after;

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

    /* Interaction and inventory checks. */
    player_init(16, 1);
    player_set_dir(DIR_RIGHT);
    front = front_object();
    obj = world_object_at(2, 10);
    picked1 = world_use_object(obj);
    count1 = world_inventory_count();
    picked2 = world_use_object(obj);
    count2 = world_inventory_count();

    /* Heating simulation: radiator fault and fixing action. */
    heating_init();
    heat_before = heating_radiator_heats();
    world_do_action(world_object_at(2, 1));
    heat_after = heating_radiator_heats();

    draw_room();
    video_save_raw("TESTIMG.RAW");

    video_set_mode(0x03);
    printf("TEST right wall x=%d (want 260)\n", x_wall);
    printf("TEST south wall y=%d (want 164)\n", y_wall);
    printf("TEST block y=%d (want 36)\n", y_block);
    printf("TEST front object=%d (want 0)\n", front);
    printf("TEST pickup=%d/%d second=%d/%d (want 1/1 0/1)\n",
           picked1, count1, picked2, count2);
    printf("TEST heating pump=%d supply=%d return=%d pressure=%d\n",
           heating_pump_running(), heating_supply_temp(),
           heating_return_temp(), heating_pressure_dbar());
    printf("TEST radiator before=%d after=%d (want 0 1)\n",
           heat_before, heat_after);
    if (x_wall == 260 && y_wall == 164 && y_block == 36 &&
        front == 0 && picked1 == 1 && count1 == 1 &&
        picked2 == 0 && count2 == 1 &&
        heating_pump_running() == 1 && heating_supply_temp() == 42 &&
        heating_return_temp() == 38 && heating_pressure_dbar() == 14 &&
        heat_before == 0 && heat_after == 1)
        printf("TEST OK\n");
    else
        printf("TEST FAIL\n");
}

static void run_shots(void)
{
    video_set_mode(0x13);
    heating_init();

    player_init(16, 1);
    player_set_dir(DIR_RIGHT);
    draw_room();
    video_save_raw("SHOT1.RAW");

    draw_tasks_panel();
    video_save_raw("SHOT2.RAW");

    world_use_object(world_object_at(2, 10));
    draw_room();
    draw_inventory_panel();
    video_save_raw("SHOT3.RAW");

    draw_room();
    draw_object_panel(0, 0, "");
    video_save_raw("SHOT4.RAW");

    /* Radiator panel before and after the fixing action. */
    draw_room();
    draw_object_panel(world_object_at(2, 1), 0, "");
    video_save_raw("SHOT5.RAW");
    world_do_action(world_object_at(2, 1));
    draw_room();
    draw_object_panel(world_object_at(2, 1), 0,
                      "VENTTIILI AVATTU. PATTERI ALKAA LAMMETA.");
    video_save_raw("SHOT6.RAW");

    video_set_mode(0x03);
    printf("SHOTS OK\n");
}

int main(int argc, char *argv[])
{
    int key, old_x, old_y;
    int running = 1;

    if (argc > 1 && strcmp(argv[1], "test") == 0) {
        video_set_mode(0x13);
        run_test();
        return 0;
    }
    if (argc > 1 && strcmp(argv[1], "shots") == 0) {
        run_shots();
        return 0;
    }

    video_set_mode(0x13);
    heating_init();
    player_init(2, 2);
    draw_room();

    while (running) {
        video_wait_vsync();
        key = input_read_key();
        if (key == 0)
            continue;

        if (key == KEY_ESC) {
            if (run_menu())
                running = 0;
            else
                draw_room();
            continue;
        }
        if ((key & 0xFF) == 'm' || (key & 0xFF) == 'M') {
            show_tasks_panel();
            draw_room();
            continue;
        }
        if ((key & 0xFF) == 'i' || (key & 0xFF) == 'I') {
            show_inventory_panel();
            draw_room();
            continue;
        }
        if (key == KEY_ENTER) {
            if (front_object() >= 0) {
                show_object_panel(front_object());
                draw_room();
            }
            continue;
        }

        old_x = player_x();
        old_y = player_y();
        if (key == KEY_UP)
            player_move(0, -PLAYER_SPEED);
        else if (key == KEY_DOWN)
            player_move(0, PLAYER_SPEED);
        else if (key == KEY_LEFT)
            player_move(-PLAYER_SPEED, 0);
        else if (key == KEY_RIGHT)
            player_move(PLAYER_SPEED, 0);

        if (player_x() != old_x || player_y() != old_y) {
            map_redraw_area(old_x, old_y, PLAYER_SIZE, PLAYER_SIZE);
            player_draw();
            draw_hud(0);
        }
    }

    video_set_mode(0x03);
    printf("HUOLTO.EXE %s - peli paattyi. x=%d y=%d\n",
           GAME_VERSION, player_x(), player_y());
    return 0;
}
