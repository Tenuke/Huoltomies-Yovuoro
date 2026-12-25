#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "video.h"
#include "font.h"
#include "input.h"
#include "map.h"
#include "floormap.h"
#include "player.h"
#include "ui.h"
#include "world.h"
#include "heating.h"
#include "iv.h"
#include "meter_view.h"
#include "shift.h"
#include "shift_view.h"
#include "audio.h"
#include "save.h"
#include "help.h"
#include "stats.h"
#include "script.h"
#include "test23.h"

#define PLAYER_SPEED 4
#define MOVE_STEP    2   /* pixels drawn per frame while a key repeats */
#define KEY_STEP     5   /* pixels added per arrow key press/repeat */
#define MOVE_PENDING 10  /* max stored distance waiting for the next frame */
#define FAST_FACTOR  4   /* Shift + arrow moves four times faster */
#define FAST_STEP    (MOVE_STEP * FAST_FACTOR)
#define FAST_KEY_STEP (KEY_STEP * FAST_FACTOR)
#define FAST_PENDING (MOVE_PENDING * FAST_FACTOR)
#define GAME_VERSION "0.23.0"

static const char *HUD_TEXT = "M=TEHTAVAT I=INVENTAARIO K=KIRJAUS ESC=VALIKKO";
static char hud_shown[64] = "";
static char hud_clock_shown[8] = "";

/* Tile in front of the player, based on the facing direction. */
static void front_tile(int *col, int *row)
{
    int c, r, dir;

    c = (player_x() + PLAYER_SIZE / 2) / TILE_SIZE;
    r = (player_y() + PLAYER_SIZE / 2) / TILE_SIZE;
    dir = player_dir();
    if (dir == DIR_UP)
        --r;
    else if (dir == DIR_DOWN)
        ++r;
    else if (dir == DIR_LEFT)
        --c;
    else if (dir == DIR_RIGHT)
        ++c;
    *col = c;
    *row = r;
}

/* Object in the tile the player is facing, or -1. */
static int front_object(void)
{
    int col, row;

    front_tile(&col, &row);
    return world_object_at(col, row);
}

/* Door in the tile the player is facing. Returns 1 if there is one and
   fills in the destination room, tile and facing direction. */
static int front_door(int *to_room, int *to_col, int *to_row, int *to_dir)
{
    int col, row;

    front_tile(&col, &row);
    return map_door_target(col, row, to_room, to_col, to_row, to_dir);
}

/* Move the player through the door in front of him. Returns 1 if a
   door was used; the caller must redraw the room. */
static int enter_door(void)
{
    int to_room, to_col, to_row, to_dir;

    if (!front_door(&to_room, &to_col, &to_row, &to_dir))
        return 0;
    map_set_room(to_room);
    map_visit_room(to_room);
    player_init(to_col, to_row);
    player_set_dir(to_dir);
    player_forget();
    return 1;
}

/* Redraw the bottom bar only when its hint text changes, unless forced.
   The clock is updated separately, one changed digit at a time. */
static void draw_hud(int force)
{
    char buf[64];
    char clk[8];
    int idx, to_room, to_col, to_row, to_dir;

    idx = front_object();
    if (front_door(&to_room, &to_col, &to_row, &to_dir))
        sprintf(buf, "ENTER = SIIRRY: %s", map_room_name(to_room));
    else if (idx >= 0)
        sprintf(buf, "ENTER = TUTKI: %s", world_object_name(idx));
    else
        strcpy(buf, HUD_TEXT);
    if (!force && strcmp(buf, hud_shown) == 0)
        return;
    shift_clock_text(clk);
    ui_draw_hud(clk, buf);
    font_draw_text(76, 452, "P = KARTTA", 7, 1);
    font_draw_text(140, 452, "J = PAIVAKIRJA", 7, 1);
    if (shift_time_fast())
        font_draw_text(236, 452, "F = NOPEA AIKA x8", 14, 1);
    strcpy(hud_shown, buf);
    strcpy(hud_clock_shown, clk);
}

/* Update the clock on the bottom bar without clearing the whole bar. */
static void draw_clock(void)
{
    char clk[8];

    shift_clock_text(clk);
    if (strcmp(clk, hud_clock_shown) == 0)
        return;
    ui_draw_hud_clock(hud_clock_shown, clk);
    strcpy(hud_clock_shown, clk);
}

/* Queue one arrow key press or repeat. Shift gives four times faster
   movement: a longer queue, bigger steps and a higher cap. */
static void queue_move(int *pending, int *fast, int shift)
{
    int key_step, limit;

    if (shift) {
        key_step = FAST_KEY_STEP;
        limit = FAST_PENDING;
        *fast = 1;
    } else {
        key_step = KEY_STEP;
        limit = MOVE_PENDING;
        *fast = 0;
    }
    *pending += key_step;
    if (*pending > limit)
        *pending = limit;
}

/* Pixels moved in one frame from the queued distance. */
static int move_frame_step(int pending, int fast)
{
    int step;

    step = fast ? FAST_STEP : MOVE_STEP;
    if (pending < step)
        step = pending;
    return step;
}

/* ---- Visual hints of the living building (0.23.0) ----
   Small marks drawn over the map so the player can see the state of
   the building without opening every panel: puddles under a leaking
   radiator, a dark stairwell bulb, a clogged IV filter, a stopped fan,
   a blinking alarm LED in the automation panel and a red LED on the
   electrical cabinet. Purely visual; the game logic is elsewhere. */
static unsigned long hint_frame;

static void hint_puddle(int col, int row)
{
    int x, y;

    x = col * TILE_SIZE;
    y = row * TILE_SIZE;
    video_fill_rect(x + 5, y + 12, 20, 12, 9);
    video_fill_rect(x + 2, y + 16, 26, 6, 9);
    video_fill_rect(x + 9, y + 14, 8, 2, 11);
    video_fill_rect(x + 19, y + 21, 4, 2, 1);
}

static void hint_dark_lamp(int col, int row)
{
    int x, y;

    x = col * TILE_SIZE;
    y = row * TILE_SIZE;
    video_fill_rect(x + 12, y + 3, 8, 3, 8);
    video_fill_circle(x + 16, y + 14, 6, 8);
    video_fill_circle(x + 16, y + 14, 4, 0);
    video_fill_rect(x + 11, y + 22, 10, 2, 8);
}

static void hint_dark_filter(int col, int row)
{
    int x, y, i;

    x = col * TILE_SIZE;
    y = row * TILE_SIZE;
    video_fill_rect(x + 4, y + 5, 17, 21, 8);
    video_fill_rect(x + 5, y + 6, 15, 19, 0);
    for (i = 0; i < 4; ++i)
        video_fill_rect(x + 6, y + 8 + i * 4, 13, 2, 8);
}

/* alarm = 1: LED on the automation panel (ROOM_HEAT), alarm = 0: LED
   on the electrical cabinet (ROOM_ELECTRIC). */
static void hint_panel_led(int col, int row, int alarm, int on)
{
    int x, y;

    x = col * TILE_SIZE;
    y = row * TILE_SIZE;
    if (alarm) {
        if (on) {
            video_fill_rect(x + 21, y + 4, 7, 7, 12);
            video_fill_rect(x + 23, y + 6, 3, 3, 15);
        } else {
            video_fill_rect(x + 21, y + 4, 7, 7, 8);
            video_fill_rect(x + 23, y + 6, 3, 3, 4);
        }
    } else if (on) {
        video_fill_rect(x + 22, y + 22, 6, 6, 12);
    } else {
        video_fill_rect(x + 22, y + 22, 6, 6, 8);
    }
}

/* Fan of the IV unit: spokes spin while the fan runs, a dark cross
   when it is stopped. */
static void hint_fan(int col, int row)
{
    static const int fx[4][4] = {
        { 5, 0, -5, 0 }, { 4, 4, -4, -4 }, { 0, 5, 0, -5 }, { -4, 4, 4, -4 }
    };
    static const int fy[4][4] = {
        { 0, 5, 0, -5 }, { 4, -4, -4, 4 }, { 5, 0, -5, 0 }, { 4, 4, -4, -4 }
    };
    int x, y, cx, cy, phase, i;

    x = col * TILE_SIZE;
    y = row * TILE_SIZE;
    cx = x + 24;
    cy = y + 13;
    video_fill_circle(cx, cy, 5, 0);
    video_fill_circle(cx, cy, 4, 8);
    if (!iv_fan_running()) {
        video_draw_line(cx - 4, cy - 4, cx + 4, cy + 4, 0);
        video_draw_line(cx - 4, cy + 4, cx + 4, cy - 4, 0);
        return;
    }
    phase = (int)((hint_frame / 2) & 3);
    for (i = 0; i < 4; ++i)
        video_draw_line(cx, cy, cx + fx[phase][i], cy + fy[phase][i], 15);
    video_fill_rect(cx - 1, cy - 1, 3, 3, 14);
}

static void draw_hints(void)
{
    int room, on;

    room = map_room();
    if (room == ROOM_APT12 && heating_radiator_leak())
        hint_puddle(2, 2);
    if (room == ROOM_APT4 && heating_apartment_leak())
        hint_puddle(18, 2);
    if (room == ROOM_STAIR_B1 && world_stair_lamp_burnt())
        hint_dark_lamp(16, 1);
    if (room == ROOM_VENT && iv_filter_clogged())
        hint_dark_filter(7, 2);
    on = ((hint_frame / 20) & 1) == 0;
    if (room == ROOM_HEAT && heating_has_alarm())
        hint_panel_led(17, 2, 1, on);
    if (room == ROOM_ELECTRIC &&
        (heating_motor_tripped() || world_apt_fuse_blown()))
        hint_panel_led(12, 2, 0, on);
    if (room == ROOM_VENT)
        hint_fan(8, 3);
}

/* Animate the spinning fan and the blinking LED. Only solid machine
   tiles are repainted, so the player sprite is never covered. */
static void animate_hints(void)
{
    int room, on;

    room = map_room();
    if (room == ROOM_VENT && (hint_frame & 1) == 0) {
        map_redraw_area(8 * TILE_SIZE, 3 * TILE_SIZE, TILE_SIZE, TILE_SIZE);
        hint_fan(8, 3);
    }
    if ((hint_frame & 3) == 0) {
        on = ((hint_frame / 20) & 1) == 0;
        if (room == ROOM_HEAT && heating_has_alarm()) {
            map_redraw_area(17 * TILE_SIZE, 2 * TILE_SIZE, TILE_SIZE,
                            TILE_SIZE);
            hint_panel_led(17, 2, 1, on);
        } else if (room == ROOM_ELECTRIC &&
                   (heating_motor_tripped() || world_apt_fuse_blown())) {
            map_redraw_area(12 * TILE_SIZE, 2 * TILE_SIZE, TILE_SIZE,
                            TILE_SIZE);
            hint_panel_led(12, 2, 0, on);
        }
    }
}

static void draw_room(void)
{
    map_draw();
    draw_hints();
    player_forget();
    player_draw();
    draw_hud(1);
}

static void draw_tasks_panel(void)
{
    int i, n, open, st, task, urg, y;
    char buf[96];
    char clk[8];
    char nightbuf[12];
    unsigned char color;

    ui_panel(16, 12, 608, 400, "TEHTAVAT");
    shift_night_text(nightbuf);
    font_draw_text(604 - font_text_width(nightbuf, 2), 20, nightbuf,
                   UI_TITLE, 2);
    n = shift_active_count();
    open = 0;
    for (i = 0; i < n; ++i) {
        task = shift_active_task(i);
        st = shift_task_status(task);
        color = UI_TEXT;
        if (st == SHIFT_TASK_DONE || st == SHIFT_TASK_HANDED ||
            st == SHIFT_TASK_PRO)
            color = 10;
        else if (st == SHIFT_TASK_ORDERED)
            color = 11;
        else if (st == SHIFT_TASK_LOGGED)
            color = UI_TITLE;
        else
            ++open;
        y = 48 + i * 44;
        ui_text(36, y, shift_task_title(task), color);
        urg = shift_task_urgency(task);
        font_draw_text(604 - font_text_width(shift_urgency_text(urg), 1),
                       y + 4, shift_urgency_text(urg),
                       (unsigned char)shift_urgency_color(urg), 1);
        shift_report_time_text(task, clk);
        if (shift_task_carried(task) && shift_task_worsened(task))
            sprintf(buf, "TILA: %s   ILMOITUS KLO %s   JATKUU, PAHENTUNUT",
                    shift_task_status_text(task), clk);
        else
            sprintf(buf, "TILA: %s   ILMOITUS KLO %s%s",
                    shift_task_status_text(task), clk,
                    shift_task_carried(task) ?
                        "   JATKUU EDELTA YOLTA" : "");
        font_draw_text(48, y + 16, buf, UI_HINT, 1);
        sprintf(buf, "%s (%s): %s", shift_report_place(task),
                shift_report_location(task), shift_report_line(task, 0));
        font_draw_text(48, y + 26, buf, UI_TEXT, 1);
    }
    sprintf(buf, "AVOIMIA TYO: %d", open);
    ui_text(36, 362, buf, UI_TITLE);
    font_draw_text(36, 390, "ESC = SULJE  K = KIRJAUS", UI_HINT, 1);
}

static void draw_inventory_panel(void)
{
    int i, n, y;

    ui_panel(16, 56, 608, 220, "INVENTAARIO");
    n = world_inventory_count();
    if (n == 0) {
        ui_text(36, 104, "TYHJA. TYOKALUT OVAT AUTOSSA.", UI_TEXT);
    } else {
        for (i = 0; i < n; ++i)
            ui_text(36, 100 + i * 22, world_inventory_item(i), UI_TEXT);
    }
    y = 180;
    if (world_has_thermometer()) {
        font_draw_text(36, y, "L = MITTAA LAMPOTILA PANEELISSA JA MITTARINAKYMASSA.",
                       UI_HINT, 1);
        y += 12;
    }
    if (world_has_camera()) {
        font_draw_text(36, y, "LAMPOKAMERA NAYTTAA TODELLISET LAMPOTILAT.",
                       UI_HINT, 1);
        y += 12;
    }
    if (world_has_multimeter()) {
        font_draw_text(36, y, "M = YLEISMITTARI MITTARINAKYMASSA.",
                       UI_HINT, 1);
        y += 12;
    }
    font_draw_text(36, 240, "ESC = SULJE", UI_HINT, 1);
}

static const char *measure_hint(int index)
{
    if (!world_object_can_measure(index))
        return "";
    if (world_has_thermometer())
        return "L = MITTAA LAMPOTILA";
    if (world_has_camera())
        return "L = MITTAA LAMPOKAMERALLA";
    return "";
}

static void draw_object_panel(int index, int picked, const char *result)
{
    char hint[64];
    const char *label;
    const char *mhint;

    ui_panel(16, 56, 608, 240, world_object_name(index));
    ui_text(36, 108, world_object_line(index, 0), UI_TEXT);
    if (picked) {
        char buf[64];

        sprintf(buf, "SAIT: %s", world_inventory_item(
                    world_inventory_count() - 1));
        ui_text(36, 144, buf, UI_TITLE);
    } else {
        ui_text(36, 144, world_object_line(index, 1), UI_TEXT);
    }
    if (result[0] != 0)
        ui_text(36, 176, result, UI_TITLE);
    if (world_object_tool_shop(index)) {
        font_draw_text(36, 204,
                       "1 = LAMPOKAMERA 300 EUR   2 = YLEISMITTARI 200 EUR",
                       UI_TITLE, 1);
        if (world_has_camera() || world_has_multimeter()) {
            sprintf(hint, "OMISTAT:%s%s",
                    world_has_camera() ? " LAMPOKAMERA" : "",
                    world_has_multimeter() ? " YLEISMITTARI" : "");
            font_draw_text(36, 216, hint, UI_TEXT, 1);
        } else {
            font_draw_text(36, 216, "EI OSTETTUJA ERIKOISTYOKALUJA.",
                           UI_HINT, 1);
        }
        sprintf(hint, "BUDJETTIA JALJELLA %ld EUR. OSTOKSET VASTAAVAT.",
                shift_budget_left());
        font_draw_text(36, 228, hint, UI_HINT, 1);
        ui_text(36, 264, "ESC = SULJE", UI_HINT);
        return;
    }
    mhint = measure_hint(index);
    if (mhint[0] == 0 && world_has_multimeter())
        mhint = "M = YLEISMITTARI";
    if (mhint[0] != 0)
        ui_text(36, 236, mhint, UI_HINT);
    label = world_object_action_label(index);
    if (label != 0) {
        sprintf(hint, "ENTER = %s ESC = SULJE", label);
        ui_text(36, 264, hint, UI_HINT);
    } else {
        ui_text(36, 264, "ENTER = SULJE", UI_HINT);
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

/* Object panel: Enter does the fixing action if there is one, L
   measures the surface temperature with the thermometer, Esc closes. */
static void show_object_panel(int index)
{
    int picked, key;
    const char *result;
    const char *measured;

    result = "";
    picked = world_use_object(index);
    for (;;) {
        draw_object_panel(index, picked, result);
        key = ui_wait_key();
        if (key == KEY_ESC)
            return;
        if ((key & 0xFF) == 'l' || (key & 0xFF) == 'L') {
            measured = world_measure_object(index);
            if (measured[0] != 0) {
                result = measured;
                picked = 0;
            }
            continue;
        }
        if (world_object_tool_shop(index) &&
            ((key & 0xFF) == '1' || (key & 0xFF) == '2')) {
            result = world_buy_tool((key & 0xFF) == '1' ?
                                    WORLD_TOOL_CAMERA :
                                    WORLD_TOOL_MULTIMETER);
            picked = 0;
            if (strstr(result, "OSTIT") != 0)
                audio_order();
            continue;
        }
        if ((key & 0xFF) == 'm' || (key & 0xFF) == 'M') {
            measured = world_multimeter_test();
            if (measured[0] != 0) {
                result = measured;
                picked = 0;
            }
            continue;
        }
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
    int key;

    for (;;) {
        draw_tasks_panel();
        key = ui_wait_key();
        if (key == KEY_ESC || key == KEY_ENTER)
            return;
        if ((key & 0xFF) == 'k' || (key & 0xFF) == 'K') {
            log_view_show();
            if (shift_is_over())
                return;
        }
    }
}

static void show_log_view(void)
{
    log_view_show();
}

static void show_inventory_panel(void)
{
    draw_inventory_panel();
    wait_close_key();
}

/* Show a phone report popup for each new report. Returns 1 if any
   popup was shown. */
static int check_reports(void)
{
    int task, shown;

    shown = 0;
    while ((task = shift_pending_report()) >= 0) {
        shift_ack_report(task);
        audio_alarm();
        report_view_show(task);
        shown = 1;
    }
    return shown;
}

/* Show a popup for each finished professional job. Returns 1 if any
   popup was shown. */
static int check_pro_events(void)
{
    int task, shown;

    shown = 0;
    while ((task = shift_pending_pro_event()) >= 0) {
        shift_ack_pro_event(task);
        audio_chime();
        pro_event_view_show(task);
        shown = 1;
    }
    return shown;
}

/* Show a popup for each finished colleague job. Returns 1 if any
   popup was shown. */
static int check_col_events(void)
{
    int task, shown;

    shown = 0;
    while ((task = shift_pending_col_event()) >= 0) {
        shift_ack_col_event(task);
        audio_chime();
        col_event_view_show(task);
        shown = 1;
    }
    return shown;
}

static void center_text(int y, const char *text, unsigned char color,
                        int scale)
{
    font_draw_text((VGA_WIDTH - font_text_width(text, scale)) / 2, y, text,
                   color, scale);
}

/* Save slot selection: 3 slots, each shows TYHJA or the saved night.
   mode = 0 saves, 1 loads (only valid saves are listed) and 2 starts
   a new game. Returns the slot number (1..SAVE_SLOTS) or 0 when
   cancelled. */
static void draw_slot_menu(int mode, int selected, const char *message)
{
    int i, y, total, hours, mins;
    char buf[64];
    char buf2[64];
    SaveSlotInfo info;

    video_clear(0);
    if (mode == 2)
        center_text(12, "UUSI PELI", UI_TITLE, 2);
    else if (mode == 1)
        center_text(12, "JATKA PELIA", UI_TITLE, 2);
    else
        center_text(12, "TALLENNA PELI", UI_TITLE, 2);
    ui_panel(80, 48, 480, 348, "VALITSE TALLENNUSPAIKKA");
    for (i = 0; i < SAVE_SLOTS; ++i) {
        save_slot_info(i + 1, &info);
        y = 104 + i * 58;
        if (info.valid) {
            if (info.challenge != SHIFT_CH_NONE)
                sprintf(buf, "PAIKKA %d   YO %d/%d   %s", i + 1, info.night,
                        SHIFT_NIGHTS, shift_challenge_name(info.challenge));
            else
                sprintf(buf, "PAIKKA %d   YO %d/%d   %s", i + 1, info.night,
                        SHIFT_NIGHTS, shift_difficulty_text(info.difficulty));
            total = 22 * 60 + info.elapsed_min;
            if (total >= 24 * 60)
                total -= 24 * 60;
            hours = total / 60;
            mins = total % 60;
            if (info.challenge != SHIFT_CH_NONE)
                sprintf(buf2, "KLO %02d:%02d   BUDJETTI %ld EUR   HAASTE",
                        hours, mins, info.budget_left);
            else if (info.start_night > 1)
                sprintf(buf2, "KLO %02d:%02d   BUDJETTI %ld EUR   HARJOITTELU",
                        hours, mins, info.budget_left);
            else
                sprintf(buf2, "KLO %02d:%02d   BUDJETTI %ld EUR",
                        hours, mins, info.budget_left);
        } else {
            sprintf(buf, "PAIKKA %d   TYHJA", i + 1);
            buf2[0] = 0;
        }
        ui_text(112, y, ">", selected == i ? UI_TITLE : UI_BG);
        ui_text(134, y, buf, UI_TEXT);
        if (buf2[0] != 0)
            font_draw_text(146, y + 22, buf2, UI_HINT, 1);
    }
    if (message != 0 && message[0] != 0)
        center_text(266, message, UI_TITLE, 2);
    center_text(308, "TALLENNUS VARMUUSKOPIOIDAAN (BAK).", UI_HINT, 1);
    center_text(330, "YLOS/ALAS = VALITSE  ENTER = VAHVISTA", UI_HINT, 1);
    center_text(348, "ESC = TAKAISIN", UI_HINT, 1);
}

static int run_slot_menu(int mode)
{
    int key, sel, count, i, valid;
    int slots[SAVE_SLOTS];

    count = 0;
    for (i = 0; i < SAVE_SLOTS; ++i) {
        valid = save_slot_valid(i + 1);
        if (mode == 1 && !valid)
            continue;
        slots[count++] = i;
    }
    if (count == 0)
        return 0;
    sel = 0;
    for (;;) {
        draw_slot_menu(mode, slots[sel], "");
        key = ui_wait_key();
        if (key == KEY_ESC)
            return 0;
        if (key == KEY_UP)
            sel = (sel + count - 1) % count;
        else if (key == KEY_DOWN)
            sel = (sel + 1) % count;
        else if (key == KEY_ENTER)
            return slots[sel] + 1;
    }
}

/* Difficulty selection for a new game. TAVALLINEN is first and the
   default choice. Returns the difficulty constant or -1 on Esc. */
static const int difficulty_order[3] = {
    SHIFT_DIFF_NORMAL, SHIFT_DIFF_CALM, SHIFT_DIFF_BUSY
};

static void draw_difficulty_menu(int sel, const char *title)
{
    int i, y, d;

    video_clear(0);
    center_text(12, title, UI_TITLE, 2);
    ui_panel(64, 48, 512, 376, "VALITSE VAIKEUSTASO");
    for (i = 0; i < 3; ++i) {
        d = difficulty_order[i];
        y = 112 + i * 60;
        ui_text(96, y, ">", i == sel ? UI_TITLE : UI_BG);
        ui_text(124, y, shift_difficulty_text(d), UI_TEXT);
        font_draw_text(124, y + 22, shift_difficulty_line(d), UI_HINT, 1);
    }
    center_text(320, "TAVALLINEN ON SUOSITELTU.", UI_HINT, 1);
    center_text(356, "YLOS/ALAS = VALITSE  ENTER = JATKA", UI_HINT, 1);
    center_text(374, "ESC = TAKAISIN", UI_HINT, 1);
}

static int run_difficulty_menu(const char *title)
{
    int key, sel;

    sel = 0;
    for (;;) {
        draw_difficulty_menu(sel, title);
        key = ui_wait_key();
        if (key == KEY_ESC)
            return -1;
        if (key == KEY_UP)
            sel = (sel + 2) % 3;
        else if (key == KEY_DOWN)
            sel = (sel + 1) % 3;
        else if (key == KEY_ENTER)
            return difficulty_order[sel];
    }
}

/* Practice mode (0.21.0): choose the starting night. Night 1 is the
   full campaign. Returns the night (1..SHIFT_NIGHTS) or 0 on Esc. */
static void draw_night_menu(int sel)
{
    int i, n, y;
    char buf[64];

    video_clear(0);
    center_text(12, "HARJOITTELU", UI_TITLE, 2);
    ui_panel(64, 48, 512, 376, "VALITSE ALOITUSYO");
    for (i = 0; i < SHIFT_NIGHTS; ++i) {
        n = i + 1;
        y = 108 + i * 46;
        ui_text(96, y, ">", i == sel ? UI_TITLE : UI_BG);
        sprintf(buf, "YO %d", n);
        ui_text(124, y, buf, UI_TEXT);
        if (n == 1)
            strcpy(buf, "KOKO KAMPANJA: 7 YOTA, TILASTOIHIN");
        else
            sprintf(buf, "HARJOITTELU: %d YOTA JALJELLA", SHIFT_NIGHTS - n + 1);
        font_draw_text(190, y + 8, buf, UI_HINT, 1);
    }
    center_text(360, "HARJOITTELUPELEJA EI LISATA TILASTOIHIN.", UI_HINT, 1);
    center_text(380, "YLOS/ALAS = VALITSE  ENTER = JATKA", UI_HINT, 1);
    center_text(398, "ESC = TAKAISIN", UI_HINT, 1);
}

static int run_night_menu(void)
{
    int key, sel;

    sel = SHIFT_NIGHTS - 1;
    for (;;) {
        draw_night_menu(sel);
        key = ui_wait_key();
        if (key == KEY_ESC)
            return 0;
        if (key == KEY_UP)
            sel = (sel + SHIFT_NIGHTS - 1) % SHIFT_NIGHTS;
        else if (key == KEY_DOWN)
            sel = (sel + 1) % SHIFT_NIGHTS;
        else if (key == KEY_ENTER)
            return sel + 1;
    }
}

/* Esc menu: JATKA / TALLENNA PELI / PAIVAKIRJA / AANET / VOIMAKKUUS /
   OHJEET / LOPETA. A message line shows the result of the last action. */
#define MENU_ITEMS 7
static void draw_menu(int sel, const char *message)
{
    char item[40];
    int i, y;
    const char *labels[MENU_ITEMS];

    labels[0] = "JATKA";
    labels[1] = "TALLENNA PELI";
    labels[2] = "PAIVAKIRJA";
    labels[3] = item;
    labels[4] = item;
    labels[5] = "OHJEET";
    labels[6] = "LOPETA";
    ui_panel(160, 16, 320, 420, "VALIKKO");
    for (i = 0; i < MENU_ITEMS; ++i) {
        y = 60 + i * 28;
        ui_text(188, y, ">", sel == i ? UI_TITLE : UI_BG);
        if (i == 3)
            sprintf(item, "AANET: %s",
                    audio_is_muted() ? "POIS" : "PAALLA");
        else if (i == 4)
            sprintf(item, "VOIMAKKUUS: %s",
                    audio_volume_text(audio_volume()));
        ui_text(212, y, labels[i], UI_TEXT);
    }
    if (message != 0 && message[0] != 0)
        center_text(262, message, UI_TITLE, 2);
    center_text(298, "SHIFT + NUOLI = NOPEA LIIKE", UI_HINT, 1);
    center_text(312, "F = NOPEA AIKA x8   J = PAIVAKIRJA", UI_HINT, 1);
    center_text(326, "P = KARTTA   H = OHJEET PELIN AIKANA", UI_HINT, 1);
    center_text(344, "MUISTA TALLENTAA ENNEN LOPETUSTA.", UI_HINT, 1);
    center_text(386, "ENTER = VALITSE", UI_HINT, 1);
}

/* Returns 1 if the player chose to quit. */
static int run_menu(void)
{
    int key, sel, slot, redraw;
    char msg[40];

    sel = 0;
    msg[0] = 0;
    redraw = 0;
    for (;;) {
        if (redraw) {
            /* The slot menu, the diary and the help screen cover the
               whole screen; paint the room again before the menu. */
            draw_room();
            redraw = 0;
        }
        draw_menu(sel, msg);
        key = ui_wait_key();
        if (key == KEY_UP)
            sel = (sel == 0) ? MENU_ITEMS - 1 : sel - 1;
        else if (key == KEY_DOWN)
            sel = (sel == MENU_ITEMS - 1) ? 0 : sel + 1;
        else if (key == KEY_ESC)
            return 0;
        else if (key == KEY_ENTER) {
            if (sel == 0)
                return 0;
            if (sel == 1) {
                slot = run_slot_menu(0);
                redraw = 1;
                if (slot == 0)
                    continue;
                save_select_slot(slot);
                if (save_game())
                    strcpy(msg, "PELI TALLENNETTU.");
                else
                    sprintf(msg, "%s", save_error_text());
            } else if (sel == 2) {
                diary_view_show();
                redraw = 1;
                msg[0] = 0;
            } else if (sel == 3) {
                audio_set_muted(audio_is_muted() ? 0 : 1);
                if (audio_is_muted())
                    strcpy(msg, "AANET POIS.");
                else
                    strcpy(msg, "AANET PAALLA.");
            } else if (sel == 4) {
                audio_set_volume((audio_volume() + 1) % AUDIO_VOL_COUNT);
                sprintf(msg, "VOIMAKKUUS: %s.",
                        audio_volume_text(audio_volume()));
            } else if (sel == 5) {
                help_view_show();
                redraw = 1;
                msg[0] = 0;
            } else {
                return 1;
            }
        }
    }
}

/* Duty challenge menu (0.23.0): KOYHA YO, PUHDAS POYTA, KOKO KAMPANJA.
   Returns the challenge id or 0 on Esc. */
static void draw_challenge_menu(int sel)
{
    int i, y, id;

    video_clear(0);
    center_text(12, "HAASTEET", UI_TITLE, 2);
    ui_panel(40, 48, 560, 376, "VALITSE HAASTE");
    for (i = 0; i < SHIFT_CH_COUNT; ++i) {
        id = i + 1;
        y = 100 + i * 84;
        ui_text(72, y, ">", i == sel ? UI_TITLE : UI_BG);
        ui_text(100, y, shift_challenge_name(id), UI_TEXT);
        font_draw_text(100, y + 24, shift_challenge_line(id), UI_HINT, 1);
    }
    center_text(358, "HAASTEESSA ON KIINTEAT ILMOITUSAJAT (SIEMEN 0).",
                UI_HINT, 1);
    center_text(374, "TULOS KIRJATAAN AINA TILASTOIHIN.", UI_HINT, 1);
    center_text(394, "YLOS/ALAS = VALITSE  ENTER = JATKA  ESC = TAKAISIN",
                UI_HINT, 1);
}

static int run_challenge_menu(void)
{
    int key, sel;

    sel = 0;
    for (;;) {
        draw_challenge_menu(sel);
        key = ui_wait_key();
        if (key == KEY_ESC)
            return 0;
        if (key == KEY_UP)
            sel = (sel + SHIFT_CH_COUNT - 1) % SHIFT_CH_COUNT;
        else if (key == KEY_DOWN)
            sel = (sel + 1) % SHIFT_CH_COUNT;
        else if (key == KEY_ENTER)
            return sel + 1;
    }
}

/* Start menu shown before the first night: UUSI PELI, JATKA PELIA
   (only when a valid save exists), HARJOITTELU, HAASTEET, TILASTOT,
   OHJEET and LOPETA. A statistics line is shown when campaigns have
   been completed. */
static const char *start_label(int code)
{
    if (code == 0)
        return "UUSI PELI";
    if (code == 1)
        return "JATKA PELIA";
    if (code == 2)
        return "HARJOITTELU";
    if (code == 3)
        return "HAASTEET";
    if (code == 4)
        return "TILASTOT";
    if (code == 5)
        return "OHJEET";
    return "LOPETA";
}

static int start_menu_code(int index, int can_continue)
{
    if (can_continue)
        return index;
    if (index == 0) return 0;
    return index + 1;
}

static void draw_start_menu(int sel, int can_continue)
{
    int i, count, y, code;
    char line[96];
    Stats st;

    video_clear(0);
    center_text(40, "HUOLTOMIES - YOVUORO", UI_TITLE, 2);
    center_text(70, "KERROSTALON YOVUORO", UI_HINT, 1);
    ui_panel(150, 104, 340, 252, "PAAVALIKKO");
    count = can_continue ? 7 : 6;
    for (i = 0; i < count; ++i) {
        code = start_menu_code(i, can_continue);
        y = 140 + i * 29;
        ui_text(184, y, ">", i == sel ? UI_TITLE : UI_BG);
        ui_text(208, y, start_label(code), UI_TEXT);
    }
    center_text(370, "YLOS/ALAS = VALITSE   ENTER = VAHVISTA", UI_HINT, 1);
    center_text(386, "H = OHJEET PELIN AIKANA", UI_HINT, 1);
    center_text(402, "ESC = LOPETA", UI_HINT, 1);
    if (stats_load(&st) && st.campaigns > 0) {
        sprintf(line,
                "TILASTOT: KAMPPANJOITA %d  PARAS %d/%d  PARAS YO %d  HALVIN %ld EUR",
                st.campaigns, st.best_handled, SHIFT_CAMPAIGN_TASKS,
                st.best_night, st.lowest_spent);
        center_text(430, line, UI_TITLE, 1);
    }
}

/* Returns 0 = new game, 1 = continue, 2 = practice, 3 = challenges,
   4 = stats, 5 = help, 6 = quit. */
static int run_start_menu(void)
{
    int key, sel, can, count, i;

    can = 0;
    for (i = 1; i <= SAVE_SLOTS; ++i)
        if (save_slot_valid(i))
            can = 1;
    count = can ? 7 : 6;
    sel = can ? 1 : 0;
    for (;;) {
        draw_start_menu(sel, can);
        key = ui_wait_key();
        if (key == KEY_UP)
            sel = (sel + count - 1) % count;
        else if (key == KEY_DOWN)
            sel = (sel + 1) % count;
        else if (key == KEY_ESC)
            return 6;
        else if (key == KEY_ENTER)
            return start_menu_code(sel, can);
    }
}

static void notice_show(const char *title, const char *line1,
                        const char *line2)
{
    int key;

    video_clear(0);
    ui_panel(40, 150, 560, 170, title);
    center_text(200, line1, UI_TEXT, 2);
    if (line2 != 0 && line2[0] != 0)
        center_text(230, line2, UI_HINT, 2);
    center_text(292, "ENTER = JATKA", UI_TITLE, 1);
    for (;;) {
        key = ui_wait_key();
        if (key == KEY_ENTER || key == KEY_ESC)
            return;
    }
}

/* End of a night: summary, next night or final campaign summary.
   Returns 1 if the next night started, 0 if the game ends. */
static int night_end_flow(void)
{
    char buf[64];

    shift_finish_night();
    audio_shutdown();
    if (!summary_view_show())
        return 0;
    if (shift_is_last_night()) {
        final_view_show();
        if (shift_counts_in_stats())
            stats_record(shift_handled_total(), shift_best_night_handled(),
                         shift_spent_total(), shift_difficulty(),
                         shift_nights_played(),
                         shift_challenge_code(shift_challenge()));
        save_clear();
        return 0;
    }
    if (!shift_next_night())
        return 0;
    map_set_room(ROOM_HEAT);
    map_visit_room(ROOM_HEAT);
    player_init(2, 2);
    player_set_dir(DIR_DOWN);
    player_forget();
    audio_init();
    if (!save_game())
        notice_show("TALLENNUS", "TALLENNUS EPAONNISTUI.",
                    "TARKISTA LEVY JA KANSIO.");
    sprintf(buf, "YO %d/%d ALKAA.", shift_night(), SHIFT_NIGHTS);
    notice_show("SEURAAVA YO", buf, "AVOIMET TEHTAVAT JATKUVAT.");
    return 1;
}

static int confirm_new_game(void)
{
    int key;

    video_clear(0);
    ui_panel(40, 140, 560, 200, "UUSI PELI");
    center_text(194, "ALOITA UUSI PELI?", UI_TEXT, 2);
    center_text(228, "VANHA TALLENNUS POISTETAAN.", UI_HINT, 2);
    center_text(290, "ENTER = KYLLA   ESC = EI", UI_TITLE, 1);
    for (;;) {
        key = ui_wait_key();
        if (key == KEY_ENTER)
            return 1;
        if (key == KEY_ESC)
            return 0;
    }
}

/* Seed for varied report times: a fixed seed in scripted runs, the
   clock otherwise. Seeds 1..65000; 0 means the old fixed timetable. */
#define SCRIPT_SEED 4242UL
static unsigned long new_game_seed(void)
{
    unsigned long s;

    if (script_active()) {
        s = shift_seed();
        if (s == 0)
            s = SCRIPT_SEED;
        return s;
    }
    s = ((unsigned long)time(0) % 65000UL) + 1UL;
    return s;
}

/* Choose and start a new game or load a saved game. Returns 0 if the
   player chose LOPETA. */
static int start_session(void)
{
    int choice, slot, d, night, practice, challenge;

    for (;;) {
        choice = run_start_menu();
        if (choice == 6)
            return 0;
        if (choice == 5) {
            help_view_show();
            continue;
        }
        if (choice == 4) {
            stats_view_show();
            continue;
        }
        if (choice == 1) {
            slot = run_slot_menu(1);
            if (slot == 0)
                continue;
            save_select_slot(slot);
            if (save_load())
                return 1;
            notice_show("TALLENNUS", "TALLENNUS EI KELPAA.", "");
            continue;
        }
        /* New game, practice or challenge: difficulty and starting
           night (not for a challenge, which fixes both), then the
           save slot. */
        practice = (choice == 2);
        challenge = SHIFT_CH_NONE;
        d = SHIFT_DIFF_NORMAL;
        night = 1;
        if (choice == 3) {
            challenge = run_challenge_menu();
            if (challenge == 0)
                continue;
        } else {
            d = run_difficulty_menu(practice ? "HARJOITTELU" : "UUSI PELI");
            if (d < 0)
                continue;
            if (practice) {
                night = run_night_menu();
                if (night == 0)
                    continue;
            }
        }
        slot = run_slot_menu(2);
        if (slot == 0)
            continue;
        save_select_slot(slot);
        if (save_slot_valid(slot)) {
            if (!confirm_new_game())
                continue;
            save_clear();
        }
        shift_set_challenge(challenge);
        shift_set_difficulty(d);
        shift_set_start_night(night);
        shift_set_seed(new_game_seed());
        shift_init();
        world_reset();
        map_reset_visited();
        map_set_room(ROOM_HEAT);
        map_visit_room(ROOM_HEAT);
        player_init(2, 2);
        player_set_dir(DIR_DOWN);
        player_forget();
        if (!save_game())
            notice_show("TALLENNUS", "TALLENNUS EPAONNISTUI.",
                        "TARKISTA LEVY JA KANSIO.");
        return 1;
    }
}

static int shift_states_equal(const ShiftState *a, const ShiftState *b)
{
    int i;

    if (a->night != b->night || a->elapsed_min != b->elapsed_min ||
        a->next_pump_stop != b->next_pump_stop ||
        a->budget_left != b->budget_left ||
        a->budget_spent != b->budget_spent ||
        a->spent_total != b->spent_total ||
        a->handled_total != b->handled_total ||
        a->difficulty != b->difficulty ||
        a->start_night != b->start_night ||
        a->seed != b->seed ||
        a->best_night_handled != b->best_night_handled ||
        a->challenge != b->challenge ||
        a->night_report_count != b->night_report_count ||
        a->colleague_used != b->colleague_used)
        return 0;
    for (i = 0; i < SHIFT_NIGHTS; ++i) {
        if (a->reports[i].night != b->reports[i].night ||
            a->reports[i].handled != b->reports[i].handled ||
            a->reports[i].tasks != b->reports[i].tasks ||
            a->reports[i].spent != b->reports[i].spent ||
            a->reports[i].consequence_count !=
                b->reports[i].consequence_count ||
            a->reports[i].consequence_fee != b->reports[i].consequence_fee)
            return 0;
    }
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        if (a->defs[i] != b->defs[i] ||
            a->log_opt[i] != b->log_opt[i] ||
            a->report_acked[i] != b->report_acked[i] ||
            a->report_min[i] != b->report_min[i] ||
            a->order_state[i] != b->order_state[i] ||
            a->order_arrive[i] != b->order_arrive[i] ||
            a->order_finish[i] != b->order_finish[i] ||
            a->order_price[i] != b->order_price[i] ||
            a->pro_event_pending[i] != b->pro_event_pending[i] ||
            a->carried[i] != b->carried[i] ||
            a->worsened[i] != b->worsened[i] ||
            a->consequence[i] != b->consequence[i] ||
            a->col_state[i] != b->col_state[i] ||
            a->col_finish[i] != b->col_finish[i] ||
            a->col_fee[i] != b->col_fee[i] ||
            a->col_event[i] != b->col_event[i])
            return 0;
    }
    return 1;
}

static int heating_states_equal(const HeatingState *a, const HeatingState *b)
{
    return a->pump_stopped == b->pump_stopped &&
           a->pump_noise_fault == b->pump_noise_fault &&
           a->pressure_fault == b->pressure_fault &&
           a->valve_stuck == b->valve_stuck &&
           a->supply_sensor_fault == b->supply_sensor_fault &&
           a->return_sensor_fault == b->return_sensor_fault &&
           a->outdoor_sensor_mode == b->outdoor_sensor_mode &&
           a->dhw_sensor_mode == b->dhw_sensor_mode &&
           a->radiator_valve_open == b->radiator_valve_open &&
           a->radiator_leak == b->radiator_leak &&
           a->pressure_sensor_fault == b->pressure_sensor_fault &&
           a->flow_switch_fault == b->flow_switch_fault &&
           a->supply_wire_fault == b->supply_wire_fault &&
           a->motor_tripped == b->motor_tripped &&
           a->strainer_clogged == b->strainer_clogged &&
           a->apt_valve_closed == b->apt_valve_closed &&
           a->apartment_leak == b->apartment_leak &&
           a->apt_radiator_air == b->apt_radiator_air &&
           a->dhw_pump_stopped == b->dhw_pump_stopped;
}

static int world_states_equal(const WorldState *a, const WorldState *b)
{
    return a->cart_used == b->cart_used &&
           a->has_thermometer == b->has_thermometer &&
           a->has_camera == b->has_camera &&
           a->has_multimeter == b->has_multimeter &&
           a->stair_lamp_burnt == b->stair_lamp_burnt &&
           a->apt_fuse_blown == b->apt_fuse_blown;
}

/* Test buffers are allocated from the heap so the static data of the
   16-bit DOS build stays small. */
#define TEST_BUF_SIZE 1024

static int test_file_has(const char *needle)
{
    FILE *f;
    char *buf;
    int n, ok;

    f = fopen("HUOLTO.TST", "rb");
    if (f == 0)
        return 0;
    buf = (char *)malloc(TEST_BUF_SIZE);
    if (buf == 0) {
        fclose(f);
        return 0;
    }
    n = (int)fread(buf, 1, TEST_BUF_SIZE - 1, f);
    fclose(f);
    buf[n] = 0;
    ok = strstr(buf, needle) != 0;
    free(buf);
    return ok;
}

static int test_file_replace(const char *from, const char *to)
{
    FILE *f;
    char *buf, *out;
    int n, i, j, k, flen, tlen, ok;
    char *pos;

    f = fopen("HUOLTO.TST", "rb");
    if (f == 0)
        return 0;
    buf = (char *)malloc(TEST_BUF_SIZE);
    out = (char *)malloc(TEST_BUF_SIZE);
    if (buf == 0 || out == 0) {
        fclose(f);
        free(buf);
        free(out);
        return 0;
    }
    n = (int)fread(buf, 1, TEST_BUF_SIZE - 1, f);
    fclose(f);
    buf[n] = 0;
    pos = strstr(buf, from);
    if (pos == 0) {
        free(buf);
        free(out);
        return 0;
    }
    i = (int)(pos - buf);
    flen = (int)strlen(from);
    tlen = (int)strlen(to);
    if (n - flen + tlen >= TEST_BUF_SIZE) {
        free(buf);
        free(out);
        return 0;
    }
    for (j = 0; j < i; ++j)
        out[j] = buf[j];
    for (k = 0; k < tlen; ++k)
        out[j + k] = to[k];
    j += tlen;
    for (k = i + flen; k < n; ++k)
        out[j++] = buf[k];
    out[j] = 0;
    free(buf);
    f = fopen("HUOLTO.TST", "wb");
    if (f == 0) {
        free(out);
        return 0;
    }
    ok = 1;
    if (fputs(out, f) == EOF)
        ok = 0;
    if (fclose(f) != 0)
        ok = 0;
    free(out);
    return ok;
}

static int door_matches(int room, int col, int row, int want_room,
                        int want_col, int want_row, int want_dir)
{
    int to_room, to_col, to_row, to_dir;

    map_set_room(room);
    if (map_tile(col, row) != TILE_DOOR)
        return 0;
    if (!map_door_target(col, row, &to_room, &to_col, &to_row, &to_dir))
        return 0;
    return to_room == want_room && to_col == want_col &&
           to_row == want_row && to_dir == want_dir;
}

static int file_exists(const char *path)
{
    FILE *f;

    f = fopen(path, "rb");
    if (f == 0)
        return 0;
    fclose(f);
    return 1;
}

static int write_text_file(const char *path, const char *text)
{
    FILE *f;
    int ok;

    f = fopen(path, "wb");
    if (f == 0)
        return 0;
    ok = (fputs(text, f) != EOF);
    if (fclose(f) != 0)
        ok = 0;
    return ok;
}

static int named_file_has(const char *path, const char *needle)
{
    FILE *f;
    char *buf;
    int n, ok;

    f = fopen(path, "rb");
    if (f == 0)
        return 0;
    buf = (char *)malloc(2048);
    if (buf == 0) {
        fclose(f);
        return 0;
    }
    n = (int)fread(buf, 1, 2047, f);
    fclose(f);
    buf[n] = 0;
    ok = strstr(buf, needle) != 0;
    free(buf);
    return ok;
}

/* Write a valid version 1 save file (0.17.0 format) for the
   compatibility test. */
static int write_v1_save(const char *path)
{
    FILE *f;
    int ok;

    f = fopen(path, "wb");
    if (f == 0)
        return 0;
    fputs("HUOLTO-SAVE 1\n", f);
    fputs("NIGHT 1\n", f);
    fputs("ELAPSED 47\n", f);
    fputs("PUMP_STOP 240\n", f);
    fputs("BUDGET_LEFT 510\n", f);
    fputs("BUDGET_SPENT 490\n", f);
    fputs("SPENT_TOTAL 0\n", f);
    fputs("HANDLED_TOTAL 0\n", f);
    fputs("DEFS 0 1 2 3 4 5\n", f);
    fputs("TASK 0 -1 1 0 -1 -1 0 0 0\n", f);
    fputs("TASK 1 1 1 1 110 230 190 0 0\n", f);
    fputs("TASK 2 -1 1 1 110 260 300 0 0\n", f);
    fputs("TASK 3 -1 0 0 -1 -1 0 0 0\n", f);
    fputs("TASK 4 -1 0 0 -1 -1 0 0 0\n", f);
    fputs("TASK 5 -1 0 0 -1 -1 0 0 0\n", f);
    fputs("HEAT 0 1 1 0 1 1 1 2 1\n", f);
    fputs("WORLD 1 1\n", f);
    fputs("PLAYER 18 292 324 0\n", f);
    fputs("END\n", f);
    ok = (ferror(f) == 0);
    if (fclose(f) != 0)
        ok = 0;
    return ok;
}

static void run_test(void)
{
    int i;
    int test23_ok;
    int x_wall, y_wall, y_block;
    int obj, picked1, picked2, count1, count2, front;
    int thermo_ok, measure_ok;
    int heat_before, heat_after;
    int normal_ok, pump_ok, press_ok, valve_ok, reset_ok;
    int board_front, board_ok;
    int rooms_ok, doors_ok, door_walk_ok, objects_ok, tiles_ok;
    int d_room, d_col, d_row, d_dir;
    int shift_open, pump_fail, pump_restart_ok, pump_again_run;
    int pump_again_stop, over_ok, log_opts_ok, log_ok, log2_ok;
    int log_minutes, reports_ok;
    int pro_price_ok, pro_order_ok, pro_done_ok, pro_cancel_ok;
    int pro_budget_ok, pro_pump_ok, pro_rad_ok, pro_note_ok;
    int sensor_ok, pipes_ok, task4_ok, sensor_note;
    int sensor2_ok, task56_ok, order_try;
    int fast_ok, move_pending, move_fast;
    int save_ok, nights_ok, night_try;
    int extra_ok, tools_ok, diff_ok, worse_ok, v2_ok, stats_ok;
    Stats st;
    unsigned long wait_start, wait_end;
    static ShiftState exp_ss, got_ss;
    static HeatingState exp_hs, got_hs;
    static WorldState exp_ws, got_ws;
    int exp_room, exp_x, exp_y, exp_dir;
    const char *restart_label;
    const char *restart_text;
    char clk[8];
    char tbuf[96];
    SaveSlotInfo sinfo;

    shift_init();
    map_set_room(ROOM_HEAT);

    /* Walk right into the machine column. */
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
    obj = world_object_at(4, 10);
    thermo_ok = (world_has_thermometer() == 0 &&
                 world_object_can_measure(world_object_at(17, 1)) &&
                 world_object_can_measure(6) &&
                 world_object_can_measure(8) &&
                 world_object_can_measure(18) &&
                 !world_object_can_measure(19) &&
                 !world_object_can_measure(20) &&
                 !world_object_can_measure(obj) &&
                 !world_object_can_measure(world_object_at(17, 2)) &&
                 world_measure_object(world_object_at(17, 1))[0] == 0 &&
                 world_measure_pipes()[0] == 0);
    picked1 = world_use_object(obj);
    count1 = world_inventory_count();
    thermo_ok = thermo_ok && world_has_thermometer() == 1 &&
                world_measure_object(world_object_at(17, 1))[0] != 0 &&
                world_measure_object(obj)[0] == 0;
    picked2 = world_use_object(obj);
    count2 = world_inventory_count();

    /* Meter board and direct opening of the meter view. */
    player_init(17, 5);
    player_set_dir(DIR_DOWN);
    board_front = front_object();
    board_ok = (board_front == 7 &&
                world_object_opens_meter_view(world_object_at(17, 6)) &&
                world_object_opens_meter_view(world_object_at(17, 2)) &&
                world_object_opens_meter_view(world_object_at(17, 3)) &&
                world_object_opens_meter_view(world_object_at(17, 4)) &&
                world_object_opens_meter_view(world_object_at(17, 5)) &&
                !world_object_opens_meter_view(world_object_at(17, 1)) &&
                !world_object_opens_meter_view(world_object_at(2, 10)));

    /* Rooms: 24 rooms in the building. */
    map_set_room(ROOM_HEAT);
    rooms_ok = (ROOM_COUNT == 24 &&
                map_room() == ROOM_HEAT &&
                strcmp(map_room_name(ROOM_PIHA), "PIHA") == 0 &&
                strcmp(map_room_name(ROOM_STAIR_A1),
                       "PORRASH. A, 1. KRS") == 0 &&
                strcmp(map_room_name(ROOM_STAIR_B3),
                       "PORRASH. B, 3. KRS") == 0 &&
                strcmp(map_room_name(ROOM_APT1), "ASUNTO 1") == 0 &&
                strcmp(map_room_name(ROOM_APT12), "ASUNTO 12") == 0 &&
                strcmp(map_room_name(ROOM_KELLARI), "KELLARI") == 0 &&
                strcmp(map_room_name(ROOM_HEAT), "LAMMONJAKOHUONE") == 0 &&
                strcmp(map_room_name(ROOM_VENT),
                       "ILMANVAIHTOKONEHUONE") == 0 &&
                strcmp(map_room_name(ROOM_ELECTRIC),
                       "SAHKOPAAKESKUS") == 0 &&
                strcmp(map_room_name(ROOM_STORAGE), "VARASTO") == 0 &&
                map_tile(2, 11) == TILE_DOOR &&
                map_is_solid(2, 11) &&
                map_tile(10, 11) != TILE_DOOR &&
                world_object_at(17, 1) == 0 &&
                world_object_at(4, 10) == 2 &&
                world_object_at(2, 1) == -1);
    /* Piha: facade, two entrances and a yard that can be walked. */
    map_set_room(ROOM_PIHA);
    rooms_ok = rooms_ok &&
               map_tile(5, 5) == TILE_DOOR &&
               map_tile(14, 5) == TILE_DOOR &&
               map_is_solid(5, 5) && map_is_solid(14, 5) &&
               map_is_solid(10, 2) &&
               map_tile(5, 6) == TILE_FLOOR && !map_is_solid(5, 6) &&
               map_tile(14, 6) == TILE_FLOOR && !map_is_solid(14, 6) &&
               map_is_solid(9, 8) && map_is_solid(0, 8) &&
               map_is_solid(19, 8);
    /* Porrashuone A, 1. kerros: kaksi asunnon ovea, sisaantulo ja
       portaat. */
    map_set_room(ROOM_STAIR_A1);
    rooms_ok = rooms_ok &&
               map_tile(4, 11) == TILE_DOOR &&
               map_tile(15, 11) == TILE_DOOR &&
               map_tile(9, 11) == TILE_DOOR &&
               map_tile(0, 8) == TILE_DOOR &&
               map_tile(19, 4) == TILE_DOOR &&
               map_is_solid(4, 11) && map_is_solid(15, 11) &&
               map_tile(2, 0) == TILE_WINDOW && map_is_solid(2, 0) &&
               map_tile(1, 8) == TILE_STAIRS && !map_is_solid(1, 8) &&
               map_tile(18, 4) == TILE_STAIRS && !map_is_solid(18, 4) &&
               world_object_at(2, 1) == -1;
    /* Asunnot 1-12: ovet, lattiat, kalusteet ja patterit. */
    map_set_room(ROOM_APT1);
    rooms_ok = rooms_ok &&
               map_tile(9, 11) == TILE_DOOR && map_is_solid(9, 11) &&
               !map_is_solid(9, 10) && map_tile(9, 10) == TILE_RUG &&
               map_tile(11, 1) == TILE_COUNTER && map_is_solid(11, 1) &&
               map_tile(14, 1) == TILE_COUNTER && map_is_solid(14, 1) &&
               map_tile(17, 1) == TILE_TILE && !map_is_solid(17, 1) &&
               map_tile(15, 8) == TILE_TILE && !map_is_solid(15, 8) &&
               map_tile(13, 8) == TILE_BATH && map_is_solid(13, 8) &&
               map_tile(2, 8) == TILE_BED && map_is_solid(2, 8) &&
               map_tile(5, 1) == TILE_SOFA && map_is_solid(5, 1) &&
               map_tile(5, 3) == TILE_TABLE && map_is_solid(5, 3) &&
               map_tile(4, 3) == TILE_RUG && !map_is_solid(4, 3) &&
               map_tile(8, 3) == TILE_CABINET && map_is_solid(8, 3) &&
               map_tile(1, 5) == TILE_PLANT && map_is_solid(1, 5) &&
               map_tile(0, 8) == TILE_WINDOW && map_is_solid(0, 8) &&
               world_object_at(2, 1) == 8 &&
               world_object_at(17, 1) == -1;
    map_set_room(ROOM_APT2);
    rooms_ok = rooms_ok &&
               map_tile(10, 11) == TILE_DOOR && map_is_solid(10, 11) &&
               !map_is_solid(10, 10) && map_tile(10, 10) == TILE_RUG &&
               map_tile(19, 8) == TILE_WINDOW && map_is_solid(19, 8) &&
               world_object_at(17, 1) == 9 &&
               world_object_at(2, 1) == -1;
    map_set_room(ROOM_APT3);
    rooms_ok = rooms_ok &&
               map_tile(9, 11) == TILE_DOOR && map_is_solid(9, 11) &&
               map_tile(2, 2) == TILE_BATH && map_is_solid(2, 2) &&
               map_tile(3, 2) == TILE_BATH && map_is_solid(3, 2) &&
               map_tile(1, 2) == TILE_TILE && !map_is_solid(1, 2) &&
               map_tile(4, 5) == TILE_FLOOR && !map_is_solid(4, 5) &&
               map_tile(0, 7) == TILE_WINDOW && map_is_solid(0, 7) &&
               world_object_at(1, 7) == 10;
    map_set_room(ROOM_APT4);
    rooms_ok = rooms_ok &&
               map_tile(10, 11) == TILE_DOOR && map_is_solid(10, 11) &&
               map_tile(19, 7) == TILE_WINDOW && map_is_solid(19, 7) &&
               world_object_at(18, 7) == 11;
    map_set_room(ROOM_APT5);
    rooms_ok = rooms_ok && world_object_at(2, 1) == 12;
    map_set_room(ROOM_APT6);
    rooms_ok = rooms_ok && map_tile(10, 11) == TILE_DOOR &&
               world_object_at(17, 1) == 13;
    map_set_room(ROOM_APT7);
    rooms_ok = rooms_ok && map_tile(10, 11) == TILE_DOOR &&
               world_object_at(17, 1) == 14;
    map_set_room(ROOM_APT8);
    rooms_ok = rooms_ok && map_tile(9, 11) == TILE_DOOR &&
               world_object_at(1, 7) == 15;
    map_set_room(ROOM_APT9);
    rooms_ok = rooms_ok && world_object_at(2, 1) == 16;
    map_set_room(ROOM_APT10);
    rooms_ok = rooms_ok && world_object_at(2, 1) == 17;
    map_set_room(ROOM_APT11);
    rooms_ok = rooms_ok && map_tile(10, 11) == TILE_DOOR &&
               map_tile(19, 7) == TILE_WINDOW &&
               world_object_at(18, 7) == 18;
    map_set_room(ROOM_APT12);
    rooms_ok = rooms_ok &&
               map_tile(9, 11) == TILE_DOOR && map_is_solid(9, 11) &&
               map_tile(9, 0) != TILE_DOOR &&
               world_object_at(2, 1) == 6 &&
               world_object_at(17, 1) == -1;
    /* Kellarikaytava ja tekniset tilat. */
    map_set_room(ROOM_KELLARI);
    rooms_ok = rooms_ok &&
               map_tile(2, 0) == TILE_DOOR &&
               map_tile(17, 0) == TILE_DOOR &&
               map_tile(0, 6) == TILE_DOOR &&
               map_tile(19, 6) == TILE_DOOR &&
               map_tile(9, 11) == TILE_DOOR &&
               !map_is_solid(2, 1) && !map_is_solid(17, 1) &&
               !map_is_solid(1, 6) && !map_is_solid(18, 6) &&
               !map_is_solid(9, 10) &&
               world_object_at(17, 1) == -1;
    map_set_room(ROOM_VENT);
    rooms_ok = rooms_ok &&
               map_tile(17, 11) == TILE_DOOR && map_is_solid(17, 11) &&
               map_tile(8, 3) == TILE_MACHINE && map_is_solid(8, 3) &&
               world_object_at(8, 3) == 19 &&
               world_object_at(6, 2) == 19 &&
               world_object_at(11, 3) == 19 &&
               world_object_at(17, 1) == -1;
    map_set_room(ROOM_ELECTRIC);
    rooms_ok = rooms_ok &&
               map_tile(19, 6) == TILE_DOOR && map_is_solid(19, 6) &&
               map_tile(5, 2) == TILE_MACHINE && map_is_solid(5, 2) &&
               world_object_at(5, 2) == 20 &&
               world_object_at(2, 2) == 20 &&
               world_object_at(17, 2) == 20 &&
               world_object_at(5, 1) == -1;
    map_set_room(ROOM_STORAGE);
    rooms_ok = rooms_ok &&
               map_tile(0, 6) == TILE_DOOR && map_is_solid(0, 6) &&
               map_tile(3, 2) == TILE_SHELF && map_is_solid(3, 2) &&
               world_object_at(3, 2) == 21 &&
               world_object_at(5, 2) == 21 &&
               world_object_at(3, 8) == 21 &&
               world_object_at(9, 4) == -1;

    /* Walking on rugs, tile floors and stairs; furniture blocks. */
    map_set_room(ROOM_APT12);
    player_init(9, 10);
    for (i = 0; i < 20; ++i)
        player_move(0, -PLAYER_SPEED);
    tiles_ok = (player_y() < 280);
    player_init(9, 10);
    for (i = 0; i < 30; ++i)
        player_move(-PLAYER_SPEED, 0);
    tiles_ok = tiles_ok && player_x() == 288;
    player_init(15, 8);
    for (i = 0; i < 20; ++i)
        player_move(0, -PLAYER_SPEED);
    tiles_ok = tiles_ok && player_y() == 224 &&
               map_tile(15, 8) == TILE_TILE;
    map_set_room(ROOM_STAIR_A1);
    player_init(1, 8);
    for (i = 0; i < 10; ++i)
        player_move(PLAYER_SPEED, 0);
    tiles_ok = tiles_ok && player_x() == 76 &&
               map_tile(2, 8) == TILE_STAIRS;

    /* New objects: other radiators follow the network temperature. */
    heating_init();
    map_set_room(ROOM_HEAT);
    objects_ok = (world_object_name(19)[0] != 0 &&
                  world_object_name(20)[0] != 0 &&
                  world_object_name(21)[0] != 0 &&
                  world_object_opens_meter_view(19) == 0 &&
                  world_object_opens_meter_view(20) == 0 &&
                  world_object_opens_meter_view(21) == 0 &&
                  world_object_action_label(8) == 0 &&
                  world_object_action_label(19) == 0 &&
                  world_object_action_label(20) == 0 &&
                  world_object_action_label(21) == 0 &&
                  world_object_line(19, 0)[0] != 0 &&
                  world_object_line(19, 1)[0] != 0 &&
                  world_object_line(20, 0)[0] != 0 &&
                  world_object_line(20, 1)[0] != 0 &&
                  world_object_line(21, 0)[0] != 0 &&
                  world_object_line(21, 1)[0] != 0 &&
                  heating_network_radiator_temp() == 40 &&
                  strcmp(world_measure_object(8),
                         "PATTERIN PINTA: 40 C") == 0 &&
                  strcmp(world_measure_object(18),
                         "PATTERIN PINTA: 40 C") == 0 &&
                  world_measure_object(19)[0] == 0 &&
                  world_measure_object(21)[0] == 0);
    map_set_room(ROOM_APT1);
    objects_ok = objects_ok &&
                 strcmp(world_object_name(world_object_at(2, 1)),
                        "PATTERI (ASUNTO 1)") == 0 &&
                 strcmp(world_object_line(world_object_at(2, 1), 0),
                        "PATTERI ON LAMMIN.") == 0 &&
                 strcmp(world_object_line(world_object_at(2, 1), 1),
                        "EI TOIMENPITEITA.") == 0;
    heating_set_outdoor_sensor_fault(1);
    objects_ok = objects_ok &&
                 heating_network_radiator_temp() == 28 &&
                 strcmp(world_object_line(world_object_at(2, 1), 0),
                        "PATTERI ON HAALEA.") == 0 &&
                 strcmp(world_object_line(world_object_at(2, 1), 1),
                        "TARKISTA LAMMITYSVERKKO.") == 0 &&
                 strcmp(world_measure_object(world_object_at(2, 1)),
                        "PATTERIN PINTA: 28 C") == 0;
    heating_set_outdoor_sensor_fault(0);
    heating_set_pump_stopped(1);
    objects_ok = objects_ok &&
                 heating_network_radiator_temp() == 22 &&
                 strcmp(world_object_line(world_object_at(2, 1), 0),
                        "PATTERI ON KYLMAA.") == 0;
    heating_init();
    map_set_room(ROOM_HEAT);

    /* Doors: each door leads to the right room and spawn tile. */
    doors_ok =
        door_matches(ROOM_PIHA, 5, 5, ROOM_STAIR_A1, 9, 10, DIR_UP) &&
        door_matches(ROOM_STAIR_A1, 9, 11, ROOM_PIHA, 5, 6, DIR_DOWN) &&
        door_matches(ROOM_PIHA, 14, 5, ROOM_STAIR_B1, 9, 10, DIR_UP) &&
        door_matches(ROOM_STAIR_B1, 9, 11, ROOM_PIHA, 14, 6, DIR_DOWN) &&
        door_matches(ROOM_STAIR_A1, 19, 4, ROOM_STAIR_A2, 1, 4, DIR_RIGHT) &&
        door_matches(ROOM_STAIR_A2, 0, 4, ROOM_STAIR_A1, 18, 4, DIR_LEFT) &&
        door_matches(ROOM_STAIR_A2, 19, 4, ROOM_STAIR_A3, 1, 4, DIR_RIGHT) &&
        door_matches(ROOM_STAIR_A3, 0, 4, ROOM_STAIR_A2, 18, 4, DIR_LEFT) &&
        door_matches(ROOM_STAIR_B1, 19, 4, ROOM_STAIR_B2, 1, 4, DIR_RIGHT) &&
        door_matches(ROOM_STAIR_B2, 0, 4, ROOM_STAIR_B1, 18, 4, DIR_LEFT) &&
        door_matches(ROOM_STAIR_B2, 19, 4, ROOM_STAIR_B3, 1, 4, DIR_RIGHT) &&
        door_matches(ROOM_STAIR_B3, 0, 4, ROOM_STAIR_B2, 18, 4, DIR_LEFT) &&
        door_matches(ROOM_STAIR_A1, 0, 8, ROOM_KELLARI, 9, 10, DIR_UP) &&
        door_matches(ROOM_KELLARI, 9, 11, ROOM_STAIR_A1, 1, 8, DIR_RIGHT) &&
        door_matches(ROOM_KELLARI, 2, 0, ROOM_HEAT, 2, 10, DIR_UP) &&
        door_matches(ROOM_HEAT, 2, 11, ROOM_KELLARI, 2, 1, DIR_DOWN) &&
        door_matches(ROOM_KELLARI, 17, 0, ROOM_VENT, 17, 10, DIR_UP) &&
        door_matches(ROOM_VENT, 17, 11, ROOM_KELLARI, 17, 1, DIR_DOWN) &&
        door_matches(ROOM_KELLARI, 0, 6, ROOM_ELECTRIC, 18, 6, DIR_LEFT) &&
        door_matches(ROOM_ELECTRIC, 19, 6, ROOM_KELLARI, 1, 6, DIR_RIGHT) &&
        door_matches(ROOM_KELLARI, 19, 6, ROOM_STORAGE, 1, 6, DIR_RIGHT) &&
        door_matches(ROOM_STORAGE, 0, 6, ROOM_KELLARI, 18, 6, DIR_LEFT) &&
        door_matches(ROOM_STAIR_A1, 4, 11, ROOM_APT1, 9, 10, DIR_UP) &&
        door_matches(ROOM_APT1, 9, 11, ROOM_STAIR_A1, 4, 10, DIR_UP) &&
        door_matches(ROOM_STAIR_A1, 15, 11, ROOM_APT2, 10, 10, DIR_UP) &&
        door_matches(ROOM_APT2, 10, 11, ROOM_STAIR_A1, 15, 10, DIR_UP) &&
        door_matches(ROOM_STAIR_A2, 4, 11, ROOM_APT3, 9, 10, DIR_UP) &&
        door_matches(ROOM_APT3, 9, 11, ROOM_STAIR_A2, 4, 10, DIR_UP) &&
        door_matches(ROOM_STAIR_A2, 15, 11, ROOM_APT4, 10, 10, DIR_UP) &&
        door_matches(ROOM_APT4, 10, 11, ROOM_STAIR_A2, 15, 10, DIR_UP) &&
        door_matches(ROOM_STAIR_A3, 4, 11, ROOM_APT5, 9, 10, DIR_UP) &&
        door_matches(ROOM_APT5, 9, 11, ROOM_STAIR_A3, 4, 10, DIR_UP) &&
        door_matches(ROOM_STAIR_A3, 15, 11, ROOM_APT6, 10, 10, DIR_UP) &&
        door_matches(ROOM_APT6, 10, 11, ROOM_STAIR_A3, 15, 10, DIR_UP) &&
        door_matches(ROOM_STAIR_B1, 4, 11, ROOM_APT7, 10, 10, DIR_UP) &&
        door_matches(ROOM_APT7, 10, 11, ROOM_STAIR_B1, 4, 10, DIR_UP) &&
        door_matches(ROOM_STAIR_B1, 15, 11, ROOM_APT8, 9, 10, DIR_UP) &&
        door_matches(ROOM_APT8, 9, 11, ROOM_STAIR_B1, 15, 10, DIR_UP) &&
        door_matches(ROOM_STAIR_B2, 4, 11, ROOM_APT9, 9, 10, DIR_UP) &&
        door_matches(ROOM_APT9, 9, 11, ROOM_STAIR_B2, 4, 10, DIR_UP) &&
        door_matches(ROOM_STAIR_B2, 15, 11, ROOM_APT10, 9, 10, DIR_UP) &&
        door_matches(ROOM_APT10, 9, 11, ROOM_STAIR_B2, 15, 10, DIR_UP) &&
        door_matches(ROOM_STAIR_B3, 4, 11, ROOM_APT11, 10, 10, DIR_UP) &&
        door_matches(ROOM_APT11, 10, 11, ROOM_STAIR_B3, 4, 10, DIR_UP) &&
        door_matches(ROOM_STAIR_B3, 15, 11, ROOM_APT12, 9, 10, DIR_UP) &&
        door_matches(ROOM_APT12, 9, 11, ROOM_STAIR_B3, 15, 10, DIR_UP);
    map_set_room(ROOM_HEAT);
    doors_ok = doors_ok &&
               map_door_target(10, 11, &d_room, &d_col, &d_row,
                               &d_dir) == 0 &&
               map_door_target(17, 6, &d_room, &d_col, &d_row,
                               &d_dir) == 0;
    map_set_room(ROOM_APT12);
    doors_ok = doors_ok &&
               map_door_target(9, 0, &d_room, &d_col, &d_row,
                               &d_dir) == 0;

    /* Going through doors: the room changes and the player appears in
       front of the matching door in the other room. A door is solid,
       so it cannot be walked through without Enter. */
    map_set_room(ROOM_HEAT);
    player_init(2, 10);
    for (i = 0; i < 30; ++i)
        player_move(0, PLAYER_SPEED);
    door_walk_ok = (player_y() == 328 && map_room() == ROOM_HEAT);
    player_init(2, 10);
    player_set_dir(DIR_UP);
    door_walk_ok = door_walk_ok && enter_door() == 0 &&
                   map_room() == ROOM_HEAT;
    player_set_dir(DIR_DOWN);
    door_walk_ok = door_walk_ok && enter_door() == 1 &&
                   map_room() == ROOM_KELLARI &&
                   player_x() / TILE_SIZE == 2 &&
                   player_y() / TILE_SIZE == 1 &&
                   player_dir() == DIR_DOWN;
    player_set_dir(DIR_UP);
    door_walk_ok = door_walk_ok && enter_door() == 1 &&
                   map_room() == ROOM_HEAT &&
                   player_x() / TILE_SIZE == 2 &&
                   player_y() / TILE_SIZE == 10 &&
                   player_dir() == DIR_UP;
    /* Piha -> porrashuone A -> asunto 1 and back, then to basement. */
    map_set_room(ROOM_PIHA);
    player_init(5, 6);
    player_set_dir(DIR_UP);
    door_walk_ok = door_walk_ok && enter_door() == 1 &&
                   map_room() == ROOM_STAIR_A1 &&
                   player_x() / TILE_SIZE == 9 &&
                   player_y() / TILE_SIZE == 10 &&
                   player_dir() == DIR_UP;
    player_init(4, 10);
    player_set_dir(DIR_DOWN);
    door_walk_ok = door_walk_ok && enter_door() == 1 &&
                   map_room() == ROOM_APT1 &&
                   player_x() / TILE_SIZE == 9 &&
                   player_y() / TILE_SIZE == 10 &&
                   player_dir() == DIR_UP;
    player_set_dir(DIR_DOWN);
    door_walk_ok = door_walk_ok && enter_door() == 1 &&
                   map_room() == ROOM_STAIR_A1 &&
                   player_x() / TILE_SIZE == 4 &&
                   player_y() / TILE_SIZE == 10 &&
                   player_dir() == DIR_UP;
    player_init(1, 8);
    player_set_dir(DIR_LEFT);
    door_walk_ok = door_walk_ok && enter_door() == 1 &&
                   map_room() == ROOM_KELLARI &&
                   player_x() / TILE_SIZE == 9 &&
                   player_y() / TILE_SIZE == 10 &&
                   player_dir() == DIR_UP;
    player_init(9, 10);
    player_set_dir(DIR_UP);
    door_walk_ok = door_walk_ok && enter_door() == 0 &&
                   map_room() == ROOM_KELLARI;
    /* Apartment 12 door from stairwell B3. */
    map_set_room(ROOM_STAIR_B3);
    player_init(15, 10);
    player_set_dir(DIR_DOWN);
    door_walk_ok = door_walk_ok && enter_door() == 1 &&
                   map_room() == ROOM_APT12 &&
                   player_x() / TILE_SIZE == 9 &&
                   player_y() / TILE_SIZE == 10 &&
                   player_dir() == DIR_UP;
    /* Kellarista IV-konehuoneeseen, sahkopaakeskukseen ja varastoon. */
    map_set_room(ROOM_KELLARI);
    player_init(17, 1);
    player_set_dir(DIR_UP);
    door_walk_ok = door_walk_ok && enter_door() == 1 &&
                   map_room() == ROOM_VENT &&
                   player_x() / TILE_SIZE == 17 &&
                   player_y() / TILE_SIZE == 10 &&
                   player_dir() == DIR_UP;
    player_set_dir(DIR_DOWN);
    door_walk_ok = door_walk_ok && enter_door() == 1 &&
                   map_room() == ROOM_KELLARI &&
                   player_x() / TILE_SIZE == 17 &&
                   player_y() / TILE_SIZE == 1 &&
                   player_dir() == DIR_DOWN;
    player_init(1, 6);
    player_set_dir(DIR_LEFT);
    door_walk_ok = door_walk_ok && enter_door() == 1 &&
                   map_room() == ROOM_ELECTRIC &&
                   player_x() / TILE_SIZE == 18 &&
                   player_y() / TILE_SIZE == 6 &&
                   player_dir() == DIR_LEFT;
    player_set_dir(DIR_RIGHT);
    door_walk_ok = door_walk_ok && enter_door() == 1 &&
                   map_room() == ROOM_KELLARI &&
                   player_x() / TILE_SIZE == 1 &&
                   player_y() / TILE_SIZE == 6 &&
                   player_dir() == DIR_RIGHT;
    player_init(18, 6);
    player_set_dir(DIR_RIGHT);
    door_walk_ok = door_walk_ok && enter_door() == 1 &&
                   map_room() == ROOM_STORAGE &&
                   player_x() / TILE_SIZE == 1 &&
                   player_y() / TILE_SIZE == 6 &&
                   player_dir() == DIR_RIGHT;
    player_set_dir(DIR_LEFT);
    door_walk_ok = door_walk_ok && enter_door() == 1 &&
                   map_room() == ROOM_KELLARI &&
                   player_x() / TILE_SIZE == 18 &&
                   player_y() / TILE_SIZE == 6 &&
                   player_dir() == DIR_LEFT;
    /* Porrashuoneet A ja B: kerrokset seka asunnot 6 ja 11. */
    map_set_room(ROOM_STAIR_A1);
    player_init(18, 4);
    player_set_dir(DIR_RIGHT);
    door_walk_ok = door_walk_ok && enter_door() == 1 &&
                   map_room() == ROOM_STAIR_A2 &&
                   player_x() / TILE_SIZE == 1 &&
                   player_y() / TILE_SIZE == 4 &&
                   player_dir() == DIR_RIGHT;
    player_init(18, 4);
    player_set_dir(DIR_RIGHT);
    door_walk_ok = door_walk_ok && enter_door() == 1 &&
                   map_room() == ROOM_STAIR_A3 &&
                   player_x() / TILE_SIZE == 1 &&
                   player_y() / TILE_SIZE == 4 &&
                   player_dir() == DIR_RIGHT;
    player_init(15, 10);
    player_set_dir(DIR_DOWN);
    door_walk_ok = door_walk_ok && enter_door() == 1 &&
                   map_room() == ROOM_APT6 &&
                   player_x() / TILE_SIZE == 10 &&
                   player_y() / TILE_SIZE == 10 &&
                   player_dir() == DIR_UP;
    map_set_room(ROOM_PIHA);
    player_init(14, 6);
    player_set_dir(DIR_UP);
    door_walk_ok = door_walk_ok && enter_door() == 1 &&
                   map_room() == ROOM_STAIR_B1 &&
                   player_x() / TILE_SIZE == 9 &&
                   player_y() / TILE_SIZE == 10 &&
                   player_dir() == DIR_UP;
    player_init(18, 4);
    player_set_dir(DIR_RIGHT);
    door_walk_ok = door_walk_ok && enter_door() == 1 &&
                   map_room() == ROOM_STAIR_B2 &&
                   player_x() / TILE_SIZE == 1 &&
                   player_y() / TILE_SIZE == 4 &&
                   player_dir() == DIR_RIGHT;
    player_init(18, 4);
    player_set_dir(DIR_RIGHT);
    door_walk_ok = door_walk_ok && enter_door() == 1 &&
                   map_room() == ROOM_STAIR_B3 &&
                   player_x() / TILE_SIZE == 1 &&
                   player_y() / TILE_SIZE == 4 &&
                   player_dir() == DIR_RIGHT;
    player_init(4, 10);
    player_set_dir(DIR_DOWN);
    door_walk_ok = door_walk_ok && enter_door() == 1 &&
                   map_room() == ROOM_APT11 &&
                   player_x() / TILE_SIZE == 10 &&
                   player_y() / TILE_SIZE == 10 &&
                   player_dir() == DIR_UP;
    map_set_room(ROOM_HEAT);

    /* Heating simulation: radiator fault and fixing action. The
       radiator is in apartment 12. */
    heating_init();
    map_set_room(ROOM_APT12);
    heat_before = heating_radiator_heats();
    measure_ok = (strcmp(world_measure_object(world_object_at(2, 1)),
                         "PATTERIN PINTA: 22 C") == 0);
    world_do_action(world_object_at(2, 1));
    heat_after = heating_radiator_heats();
    measure_ok = measure_ok &&
                 strcmp(world_measure_object(world_object_at(2, 1)),
                        "PATTERIN PINTA: 40 C") == 0;
    map_set_room(ROOM_HEAT);
    measure_ok = measure_ok &&
                 strcmp(world_measure_object(world_object_at(17, 1)),
                        "PUMPUN RUNKO: 38 C") == 0;
    heating_set_pump_stopped(1);
    measure_ok = measure_ok &&
                 strcmp(world_measure_object(world_object_at(17, 1)),
                        "PUMPUN RUNKO: 22 C") == 0;
    heating_set_pump_stopped(0);

    /* Normal state: all three sections of the substation. */
    normal_ok = (heating_pump_running() == 1 &&
                 heating_supply_temp() == 42 &&
                 heating_return_temp() == 38 &&
                 heating_pressure_dbar() == 14 &&
                 heating_primary_supply_temp() == 85 &&
                 heating_primary_return_temp() == 45 &&
                 heating_primary_pressure_diff_dbar() == 8 &&
                 heating_energy_power_kw() == 50 &&
                 heating_energy_total_kwh() == 12450 &&
                 heating_primary_flow_dl_h() == 11 &&
                 heating_outdoor_temp() == -5 &&
                 heating_auto_supply_target() == 42 &&
                 heating_valve_position() == 9 &&
                 heating_dhw_temp() == 58 &&
                 heating_dhw_target_temp() == 58 &&
                 heating_auto_pressure_alarm() == 0);

    /* Pump stopped: no circulation, secondary cools, primary return rises. */
    heating_set_pump_stopped(1);
    pump_ok = (heating_pump_running() == 0 &&
               heating_supply_temp() == 22 &&
               heating_return_temp() == 22 &&
               heating_primary_return_temp() == 85 &&
               heating_energy_power_kw() == 0 &&
               heating_primary_flow_dl_h() == 0 &&
               heating_auto_pump_running() == 0);
    heating_set_pump_stopped(0);

    /* Low network pressure: alarm and weaker heat transfer. The
       automation opens the valve to compensate (9 -> 33 %), but the
       pressure still limits the transfer to 60 %. */
    heating_init();
    heating_set_pressure_fault(1);
    press_ok = (heating_pressure_dbar() == 7 &&
                heating_auto_pressure_dbar() == 7 &&
                heating_auto_pressure_alarm() == 1 &&
                heating_supply_temp() == 34 &&
                heating_return_temp() == 32 &&
                heating_primary_return_temp() == 61 &&
                heating_energy_power_kw() == 30 &&
                heating_primary_flow_dl_h() == 6 &&
                heating_valve_position() == 33 &&
                heating_auto_supply_temp() == 34 &&
                heating_auto_valve_position() == 33 &&
                strcmp(world_measure_pipes(),
                       "MITTAUS: MENOVESI 34 C PALUUVESI 32 C") == 0);
    heating_set_pressure_fault(0);

    /* Supply temperature sensor fault: the sensor is stuck at 45 C.
       The automation closes the valve, so the true supply and return
       cool to 22 C while the automation still shows 45 C. */
    heating_init();
    pipes_ok = (strcmp(world_measure_pipes(),
                       "MITTAUS: MENOVESI 42 C PALUUVESI 38 C") == 0);
    heating_set_pressure_fault(1);
    heating_set_supply_sensor_fault(1);
    sensor_ok = (heating_supply_sensor_fault() == 1 &&
                 heating_auto_supply_temp() == 45 &&
                 heating_auto_supply_target() == 42 &&
                 heating_supply_temp() == 22 &&
                 heating_return_temp() == 22 &&
                 heating_pressure_dbar() == 7 &&
                 heating_auto_pressure_alarm() == 1 &&
                 heating_valve_position() == 0 &&
                 heating_auto_valve_position() == 0 &&
                 heating_auto_return_temp() == 22 &&
                 heating_energy_power_kw() == 0 &&
                 heating_primary_flow_dl_h() == 0 &&
                 heating_primary_return_temp() == 85 &&
                 heating_radiator_temp() == 22 &&
                 heating_pump_temp() == 22 &&
                 strcmp(world_measure_pipes(),
                        "MITTAUS: MENOVESI 22 C PALUUVESI 22 C") == 0);
    /* Fixing the sensor restores the measured value; low pressure still
       limits the supply to 34 C and the valve opens to 33 %. */
    heating_set_supply_sensor_fault(0);
    sensor_ok = sensor_ok &&
                heating_supply_sensor_fault() == 0 &&
                heating_auto_supply_temp() == 34 &&
                heating_supply_temp() == 34 &&
                heating_return_temp() == 32 &&
                heating_valve_position() == 33 &&
                heating_auto_valve_position() == 33 &&
                heating_energy_power_kw() == 30;
    heating_set_pressure_fault(0);
    sensor_ok = sensor_ok &&
                heating_auto_supply_temp() == 42 &&
                heating_auto_return_temp() == 38 &&
                heating_valve_position() == 9 &&
                heating_energy_power_kw() == 50;
    heating_init();

    /* Control valve stuck: no heat transfer. */
    heating_set_valve_stuck(1);
    valve_ok = (heating_valve_position() == 0 &&
                heating_supply_temp() == 22 &&
                heating_primary_return_temp() == 85 &&
                heating_energy_power_kw() == 0);
    heating_set_valve_stuck(0);

    /* Reset returns to the normal state. */
    heating_init();
    reset_ok = (heating_supply_temp() == 42 &&
                heating_pressure_dbar() == 14 &&
                heating_pump_running() == 1 &&
                heating_auto_pressure_alarm() == 0);

    /* Fast controls for testing: Shift + arrow queues four times more
       movement, and F speeds up the clock by 8x. */
    move_pending = 0;
    move_fast = 0;
    queue_move(&move_pending, &move_fast, 0);
    fast_ok = (move_pending == KEY_STEP && move_fast == 0 &&
               move_frame_step(move_pending, move_fast) == MOVE_STEP);
    move_pending = 0;
    queue_move(&move_pending, &move_fast, 1);
    fast_ok = fast_ok && move_pending == FAST_KEY_STEP && move_fast == 1 &&
              move_frame_step(move_pending, move_fast) == FAST_STEP &&
              FAST_STEP == 4 * MOVE_STEP &&
              FAST_KEY_STEP == 4 * KEY_STEP &&
              FAST_PENDING == 4 * MOVE_PENDING;
    queue_move(&move_pending, &move_fast, 1);
    fast_ok = fast_ok && move_pending == FAST_PENDING;
    fast_ok = fast_ok && move_frame_step(3, 1) == 3;
    fast_ok = fast_ok && input_shift_down() == 0;

    shift_init();
    fast_ok = fast_ok && shift_time_fast() == 0 &&
              shift_time_speed() == 1 &&
              shift_minutes_elapsed() == 0;
    shift_tick_seconds(1);
    fast_ok = fast_ok && shift_minutes_elapsed() == 1;
    shift_toggle_time_fast();
    fast_ok = fast_ok && shift_time_fast() == 1 &&
              shift_time_speed() == SHIFT_TIME_FAST;
    shift_tick_seconds(1);
    fast_ok = fast_ok && shift_minutes_elapsed() == 1 + SHIFT_TIME_FAST;
    shift_advance_minutes(5);
    fast_ok = fast_ok && shift_minutes_elapsed() == 6 + SHIFT_TIME_FAST;
    shift_toggle_time_fast();
    fast_ok = fast_ok && shift_time_fast() == 0;
    shift_tick_seconds(2);
    fast_ok = fast_ok && shift_minutes_elapsed() == 8 + SHIFT_TIME_FAST;
    shift_tick_seconds(10000);
    fast_ok = fast_ok && shift_is_over() == 1 && shift_minutes_left() == 0;
    shift_init();
    fast_ok = fast_ok && shift_minutes_elapsed() == 0 &&
              shift_time_fast() == 0;

    /* Shift start: clock 22:00 and the six faults active. */
    shift_init();
    shift_clock_text(clk);
    shift_open = (shift_minutes_elapsed() == 0 &&
                  strcmp(clk, "22:00") == 0 &&
                  heating_pressure_dbar() == 7 &&
                  heating_auto_pressure_alarm() == 1 &&
                  heating_pump_running() == 1 &&
                  heating_pump_noise() == 1 &&
                  !heating_radiator_heats() &&
                  heating_supply_sensor_fault() == 1 &&
                  heating_auto_supply_temp() == 45 &&
                  heating_supply_temp() == 22 &&
                  heating_valve_position() == 0 &&
                  heating_outdoor_sensor_fault() == 1 &&
                  heating_auto_outdoor_temp() == 10 &&
                  heating_auto_supply_target() == 30 &&
                  heating_dhw_sensor_fault() == 1 &&
                  heating_dhw_temp() == 22 &&
                  heating_auto_dhw_temp() == 58 &&
                  shift_task_count() == 7 &&
                  shift_task_status(0) == SHIFT_TASK_OPEN &&
                  shift_task_status(1) == SHIFT_TASK_OPEN &&
                  shift_task_status(2) == SHIFT_TASK_OPEN &&
                  shift_task_status(3) == SHIFT_TASK_OPEN &&
                  shift_task_status(4) == SHIFT_TASK_OPEN &&
                  shift_task_status(5) == SHIFT_TASK_OPEN &&
                  shift_task_status(6) == SHIFT_TASK_OPEN &&
                  shift_task_title(6)[0] == 0 &&
                  shift_log_option_count(6) == 0 &&
                  shift_log_option_count(0) == 2 &&
                  shift_task_arrived(6) == 0 &&
                  shift_report_minute(6) == 0);

    /* Phone reports arrive during the shift and carry the resident's
       initial urgency (not the true severity of the fault). */
    shift_init();
    reports_ok = (shift_active_count() == 1 &&
                  shift_active_task(0) == 0 &&
                  shift_task_arrived(0) == 1 &&
                  shift_task_arrived(1) == 0 &&
                  shift_task_arrived(3) == 0 &&
                  shift_task_arrived(5) == 0 &&
                  shift_pending_report() == 0 &&
                  shift_task_urgency(0) == SHIFT_URG_NORMAL &&
                  shift_task_urgency(1) == SHIFT_URG_NORMAL &&
                  shift_task_urgency(2) == SHIFT_URG_NOW &&
                  shift_task_urgency(3) == SHIFT_URG_URGENT &&
                  shift_task_urgency(4) == SHIFT_URG_URGENT &&
                  shift_task_urgency(5) == SHIFT_URG_NOW &&
                  strcmp(shift_urgency_text(SHIFT_URG_NOW), "VALITON") == 0 &&
                  strcmp(shift_report_place(1), "ASUNTO 7") == 0 &&
                  strcmp(shift_report_place(3), "ASUNTO 5") == 0 &&
                  strcmp(shift_report_place(4), "ASUNTO 8") == 0 &&
                  strcmp(shift_report_place(5), "ASUNTO 3") == 0 &&
                  shift_report_line(2, 0)[0] != 0 &&
                  shift_urgency_color(SHIFT_URG_NOW) !=
                      shift_urgency_color(SHIFT_URG_NORMAL));
    shift_ack_report(0);
    reports_ok = reports_ok && shift_pending_report() == -1;
    shift_advance_minutes(9);
    reports_ok = reports_ok && shift_active_count() == 1;
    shift_advance_minutes(1);
    shift_report_time_text(1, clk);
    reports_ok = reports_ok && shift_active_count() == 2 &&
                 shift_active_task(1) == 1 &&
                 shift_pending_report() == 1 &&
                 strcmp(clk, "22:10") == 0;
    shift_ack_report(1);
    shift_advance_minutes(20);
    reports_ok = reports_ok && shift_active_count() == 3 &&
                 shift_active_task(2) == 2 &&
                 shift_pending_report() == 2 &&
                 shift_task_arrived(2) == 1;
    shift_ack_report(2);
    reports_ok = reports_ok && shift_pending_report() == -1;
    shift_advance_minutes(29);
    reports_ok = reports_ok && shift_active_count() == 3 &&
                 shift_task_arrived(3) == 0;
    shift_advance_minutes(1);
    shift_report_time_text(3, clk);
    reports_ok = reports_ok && shift_active_count() == 4 &&
                 shift_active_task(3) == 3 &&
                 shift_pending_report() == 3 &&
                 strcmp(clk, "23:00") == 0 &&
                 strcmp(shift_report_line(3, 0),
                        "KAIKKI PATTERIT OVAT KYLMIA.") == 0;
    shift_ack_report(3);
    reports_ok = reports_ok && shift_pending_report() == -1;
    reports_ok = reports_ok && shift_active_count() == 4 &&
                 shift_task_arrived(4) == 0 &&
                 shift_task_arrived(5) == 0;
    shift_advance_minutes(29);
    reports_ok = reports_ok && shift_active_count() == 4 &&
                 shift_task_arrived(4) == 0;
    shift_advance_minutes(1);
    shift_report_time_text(4, clk);
    reports_ok = reports_ok && shift_active_count() == 5 &&
                 shift_active_task(4) == 4 &&
                 shift_pending_report() == 4 &&
                 strcmp(clk, "23:30") == 0 &&
                 strcmp(shift_report_place(4), "ASUNTO 8") == 0 &&
                 shift_task_urgency(4) == SHIFT_URG_URGENT &&
                 strcmp(shift_report_line(4, 0),
                        "ULKONA ON KOVA PAKKANEN.") == 0;
    shift_ack_report(4);
    reports_ok = reports_ok && shift_pending_report() == -1;
    shift_advance_minutes(29);
    reports_ok = reports_ok && shift_active_count() == 5 &&
                 shift_task_arrived(5) == 0;
    shift_advance_minutes(1);
    shift_report_time_text(5, clk);
    reports_ok = reports_ok && shift_active_count() == 6 &&
                 shift_active_task(5) == 5 &&
                 shift_pending_report() == 5 &&
                 strcmp(clk, "00:00") == 0 &&
                 strcmp(shift_report_place(5), "ASUNTO 3") == 0 &&
                 shift_task_urgency(5) == SHIFT_URG_NOW &&
                 strcmp(shift_report_line(5, 0),
                        "SUIHKUSSA TULEE VAIN KYLMAA VETTA.") == 0;
    shift_ack_report(5);
    reports_ok = reports_ok && shift_pending_report() == -1;

    /* Noisy pump stops on its own at 02:00. The faulty supply sensor
       still shows 45 C. */
    shift_init();
    shift_advance_minutes(239);
    pump_again_run = heating_pump_running();
    shift_advance_minutes(1);
    pump_fail = (pump_again_run == 1 && heating_pump_running() == 0 &&
                 heating_supply_temp() == 22 &&
                 heating_auto_supply_temp() == 45 &&
                 heating_auto_pump_running() == 0);

    /* Pump panel restarts it; it stops again after 120 minutes. */
    shift_init();
    shift_advance_minutes(240);
    restart_label = world_object_action_label(world_object_at(17, 1));
    restart_text = world_do_action(world_object_at(17, 1));
    pump_restart_ok = (restart_label != 0 && restart_text[0] != 0 &&
                       heating_pump_running() == 1 &&
                       heating_pump_noise() == 1 &&
                       shift_minutes_elapsed() == 245);
    shift_advance_minutes(119);
    pump_again_run = heating_pump_running();
    shift_advance_minutes(1);
    pump_again_stop = (pump_again_run == 1 &&
                       heating_pump_running() == 0);
    shift_advance_minutes(115);
    shift_clock_text(clk);
    over_ok = (shift_is_over() == 1 && shift_minutes_left() == 0 &&
               strcmp(clk, "06:00") == 0);

    /* Log entries cost time and change the task status. */
    shift_init();
    log_opts_ok = (shift_log_option_count(1) == 2 &&
                   shift_log_option_minutes(1, 0) == 1 &&
                   shift_log_option_minutes(1, 1) == 3 &&
                   shift_log_option_good(1, 0) == 0 &&
                   shift_log_option_good(1, 1) == 1 &&
                   shift_log_option_count(3) == 2 &&
                   shift_log_option_minutes(3, 0) == 1 &&
                   shift_log_option_minutes(3, 1) == 3 &&
                   shift_log_option_good(3, 0) == 0 &&
                   shift_log_option_good(3, 1) == 1 &&
                   shift_log_option_text(3, 0)[0] != 0 &&
                   shift_log_option_text(3, 1)[0] != 0);
    shift_log_task(1, 1);
    log_minutes = shift_minutes_elapsed();
    log_ok = (log_minutes == 3 &&
              shift_task_status(1) == SHIFT_TASK_HANDED &&
              shift_task_logged(1) == 1);
    map_set_room(ROOM_APT12);
    world_do_action(world_object_at(2, 1));
    map_set_room(ROOM_HEAT);
    shift_log_task(2, 0);
    log2_ok = (shift_task_status(0) == SHIFT_TASK_DONE &&
               shift_task_status(2) == SHIFT_TASK_LOGGED &&
               shift_minutes_elapsed() == 9 &&
               shift_note_count() == 9);

    /* Professionals: price with and without fault isolation. */
    shift_init();
    shift_advance_minutes(10);       /* task 2 report has arrived */
    shift_ack_report(0);
    shift_ack_report(1);
    pro_price_ok = (shift_pro_base_price(1) == 190 &&
                    shift_pro_price_now(1) == 240 &&
                    shift_pro_price_now(2) == 300 &&
                    shift_pro_base_price(3) == 160 &&
                    shift_pro_price_now(3) == 210 &&
                    strcmp(shift_pro_name(3), "AUTOMAATIOASENTAJA") == 0 &&
                    shift_pro_work_minutes(3) == 60 &&
                    shift_pro_base_price(4) == 140 &&
                    shift_pro_price_now(4) == 190 &&
                    shift_pro_work_minutes(4) == 60 &&
                    strcmp(shift_pro_name(4), "AUTOMAATIOASENTAJA") == 0 &&
                    shift_pro_base_price(5) == 110 &&
                    shift_pro_price_now(5) == 160 &&
                    shift_pro_work_minutes(5) == 45 &&
                    strcmp(shift_pro_name(5), "AUTOMAATIOASENTAJA") == 0 &&
                    shift_pro_has_good_log(1) == 0 &&
                    shift_budget_start() == 1000 &&
                    shift_budget_left() == 1000 &&
                    shift_budget_spent() == 0 &&
                    shift_order_state(1) == SHIFT_ORDER_NONE &&
                    shift_order_can_order(0) == 1 &&
                    shift_order_can_order(2) == 0 &&
                    shift_order_can_order(3) == 0 &&
                    shift_order_can_order(4) == 0 &&
                    shift_order_can_order(5) == 0);

    /* Ordering: budget is charged, task is TILATTU, cannot cancel after
       arrival, and the pressure is repaired when the work is done. */
    shift_init();
    shift_advance_minutes(10);
    shift_ack_report(0);
    shift_ack_report(1);
    shift_log_task(1, 1);            /* proper handover log */
    pro_price_ok = pro_price_ok &&
                   shift_pro_has_good_log(1) == 1 &&
                   shift_pro_price_now(1) == 190;
    pro_order_ok = (shift_order_do(1) == 1 &&
                    shift_order_price(1) == 190 &&
                    shift_budget_spent() == 190 &&
                    shift_budget_left() == 810 &&
                    shift_order_state(1) == SHIFT_ORDER_ACTIVE &&
                    shift_task_status(1) == SHIFT_TASK_ORDERED &&
                    shift_order_can_order(1) == 0 &&
                    shift_order_can_cancel(1) == 1 &&
                    shift_order_do(1) == 0 &&
                    shift_order_finish_minute(1) == 13 + 60 + 120);
    shift_advance_minutes(59);
    pro_cancel_ok = (shift_order_arrived(1) == 0 &&
                     heating_pressure_dbar() == 7 &&
                     shift_order_can_cancel(1) == 1);
    shift_advance_minutes(1);
    pro_cancel_ok = pro_cancel_ok && shift_order_arrived(1) == 1 &&
                    shift_order_can_cancel(1) == 0 &&
                    shift_order_cancel(1) == 0 &&
                    shift_budget_spent() == 190;
    shift_advance_minutes(119);
    pro_done_ok = (shift_order_state(1) == SHIFT_ORDER_ACTIVE &&
                   heating_pressure_dbar() == 7);
    shift_advance_minutes(1);
    pro_done_ok = pro_done_ok &&
                  shift_order_state(1) == SHIFT_ORDER_DONE &&
                  heating_pressure_dbar() == 14 &&
                  heating_auto_pressure_alarm() == 0 &&
                  heating_supply_sensor_fault() == 1 &&
                  heating_outdoor_sensor_fault() == 1 &&
                  heating_dhw_sensor_fault() == 1 &&
                  heating_auto_supply_target() == 30 &&
                  heating_auto_supply_temp() == 45 &&
                  heating_supply_temp() == 22 &&
                  heating_dhw_temp() == 22 &&
                  shift_task_status(1) == SHIFT_TASK_PRO &&
                  shift_pending_pro_event() == 1 &&
                  shift_pro_event_line(1, 0)[0] != 0;
    shift_ack_pro_event(1);
    pro_done_ok = pro_done_ok && shift_pending_pro_event() == -1;

    /* Cancel before arrival refunds the budget. */
    shift_init();
    shift_advance_minutes(10);
    shift_ack_report(0);
    shift_ack_report(1);
    pro_cancel_ok = pro_cancel_ok && shift_order_do(1) == 1;
    shift_advance_minutes(30);
    pro_cancel_ok = pro_cancel_ok && shift_order_cancel(1) == 1 &&
                    shift_budget_spent() == 0 &&
                    shift_budget_left() == 1000 &&
                    shift_order_state(1) == SHIFT_ORDER_NONE &&
                    shift_task_status(1) == SHIFT_TASK_OPEN &&
                    shift_order_do(1) == 1 &&
                    shift_budget_spent() == 240;

    /* Budget limit: without fault isolation the six orders cost
       200 + 240 + 300 + 210 + 190 + 160 = 1300 EUR, more than the
       1000 EUR budget. After the first four orders 50 EUR is left. */
    shift_init();
    shift_advance_minutes(120);
    pro_budget_ok = (shift_order_do(0) == 1 &&
                     shift_order_price(0) == 200 &&
                     shift_order_do(1) == 1 &&
                     shift_order_price(1) == 240 &&
                     shift_order_do(2) == 1 &&
                     shift_order_price(2) == 300 &&
                     shift_order_do(3) == 1 &&
                     shift_order_price(3) == 210 &&
                     shift_budget_spent() == 950 &&
                     shift_budget_left() == 50 &&
                     shift_order_can_order(4) == 0 &&
                     shift_order_can_order(5) == 0 &&
                     shift_order_do(4) == 0 &&
                     shift_order_do(5) == 0 &&
                     shift_budget_spent() == 950);

    /* Professional repairs the pump: noise stops, pump keeps running
       past 02:00 and does not stop again. */
    shift_init();
    shift_advance_minutes(30);
    shift_ack_report(0);
    shift_ack_report(1);
    shift_ack_report(2);
    shift_log_task(2, 1);            /* elapsed 33, good log */
    pro_pump_ok = (shift_pro_price_now(2) == 250 &&
                   shift_order_do(2) == 1 &&
                   shift_order_price(2) == 250 &&
                   shift_order_finish_minute(2) == 33 + 60 + 150);
    shift_advance_minutes(209);      /* elapsed 242, before finish */
    pro_pump_ok = pro_pump_ok && shift_order_state(2) == SHIFT_ORDER_ACTIVE;
    shift_advance_minutes(1);        /* elapsed 243, 02:03 */
    /* The pump is repaired, but the supply sensor is still faulty, so
       the automation keeps the valve closed and supply is 22 C. */
    pro_pump_ok = pro_pump_ok && shift_order_state(2) == SHIFT_ORDER_DONE &&
                  heating_pump_noise() == 0 &&
                  heating_pump_running() == 1 &&
                  heating_supply_temp() == 22 &&
                  heating_auto_supply_temp() == 45 &&
                  shift_task_status(2) == SHIFT_TASK_PRO;
    shift_advance_minutes(60);
    pro_pump_ok = pro_pump_ok && heating_pump_running() == 1 &&
                  shift_order_state(2) == SHIFT_ORDER_DONE;

    /* Professional repairs the radiator in apartment 12. */
    shift_init();
    pro_rad_ok = (shift_order_do(0) == 1 &&
                  shift_order_price(0) == 200 &&
                  !heating_radiator_heats());
    shift_advance_minutes(60);
    pro_rad_ok = pro_rad_ok && !heating_radiator_heats() &&
                 shift_task_status(0) == SHIFT_TASK_ORDERED;
    shift_advance_minutes(60);
    pro_rad_ok = pro_rad_ok && heating_radiator_heats() &&
                 shift_task_status(0) == SHIFT_TASK_PRO &&
                 shift_order_state(0) == SHIFT_ORDER_DONE &&
                 shift_order_can_order(0) == 0;

    /* Summary notes mention an unfinished order and the costs. */
    shift_init();
    shift_advance_minutes(30);
    shift_log_task(2, 1);
    shift_order_do(2);
    pro_note_ok = 0;
    for (i = 0; i < shift_note_count(); ++i) {
        if (strstr(shift_note_text(i), "ASENTAJA TILATTU") != 0 &&
            shift_task_status(2) == SHIFT_TASK_ORDERED)
            pro_note_ok = 1;
    }
    for (i = 0; i < shift_note_count(); ++i) {
        if (strstr(shift_note_text(i), "250 EUR") != 0)
            pro_note_ok = pro_note_ok + 1;
    }
    pro_note_ok = (pro_note_ok == 2 && shift_note_count() == 12);

    /* Task 4: supply temperature sensor fault. The report arrives at
       23:00, a proper handover log keeps the base price, and the
       ordered AUTOMAATIOASENTAJA replaces the sensor. */
    shift_init();
    shift_advance_minutes(60);
    shift_ack_report(0);
    shift_ack_report(1);
    shift_ack_report(2);
    shift_ack_report(3);
    sensor_note = 0;
    for (i = 0; i < shift_note_count(); ++i)
        if (strstr(shift_note_text(i), "MENOVEDEN LAMPOTILA-ANTURI") != 0)
            sensor_note = 1;
    task4_ok = (shift_task_count() == 7 &&
                shift_active_count() == 4 &&
                strcmp(shift_task_title(3),
                       "4. PATTERIT OVAT KYLMIA (ASUNTO 5)") == 0 &&
                heating_supply_sensor_fault() == 1 &&
                heating_auto_supply_temp() == 45 &&
                heating_supply_temp() == 22 &&
                shift_task_status(3) == SHIFT_TASK_OPEN &&
                shift_pro_base_price(3) == 160 &&
                shift_pro_price_now(3) == 210 &&
                shift_pro_work_minutes(3) == 60 &&
                strcmp(shift_pro_name(3), "AUTOMAATIOASENTAJA") == 0 &&
                sensor_note == 1);
    shift_log_task(3, 0);
    task4_ok = task4_ok &&
               shift_task_status(3) == SHIFT_TASK_LOGGED &&
               shift_log_option_good(3, 0) == 0 &&
               shift_log_option_good(3, 1) == 1;
    shift_log_task(3, 1);
    task4_ok = task4_ok &&
               shift_task_status(3) == SHIFT_TASK_HANDED &&
               shift_pro_has_good_log(3) == 1 &&
               shift_pro_price_now(3) == 160 &&
               shift_order_do(3) == 1 &&
               shift_order_price(3) == 160 &&
               shift_budget_spent() == 160 &&
               shift_budget_left() == 840 &&
               shift_task_status(3) == SHIFT_TASK_ORDERED &&
               heating_supply_sensor_fault() == 1;
    shift_advance_minutes(120);
    sensor_note = 0;
    for (i = 0; i < shift_note_count(); ++i)
        if (strstr(shift_note_text(i), "MENOVEDEN LAMPOTILA-ANTURI") != 0)
            sensor_note = 1;
    task4_ok = task4_ok &&
               shift_order_state(3) == SHIFT_ORDER_DONE &&
               shift_task_status(3) == SHIFT_TASK_PRO &&
               heating_supply_sensor_fault() == 0 &&
               heating_outdoor_sensor_fault() == 1 &&
               heating_auto_supply_target() == 30 &&
               heating_auto_supply_temp() == 26 &&
               heating_supply_temp() == 26 &&
               heating_valve_position() == 24 &&
               heating_return_temp() == 24 &&
               sensor_note == 0 &&
               shift_pending_pro_event() == 3 &&
               strcmp(shift_pro_event_line(3, 0),
                      "MENOVEDEN LAMPOTILA-ANTURI VAIHDETTU.") == 0;
    shift_ack_pro_event(3);
    task4_ok = task4_ok && shift_pending_pro_event() == -1;

    /* Outdoor temperature sensor fault: the sensor is stuck at +10 C.
       The automation lowers the heating curve target to 30 C, so the
       true supply is only 30 C and the radiators stay lukewarm. */
    heating_init();
    heating_set_outdoor_sensor_fault(1);
    sensor2_ok = (heating_outdoor_sensor_fault() == 1 &&
                  heating_outdoor_temp() == -5 &&
                  heating_auto_outdoor_temp() == 10 &&
                  heating_auto_supply_target() == 30 &&
                  heating_supply_temp() == 30 &&
                  heating_return_temp() == 26 &&
                  heating_valve_position() == 15 &&
                  heating_auto_valve_position() == 15 &&
                  heating_auto_supply_temp() == 30 &&
                  heating_energy_power_kw() == 50 &&
                  heating_primary_flow_dl_h() == 11 &&
                  heating_pump_temp() == 26 &&
                  strcmp(world_measure_pipes(),
                         "MITTAUS: MENOVESI 30 C PALUUVESI 26 C") == 0);
    heating_open_radiator_valve();
    sensor2_ok = sensor2_ok && heating_radiator_temp() == 28;
    heating_set_outdoor_sensor_fault(0);
    sensor2_ok = sensor2_ok &&
                 heating_outdoor_sensor_fault() == 0 &&
                 heating_auto_outdoor_temp() == -5 &&
                 heating_auto_supply_target() == 42 &&
                 heating_supply_temp() == 42 &&
                 heating_valve_position() == 9;

    /* Outdoor sensor fault together with low pressure: the automation
       raises the valve to 24 %, but pressure still limits the transfer
       to 60 % (supply 26 C, return 24 C, power 30 kW). */
    heating_init();
    heating_set_pressure_fault(1);
    heating_set_outdoor_sensor_fault(1);
    sensor2_ok = sensor2_ok &&
                 heating_auto_supply_target() == 30 &&
                 heating_supply_temp() == 26 &&
                 heating_return_temp() == 24 &&
                 heating_valve_position() == 24 &&
                 heating_energy_power_kw() == 30 &&
                 heating_primary_flow_dl_h() == 6 &&
                 strcmp(world_measure_pipes(),
                        "MITTAUS: MENOVESI 26 C PALUUVESI 24 C") == 0;
    heating_set_supply_sensor_fault(1);
    sensor2_ok = sensor2_ok &&
                 heating_auto_supply_target() == 30 &&
                 heating_auto_supply_temp() == 45 &&
                 heating_supply_temp() == 22 &&
                 heating_valve_position() == 0;
    heating_init();

    /* Domestic hot water sensor fault: the automation sees the target
       58 C and closes the hot water valve; the real water is 22 C. */
    heating_set_dhw_sensor_fault(1);
    sensor2_ok = sensor2_ok &&
                 heating_dhw_sensor_fault() == 1 &&
                 heating_dhw_temp() == 22 &&
                 heating_dhw_target_temp() == 58 &&
                 heating_auto_dhw_temp() == 58 &&
                 heating_auto_supply_target() == 42 &&
                 heating_supply_temp() == 42;
    heating_set_dhw_sensor_fault(0);
    sensor2_ok = sensor2_ok &&
                 heating_dhw_sensor_fault() == 0 &&
                 heating_dhw_temp() == 58 &&
                 heating_auto_dhw_temp() == 58;
    heating_init();

    /* Tasks 5 and 6: outdoor sensor and domestic hot water sensor.
       Their reports arrive at 23:30 and 00:00. */
    shift_init();
    shift_advance_minutes(90);
    for (i = 0; i <= 4; ++i)
        shift_ack_report(i);
    sensor_note = 0;
    for (i = 0; i < shift_note_count(); ++i) {
        if (strcmp(shift_note_text(i),
                   "ULKOLAMPOTILA-ANTURI NAYTTAA VIRHEELLISESTI.") == 0)
            sensor_note = sensor_note + 1;
        if (strcmp(shift_note_text(i),
                   "KAYTTOVEDEN LAMPOTILA-ANTURI NAYTTAA VIRHEELLISESTI.") == 0)
            sensor_note = sensor_note + 1;
    }
    task56_ok = (shift_active_count() == 5 &&
                 shift_task_arrived(4) == 1 &&
                 shift_task_arrived(5) == 0 &&
                 shift_pending_report() == -1 &&
                 sensor_note == 2 &&
                 strcmp(shift_task_title(4),
                        "5. PATTERIT OVAT HAALEITA (ASUNTO 8)") == 0 &&
                 strcmp(shift_task_title(5),
                        "6. LAMMIN VESI ON KYLMAA (ASUNTO 3)") == 0 &&
                 strcmp(shift_report_place(4), "ASUNTO 8") == 0 &&
                 strcmp(shift_report_place(5), "ASUNTO 3") == 0 &&
                 strcmp(shift_report_line(4, 0),
                        "ULKONA ON KOVA PAKKANEN.") == 0 &&
                 strcmp(shift_report_line(5, 0),
                        "SUIHKUSSA TULEE VAIN KYLMAA VETTA.") == 0 &&
                 shift_task_urgency(4) == SHIFT_URG_URGENT &&
                 shift_task_urgency(5) == SHIFT_URG_NOW &&
                 heating_outdoor_sensor_fault() == 1 &&
                 heating_dhw_sensor_fault() == 1 &&
                 heating_dhw_temp() == 22 &&
                 heating_auto_dhw_temp() == 58 &&
                 shift_pro_base_price(4) == 140 &&
                 shift_pro_price_now(4) == 190 &&
                 shift_pro_work_minutes(4) == 60 &&
                 strcmp(shift_pro_name(4), "AUTOMAATIOASENTAJA") == 0 &&
                 shift_pro_base_price(5) == 110 &&
                 shift_pro_price_now(5) == 160 &&
                 shift_pro_work_minutes(5) == 45 &&
                 strcmp(shift_pro_name(5), "AUTOMAATIOASENTAJA") == 0 &&
                 shift_order_can_order(4) == 1 &&
                 shift_order_can_order(5) == 0 &&
                 strcmp(shift_log_option_text(4, 0),
                        "ULKOLAMPOTILA-ANTURI NAYTTAA +10 C.") == 0 &&
                 strcmp(shift_log_option_text(4, 1),
                        "ULKOLAMPO +10 C, PATTERIT HAALEITA. ULKOLAMPOTILA-ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA.") == 0 &&
                 strcmp(shift_log_option_text(5, 0),
                        "LAMMIN KAYTTOVESI ON KYLMAA.") == 0 &&
                 strcmp(shift_log_option_text(5, 1),
                        "KAYTTOVESI 22 C, AUTOMAATIO 58 C. ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA.") == 0);
    shift_log_task(4, 0);
    task56_ok = task56_ok &&
                shift_task_status(4) == SHIFT_TASK_LOGGED &&
                shift_log_option_good(4, 0) == 0 &&
                shift_log_option_good(4, 1) == 1 &&
                shift_minutes_elapsed() == 91;
    shift_log_task(4, 1);
    task56_ok = task56_ok &&
                shift_task_status(4) == SHIFT_TASK_HANDED &&
                shift_pro_has_good_log(4) == 1 &&
                shift_pro_price_now(4) == 140 &&
                shift_minutes_elapsed() == 94;
    order_try = shift_order_do(5);
    task56_ok = task56_ok && order_try == 0;
    order_try = shift_order_do(4);
    task56_ok = task56_ok && order_try == 1 &&
                shift_order_price(4) == 140 &&
                shift_budget_spent() == 140 &&
                shift_budget_left() == 860 &&
                shift_task_status(4) == SHIFT_TASK_ORDERED &&
                shift_order_finish_minute(4) == 94 + 60 + 60 &&
                heating_outdoor_sensor_fault() == 1;
    shift_advance_minutes(119);
    task56_ok = task56_ok &&
                shift_order_state(4) == SHIFT_ORDER_ACTIVE &&
                heating_outdoor_sensor_fault() == 1 &&
                shift_task_arrived(5) == 1 &&
                shift_pending_report() == 5;
    shift_advance_minutes(1);
    task56_ok = task56_ok &&
                shift_order_state(4) == SHIFT_ORDER_DONE &&
                shift_task_status(4) == SHIFT_TASK_PRO &&
                heating_outdoor_sensor_fault() == 0 &&
                heating_auto_outdoor_temp() == -5 &&
                heating_auto_supply_target() == 42 &&
                heating_auto_supply_temp() == 45 &&
                heating_supply_temp() == 22 &&
                shift_pending_pro_event() == 4 &&
                strcmp(shift_pro_event_line(4, 0),
                       "ULKOLAMPOTILA-ANTURI VAIHDETTU.") == 0 &&
                strcmp(shift_pro_event_line(4, 1),
                       "SAATOKAYRA TOIMII JALLEEN.") == 0;
    shift_ack_pro_event(4);
    shift_ack_report(5);
    task56_ok = task56_ok &&
                shift_pending_pro_event() == -1 &&
                shift_pending_report() == -1;
    shift_log_task(5, 0);
    task56_ok = task56_ok &&
                shift_task_status(5) == SHIFT_TASK_LOGGED &&
                shift_log_option_good(5, 0) == 0 &&
                shift_minutes_elapsed() == 215;
    shift_log_task(5, 1);
    task56_ok = task56_ok &&
                shift_minutes_elapsed() == 218 &&
                shift_pro_price_now(5) == 110;
    order_try = shift_order_do(5);
    task56_ok = task56_ok && order_try == 1 &&
                shift_order_price(5) == 110 &&
                shift_budget_spent() == 250 &&
                shift_budget_left() == 750 &&
                shift_task_status(5) == SHIFT_TASK_ORDERED &&
                shift_order_finish_minute(5) == 218 + 60 + 45 &&
                heating_dhw_sensor_fault() == 1 &&
                heating_dhw_temp() == 22;
    shift_advance_minutes(104);
    task56_ok = task56_ok &&
                shift_order_state(5) == SHIFT_ORDER_ACTIVE &&
                heating_dhw_sensor_fault() == 1;
    shift_advance_minutes(1);
    task56_ok = task56_ok &&
                shift_order_state(5) == SHIFT_ORDER_DONE &&
                shift_task_status(5) == SHIFT_TASK_PRO &&
                heating_dhw_sensor_fault() == 0 &&
                heating_dhw_temp() == 58 &&
                heating_auto_dhw_temp() == 58 &&
                shift_pending_pro_event() == 5 &&
                strcmp(shift_pro_event_line(5, 0),
                       "KAYTTOVEDEN LAMPOTILA-ANTURI VAIHDETTU.") == 0 &&
                strcmp(shift_pro_event_line(5, 1),
                       "LAMMINVESI LAMPENEE.") == 0;
    shift_ack_pro_event(5);
    task56_ok = task56_ok && shift_pending_pro_event() == -1;

    /* All six tasks ordered with proper handover logs cost exactly
       the 1000 EUR maintenance budget: 150+190+250+160+140+110. */
    shift_init();
    shift_advance_minutes(120);
    for (i = 0; i < 6; ++i) {
        shift_ack_report(i);
        shift_log_task(i, 1);
    }
    task56_ok = task56_ok &&
                shift_minutes_elapsed() == 120 + 18 &&
                shift_budget_left() == 1000;
    for (i = 0; i < 6; ++i) {
        order_try = shift_order_do(i);
        if (order_try != 1)
            task56_ok = 0;
    }
    task56_ok = task56_ok &&
                shift_budget_spent() == 1000 &&
                shift_budget_left() == 0 &&
                shift_order_price(0) == 150 &&
                shift_order_price(1) == 190 &&
                shift_order_price(2) == 250 &&
                shift_order_price(3) == 160 &&
                shift_order_price(4) == 140 &&
                shift_order_price(5) == 110;
    shift_init();

    /* 0.16.0: save and load. Tests use HUOLTO.TST and delete it. */
    save_ok = 1;
    save_set_file("HUOLTO.TST");
    save_clear();
    save_ok = save_ok && save_valid() == 0;

    /* Partial state: time, fixed radiator, thermometer, log entry,
       two orders, budget and a room change. */
    shift_init();
    heating_init();
    iv_init();
    audio_set_muted(0);
    world_reset();
    map_reset_visited();
    map_set_room(ROOM_HEAT);
    map_visit_room(ROOM_HEAT);
    player_init(2, 2);
    player_set_dir(DIR_DOWN);
    save_ok = save_ok && world_use_object(world_object_at(4, 10)) == 1;
    shift_advance_minutes(47);
    shift_ack_report(0);
    shift_ack_report(1);
    shift_ack_report(2);
    heating_open_radiator_valve();
    shift_log_task(1, 1);
    order_try = shift_order_do(1);
    save_ok = save_ok && order_try == 1;
    order_try = shift_order_do(2);
    save_ok = save_ok && order_try == 1;
    heating_set_pump_stopped(0);
    heating_set_pump_noise(1);
    heating_set_pressure_fault(1);
    heating_set_valve_stuck(0);
    heating_set_supply_sensor_fault(1);
    heating_set_return_sensor_fault(1);
    heating_set_outdoor_sensor_mode(1);
    heating_set_dhw_sensor_mode(2);
    heating_set_radiator_valve_open(1);
    map_set_room(ROOM_APT12);
    map_visit_room(ROOM_APT12);
    player_init(9, 10);
    player_set_dir(DIR_UP);
    shift_toggle_time_fast();

    shift_get_state(&exp_ss);
    heating_get_state(&exp_hs);
    world_get_state(&exp_ws);
    exp_room = map_room();
    exp_x = player_x();
    exp_y = player_y();
    exp_dir = player_dir();
    save_ok = save_ok && exp_ss.elapsed_min == 50 &&
              exp_ss.budget_left == 510 && exp_ss.budget_spent == 490;
    save_ok = save_ok && save_game() == 1 && save_valid() == 1;
    save_ok = save_ok && test_file_has("HUOLTO-SAVE 6\n") &&
              test_file_has("BUDGET_LEFT 510\n") &&
              test_file_has("BUDGET_SPENT 490\n") &&
              test_file_has("BESTNIGHT 0\n") &&
              test_file_has("DIFFICULTY 1\n") &&
              test_file_has("STARTNIGHT 1\n") &&
              test_file_has("SEED 0\n") &&
              test_file_has("DEFS 0 1 2 3 4 5 -1\n") &&
              test_file_has("TASK 1 1 1 1 110 230 190 0 0\n") &&
              test_file_has("TASK 2 -1 1 1 110 260 300 0 0\n") &&
              test_file_has("TASK 6 -1 0 0 -1 -1 0 0 0\n") &&
              test_file_has("WORSE 0 0 0 0 0 0 0\n") &&
              test_file_has("REPORT 0 10 30 60 90 120 0\n") &&
              test_file_has("CONSEQ 0 0 0 0 0 0 0\n") &&
              test_file_has("HEAT 0 1 1 0 1 1 1 2 1 0 0 0 0 0 0 0 0 0 0\n") &&
              test_file_has("AUDIO 0 1\n") &&
              test_file_has("WORLD 1 1 0 0 0 0\n") &&
              test_file_has("IV 0 0 0 0 0\n") &&
              test_file_has("PLAYER 18 292 324 0\n") &&
              test_file_has("VISITED 1310720\n") &&
              test_file_has("\nEND\n");

    /* Reset everything, then load the saved state back. */
    shift_init();
    heating_init();
    iv_init();
    audio_set_muted(1);
    world_reset();
    map_set_room(ROOM_HEAT);
    player_init(2, 2);
    player_set_dir(DIR_DOWN);
    save_ok = save_ok && world_has_thermometer() == 0 &&
              shift_minutes_elapsed() == 0 &&
              heating_return_sensor_fault() == 0;
    save_ok = save_ok && save_load() == 1;
    shift_get_state(&got_ss);
    heating_get_state(&got_hs);
    world_get_state(&got_ws);
    save_ok = save_ok && shift_states_equal(&exp_ss, &got_ss) &&
              heating_states_equal(&exp_hs, &got_hs) &&
              world_states_equal(&exp_ws, &got_ws) &&
              map_room() == exp_room && player_x() == exp_x &&
              player_y() == exp_y && player_dir() == exp_dir &&
              shift_time_fast() == 0 && save_error_text()[0] == 0;
    save_ok = save_ok && heating_dhw_temp() == 75 &&
              heating_auto_dhw_temp() == 22 &&
              heating_auto_return_temp() == 45 &&
              heating_auto_outdoor_temp() == 10 &&
              audio_is_muted() == 0 && iv_filter_clogged() == 0 &&
              world_has_thermometer() == 1 && save_valid() == 1 &&
              map_visited_count() == 2 && map_room_visited(ROOM_HEAT) == 1 &&
              map_room_visited(ROOM_APT12) == 1 &&
              map_room_visited(ROOM_VENT) == 0 &&
              map_visited_mask() == 1310720UL;

    /* Missing save file: load fails and state stays as it was. */
    save_clear();
    save_ok = save_ok && save_valid() == 0;
    save_ok = save_ok && save_load() == 0 &&
              strcmp(save_error_text(), "TALLENNUS EI KELPAA.") == 0 &&
              shift_minutes_elapsed() == 50 && map_room() == ROOM_APT12 &&
              player_x() == exp_x && player_y() == exp_y &&
              player_dir() == exp_dir && world_has_thermometer() == 1;

    /* New sensor modes: outdoor -25 C, return sensor stuck and hot
       water sensor showing 75 C. */
    heating_init();
    heating_set_outdoor_sensor_mode(2);
    save_ok = save_ok && heating_auto_outdoor_temp() == -25 &&
              heating_auto_supply_target() == 58 &&
              heating_supply_temp() == 58 && heating_return_temp() == 54 &&
              heating_valve_position() == 9;
    heating_init();
    heating_set_return_sensor_fault(1);
    save_ok = save_ok && heating_return_sensor_fault() == 1 &&
              heating_auto_return_temp() == 45 &&
              heating_auto_supply_target() == 35 &&
              heating_supply_temp() == 35 && heating_return_temp() == 31 &&
              heating_valve_position() == 15;
    heating_init();
    heating_set_dhw_sensor_mode(2);
    save_ok = save_ok && heating_dhw_temp() == 75 &&
              heating_auto_dhw_temp() == 22 &&
              heating_dhw_target_temp() == 58 &&
              heating_dhw_sensor_mode() == 2;
    heating_init();

    /* Corrupted save files are rejected and leave the current state
       untouched. Start from a simple state and rewrite the valid save
       before each corruption. */
    shift_init();
    world_reset();
    map_reset_visited();
    map_set_room(ROOM_HEAT);
    map_visit_room(ROOM_HEAT);
    player_init(2, 2);
    player_set_dir(DIR_UP);
    shift_advance_minutes(12);
    save_ok = save_ok && save_game() == 1;

    save_ok = save_ok && save_game() == 1 &&
              test_file_replace("HUOLTO-SAVE 6", "HUOLTO-SAVE 9") &&
              save_valid() == 0 && save_load() == 0 &&
              strcmp(save_error_text(), "TALLENNUS EI KELPAA.") == 0;
    save_ok = save_ok && shift_minutes_elapsed() == 12 &&
              map_room() == ROOM_HEAT && player_x() == 68 &&
              player_y() == 68;

    save_ok = save_ok && save_game() == 1 &&
              test_file_replace("NIGHT 1", "HOUR 1") &&
              save_valid() == 0 && save_load() == 0 &&
              shift_minutes_elapsed() == 12;

    save_ok = save_ok && save_game() == 1 &&
              test_file_replace("\nEND\n", "\n") &&
              save_valid() == 0 && save_load() == 0 &&
              shift_minutes_elapsed() == 12;

    save_ok = save_ok && save_game() == 1 &&
              test_file_replace("PUMP_STOP 240", "PUMP_STOP 40000") &&
              save_valid() == 0 && save_load() == 0 &&
              shift_minutes_elapsed() == 12;

    save_ok = save_ok && save_game() == 1 &&
              test_file_replace("DEFS 0 1 2 3 4 5 -1\n", "") &&
              save_valid() == 0 && save_load() == 0 &&
              shift_minutes_elapsed() == 12;

    save_ok = save_ok && save_game() == 1 &&
              test_file_replace("DEFS 0 1 2 3 4 5 -1",
                                "DEFS 0 1 2 3 4 5 36") &&
              save_valid() == 0 && save_load() == 0 &&
              shift_minutes_elapsed() == 12;

    /* Version 4: bad return sensor mode, bad pressure sensor mode,
       bad IV sensor flag and a bad visited mask are rejected. */
    save_ok = save_ok && save_game() == 1 &&
              test_file_replace("HEAT 0 1 1 0 1 0 1 1 0 0 0 0 0 0 0 0 0 0 0",
                                "HEAT 0 1 1 0 1 4 1 1 0 0 0 0 0 0 0 0 0 0 0") &&
              save_valid() == 0 && save_load() == 0 &&
              shift_minutes_elapsed() == 12;
    save_ok = save_ok && save_game() == 1 &&
              test_file_replace("HEAT 0 1 1 0 1 0 1 1 0 0 0 0 0 0 0 0 0 0 0",
                                "HEAT 0 1 1 0 1 0 1 1 0 0 3 0 0 0 0 0 0 0 0") &&
              save_valid() == 0 && save_load() == 0 &&
              shift_minutes_elapsed() == 12;
    save_ok = save_ok && save_game() == 1 &&
              test_file_replace("IV 0 0 0 0 0\n", "IV 0 0 0 0 2\n") &&
              save_valid() == 0 && save_load() == 0 &&
              shift_minutes_elapsed() == 12;
    save_ok = save_ok && save_game() == 1 &&
              test_file_replace("VISITED 1048576\n", "VISITED 16777216\n") &&
              save_valid() == 0 && save_load() == 0 &&
              shift_minutes_elapsed() == 12;
    save_ok = save_ok && save_game() == 1 &&
              test_file_replace("VISITED 1048576\n", "") &&
              save_valid() == 0 && save_load() == 0 &&
              shift_minutes_elapsed() == 12;

    save_ok = save_ok && save_game() == 1 &&
              test_file_replace("DEFS 0 1 2 3 4 5 -1",
                                "DEFS 0 1 2 3 4 5 4") &&
              save_valid() == 0 && save_load() == 0 &&
              shift_minutes_elapsed() == 12;

    save_ok = save_ok && save_game() == 1 &&
              test_file_replace("HEAT 0 1 1 0 1 0 1 1 0 0 0 0 0 0 0 0 0 0 0",
                                "HEAT 0 1 1 0 1 0 3 1 0 0 0 0 0 0 0 0 0 0 0") &&
              save_valid() == 0 && save_load() == 0 &&
              shift_minutes_elapsed() == 12 && map_room() == ROOM_HEAT &&
              player_x() == 68 && player_y() == 68 && player_dir() == DIR_UP;

    /* Write error: an invalid path fails and leaves the valid save
       file untouched. */
    save_ok = save_ok && save_game() == 1 && save_valid() == 1;
    save_set_file("EI_OLE\\HUOLTO.SAV");
    save_ok = save_ok && save_game() == 0 &&
              strcmp(save_error_text(), "TALLENNUS EPAONNISTUI.") == 0;
    save_set_file("HUOLTO.TST");
    save_ok = save_ok && save_valid() == 1 && save_load() == 1 &&
              shift_minutes_elapsed() == 12 && map_room() == ROOM_HEAT &&
              player_x() == 68 && player_y() == 68 &&
              player_dir() == DIR_UP;
    save_clear();
    save_ok = save_ok && save_valid() == 0;
    save_set_slot_base("HUOLTO");

    /* 0.17.0: multi-night campaign. Tests use HUOLTO.TST. */
    nights_ok = 1;
    save_set_file("HUOLTO.TST");
    save_clear();

    /* Night end: an unfinished order completes during the day, totals
       are collected once, and unfinished tasks carry over. */
    shift_init();
    shift_advance_minutes(120);
    for (i = 0; i < 6; ++i)
        shift_ack_report(i);
    shift_log_task(1, 1);          /* HANDED, carries over */
    shift_log_task(2, 0);          /* LOGGED, pump fault carries over */
    shift_log_task(5, 1);
    order_try = shift_order_do(5); /* completes at 127 + 105 = 232 */
    nights_ok = nights_ok && order_try == 1 &&
                shift_budget_spent() == 110 && shift_budget_left() == 890;
    shift_advance_minutes(273);    /* elapsed 400; pump stopped at 240 */
    nights_ok = nights_ok && heating_pump_running() == 0 &&
                shift_order_state(5) == SHIFT_ORDER_DONE &&
                heating_dhw_sensor_fault() == 0;
    shift_ack_pro_event(5);
    heating_set_pump_stopped(0);
    shift_notify_pump_restarted(); /* next stop 520, still running at 479 */
    shift_log_task(3, 1);          /* elapsed 403 */
    order_try = shift_order_do(3); /* finishes after the shift, at 523 */
    nights_ok = nights_ok && order_try == 1 &&
                shift_budget_spent() == 270 && shift_budget_left() == 730;
    shift_advance_minutes(77);     /* elapsed 480 = 06:00 */
    nights_ok = nights_ok && shift_is_over() == 1 &&
                shift_minutes_left() == 0 &&
                shift_order_state(3) == SHIFT_ORDER_ACTIVE &&
                shift_order_finish_minute(3) == 523 &&
                heating_pump_running() == 1 &&
                heating_supply_sensor_fault() == 1 &&
                shift_minutes_elapsed() == 480;
    shift_finish_night();
    nights_ok = nights_ok && shift_order_state(3) == SHIFT_ORDER_DONE &&
                shift_task_status(3) == SHIFT_TASK_PRO &&
                heating_supply_sensor_fault() == 0 &&
                shift_handled_total() == 3 &&
                shift_spent_total() == 270 &&
                shift_pending_pro_event() == -1 &&
                shift_minutes_elapsed() == 480 &&
                shift_budget_left() == 730;
    shift_finish_night();          /* idempotent */
    nights_ok = nights_ok && shift_handled_total() == 3 &&
                shift_spent_total() == 270;

    /* Wait over a second, then start night 2. The clock must stay at 0
       after shift_tick() because last_real is reset. */
    wait_start = (unsigned long)time(0);
    wait_end = wait_start + 2;
    while ((unsigned long)time(0) < wait_end)
        ;
    night_try = shift_next_night();
    shift_tick();
    shift_get_state(&got_ss);
    nights_ok = nights_ok && night_try == 1 && shift_night() == 2 &&
                shift_minutes_elapsed() == 0 && shift_time_fast() == 0 &&
                shift_is_last_night() == 0 &&
                got_ss.next_pump_stop == 240 &&
                (unsigned long)time(0) >= wait_end &&
                shift_budget_start() == 1000 &&
                shift_budget_available() == 1730 &&
                shift_budget_left() == 1730 &&
                shift_budget_spent() == 0 &&
                shift_handled_total() == 3 &&
                shift_spent_total() == 270 &&
                shift_task_carried(0) == 1 && shift_task_carried(1) == 1 &&
                shift_task_carried(2) == 1 && shift_task_carried(3) == 0 &&
                shift_task_carried(4) == 1 && shift_task_carried(5) == 0 &&
                shift_task_arrived(0) == 1 && shift_task_arrived(2) == 1 &&
                shift_task_arrived(3) == 0 && shift_task_arrived(5) == 0 &&
                shift_active_count() == 4 &&
                shift_task_status(0) == SHIFT_TASK_OPEN &&
                shift_task_status(1) == SHIFT_TASK_HANDED &&
                shift_task_status(2) == SHIFT_TASK_LOGGED &&
                shift_task_status(3) == SHIFT_TASK_OPEN &&
                heating_pump_running() == 1 && heating_pump_noise() == 1 &&
                heating_radiator_valve_open() == 0 &&
                heating_valve_stuck() == 0 &&
                heating_supply_sensor_fault() == 1 &&
                heating_dhw_sensor_mode() == 3 &&
                heating_dhw_temp() == 75 && heating_auto_dhw_temp() == 45 &&
                shift_pending_report() == -1 &&
                strcmp(shift_task_title(0),
                       "1. PATTERI ON KYLMA (ASUNTO 12)") == 0 &&
                strcmp(shift_task_title(3),
                       "4. PATTERIT OVAT KYLMIA (ASUNTO 5)") == 0 &&
                strcmp(shift_task_title(5),
                       "6. KUUMA VESI POLTTAA (ASUNTO 10)") == 0 &&
                strcmp(shift_task_log_text(2), "PUMPPU PITAA KOLINAA.") == 0;
    
    /* Multi-night save and load: night 2 with carried tasks, U2 and
       the campaign totals. */
    nights_ok = nights_ok && save_game() == 1 && save_valid() == 1 &&
                save_night() == 2 &&
                test_file_has("NIGHT 2\n") &&
                test_file_has("BUDGET_LEFT 1730\n") &&
                test_file_has("BUDGET_SPENT 0\n") &&
                test_file_has("SPENT_TOTAL 270\n") &&
                test_file_has("HANDLED_TOTAL 3\n") &&
                test_file_has("DEFS 0 1 2 3 4 12 -1\n") &&
                test_file_has("TASK 0 -1 1 0 -1 -1 0 0 1\n") &&
                test_file_has("TASK 1 1 1 0 -1 -1 0 0 1\n") &&
                test_file_has("TASK 2 0 1 0 -1 -1 0 0 1\n") &&
                test_file_has("TASK 3 -1 0 0 -1 -1 0 0 0\n") &&
                test_file_has("TASK 5 -1 0 0 -1 -1 0 0 0\n") &&
                test_file_has("TASK 6 -1 0 0 -1 -1 0 0 0\n") &&
                test_file_has("WORSE 1 1 1 0 1 0 0\n") &&
                test_file_has("HEAT 0 1 1 0 1 0 1 3 0 0 0 0 0 0 0 0 0 0 0\n");
        shift_get_state(&exp_ss);
    heating_get_state(&exp_hs);
    shift_init();
    heating_init();
    nights_ok = nights_ok && save_load() == 1 && shift_night() == 2 &&
                heating_dhw_sensor_mode() == 3 &&
                heating_dhw_temp() == 75 && heating_auto_dhw_temp() == 45 &&
                heating_supply_sensor_fault() == 1 &&
                heating_pump_running() == 1 && heating_pump_noise() == 1 &&
                shift_task_carried(0) == 1 && shift_task_carried(5) == 0;
    shift_get_state(&got_ss);
    heating_get_state(&got_hs);
    nights_ok = nights_ok && shift_states_equal(&exp_ss, &got_ss) &&
                heating_states_equal(&exp_hs, &got_hs);

    /* The carried pump stops at 02:00 (240 minutes). */
    shift_advance_minutes(239);
    nights_ok = nights_ok && heating_pump_running() == 1;
    shift_advance_minutes(1);
    nights_ok = nights_ok && heating_pump_running() == 0;

    /* A version 1 save (0.16.0-0.17.0 file format) is still read;
       fields missing from it get default values. */
    nights_ok = nights_ok && write_v1_save("HUOLTO.TST") &&
                save_valid() == 1 && save_night() == 1 &&
                save_load() == 1 && shift_night() == 1 &&
                shift_minutes_elapsed() == 47 &&
                shift_budget_left() == 510 && shift_budget_spent() == 490 &&
                shift_handled_total() == 0 &&
                shift_difficulty() == SHIFT_DIFF_NORMAL &&
                audio_is_muted() == 0 &&
                heating_radiator_leak() == 0 &&
                heating_motor_tripped() == 0 &&
                heating_supply_wire_fault() == 0 &&
                iv_filter_clogged() == 0 &&
                shift_task_worsened(0) == 0 &&
                shift_task_status(6) == SHIFT_TASK_OPEN &&
                shift_task_title(6)[0] == 0 &&
                shift_task_status(1) == SHIFT_TASK_ORDERED &&
                shift_task_status(2) == SHIFT_TASK_ORDERED &&
                shift_task_arrived(2) == 1 &&
                world_has_thermometer() == 1 &&
                world_has_camera() == 0 && world_has_multimeter() == 0 &&
                heating_return_sensor_mode() == 1 &&
                heating_dhw_sensor_mode() == 2 &&
                heating_supply_sensor_mode() == 1 &&
                shift_is_last_night() == 0;
    
    /* Night 2: the fixed slots 0 and 5 get the new template faults
       (U1 = 6, U7 = 12); the carried slots keep their night 1 faults.
       The exact fresh template 6 7 10 3 4 12 is tested below. */
    shift_init();
    shift_advance_minutes(120);
    for (i = 0; i < 6; ++i)
        shift_ack_report(i);
    heating_open_radiator_valve();  /* slot 0 DONE */
    shift_log_task(5, 1);
    order_try = shift_order_do(5);  /* 110, done at 228 */
    shift_advance_minutes(105);
    shift_ack_pro_event(5);
    nights_ok = nights_ok && order_try == 1 &&
                shift_task_status(0) == SHIFT_TASK_DONE &&
                shift_task_status(5) == SHIFT_TASK_PRO &&
                heating_pump_running() == 1;
    shift_finish_night();
    night_try = shift_next_night();
    shift_get_state(&got_ss);
    nights_ok = nights_ok && night_try == 1 && shift_night() == 2 &&
                got_ss.next_pump_stop == 240 &&
                got_ss.defs[0] == 6 && got_ss.defs[1] == 1 &&
                got_ss.defs[2] == 2 && got_ss.defs[3] == 3 &&
                got_ss.defs[4] == 4 && got_ss.defs[5] == 12 &&
                got_ss.defs[6] == -1 &&
                shift_handled_total() == 2 && shift_spent_total() == 110 &&
                shift_budget_available() == 1890 &&
                shift_budget_left() == 1890 && shift_budget_spent() == 0 &&
                shift_task_carried(0) == 0 && shift_task_carried(5) == 0 &&
                shift_task_carried(1) == 1 &&
                shift_pending_report() == 0 &&
                heating_valve_stuck() == 1 &&
                heating_dhw_sensor_mode() == 3 &&
                heating_dhw_temp() == 75 && heating_auto_dhw_temp() == 45 &&
                heating_outdoor_sensor_mode() == 1 &&
                strcmp(shift_task_title(0),
                       "1. PATTERIT EIVAT LAMPEA (ASUNTO 6)") == 0 &&
                shift_task_urgency(0) == SHIFT_URG_URGENT &&
                strcmp(shift_report_place(0), "ASUNTO 6") == 0 &&
                strcmp(shift_report_line(0, 0),
                       "PATTERIT OVAT AIVAN KYLMIA.") == 0 &&
                strcmp(shift_report_line(0, 1),
                       "EIKA LAMPOA TUNNU TULEVAN.") == 0 &&
                strcmp(shift_pro_name(0), "LVI-ASENTAJA") == 0 &&
                shift_pro_base_price(0) == 150 &&
                shift_pro_work_minutes(0) == 60 &&
                shift_pro_price_now(0) == 200 &&
                strcmp(shift_log_option_text(0, 0),
                       "SAATOVENTTIILI EI LIIKU.") == 0 &&
                strcmp(shift_log_option_text(0, 1),
                       "TAVOITE 42 C, MENOVESI 22 C, VENTTIILI 0 %. SAATOVENTTIILI JUMMISSA. TILAA LVI-ASENTAJA.") == 0 &&
                shift_log_option_good(0, 0) == 0 &&
                shift_log_option_good(0, 1) == 1 &&
                strcmp(shift_task_title(5),
                       "6. KUUMA VESI POLTTAA (ASUNTO 10)") == 0 &&
                shift_task_urgency(5) == SHIFT_URG_NOW &&
                shift_report_minute(5) == 120 &&
                strcmp(shift_report_place(5), "ASUNTO 10") == 0 &&
                strcmp(shift_report_line(5, 0),
                       "HANASTA TULEE KIEHUVA VETTA.") == 0 &&
                strcmp(shift_report_line(5, 1),
                       "VESI POLTTAA KASIA.") == 0 &&
                strcmp(shift_pro_name(5), "AUTOMAATIOASENTAJA") == 0 &&
                shift_pro_base_price(5) == 190 &&
                shift_pro_work_minutes(5) == 75 &&
                shift_pro_price_now(5) == 240 &&
                strcmp(shift_log_option_text(5, 0),
                       "KAYTTOVESI ON LIIAN KUUMAA.") == 0 &&
                strcmp(shift_log_option_text(5, 1),
                       "KAYTTOVESI 75 C, AUTOMAATIO 45 C. ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA.") == 0;
    sensor_note = 0;
    for (i = 0; i < shift_note_count(); ++i) {
        if (strcmp(shift_note_text(i),
                   "SAATOVENTTIILI ON JUMMISSA.") == 0)
            ++sensor_note;
        if (strcmp(shift_note_text(i),
                   "KAYTTOVEDEN LAMPOTILA-ANTURI NAYTTAA 45 C.") == 0)
            ++sensor_note;
    }
    nights_ok = nights_ok && sensor_note == 2;

    /* U1 ordered with a short log costs the base price of 150 EUR.
       Its repair clears the stuck valve. */
    shift_log_task(0, 0);
    nights_ok = nights_ok && shift_task_status(0) == SHIFT_TASK_LOGGED &&
                shift_pro_price_now(0) == 200;
    shift_log_task(0, 1);
    nights_ok = nights_ok && shift_task_status(0) == SHIFT_TASK_HANDED &&
                shift_pro_price_now(0) == 150;
    order_try = shift_order_do(0);
    nights_ok = nights_ok && order_try == 1 &&
                shift_order_price(0) == 150 &&
                shift_budget_spent() == 150 && shift_budget_left() == 1740;
    shift_advance_minutes(119);
    nights_ok = nights_ok && shift_order_state(0) == SHIFT_ORDER_ACTIVE &&
                heating_valve_stuck() == 1 &&
                heating_supply_temp() == 22 && heating_return_temp() == 22;
    shift_advance_minutes(1);
    nights_ok = nights_ok && shift_order_state(0) == SHIFT_ORDER_DONE &&
                shift_task_status(0) == SHIFT_TASK_PRO &&
                heating_valve_stuck() == 0 &&
                strcmp(shift_pro_event_line(0, 0),
                       "SAATOVENTTIILI VAIHDETTU.") == 0 &&
                strcmp(shift_pro_event_line(0, 1),
                       "VESI KIERTAA JALLEEN.") == 0;
    shift_ack_pro_event(0);

    /* U7 ordered with a careful log removes the hot water sensor fault.
       It costs 190 EUR and takes 60 + 75 minutes from the order. */
    shift_log_task(5, 1);
    order_try = shift_order_do(5);
    nights_ok = nights_ok && order_try == 1 &&
                shift_order_price(5) == 190 &&
                shift_budget_spent() == 340 && shift_budget_left() == 1550;
    shift_advance_minutes(135);
    nights_ok = nights_ok && shift_order_state(5) == SHIFT_ORDER_DONE &&
                heating_dhw_sensor_mode() == 0 &&
                heating_dhw_temp() == 58 && heating_auto_dhw_temp() == 58 &&
                strcmp(shift_pro_event_line(5, 0),
                       "KAYTTOVEDEN LAMPOTILA-ANTURI VAIHDETTU.") == 0 &&
                strcmp(shift_pro_event_line(5, 1),
                       "LAMMINVESI VIILENEE.") == 0;
    shift_ack_pro_event(5);

    /* Finish outdoor sensor task 4, then start night 3 with template
       0 1 2 3 8 9 (U3 and U4). The pump was stopped by the carried
       pump fault, so the next stop is NO_MORE_STOP (30000). */
    shift_log_task(4, 1);
    order_try = shift_order_do(4);
    /* Carried and worsened: base 140 + 50 EUR worsened fee. */
    nights_ok = nights_ok && order_try == 1 &&
                shift_pro_price_now(4) == 190 &&
                shift_order_price(4) == 190 &&
                shift_budget_spent() == 530 && shift_budget_left() == 1360 &&
                heating_outdoor_sensor_fault() == 1;
    shift_advance_minutes(120);
    nights_ok = nights_ok && shift_order_state(4) == SHIFT_ORDER_DONE &&
                heating_outdoor_sensor_mode() == 0 &&
                heating_pump_running() == 0;
    shift_ack_pro_event(4);
    shift_finish_night();
    nights_ok = nights_ok && shift_handled_total() == 5 &&
                shift_spent_total() == 640 &&
                shift_budget_left() == 1360;
    night_try = shift_next_night();
    shift_get_state(&got_ss);
    nights_ok = nights_ok && night_try == 1 && shift_night() == 3 &&
                shift_is_last_night() == 0 &&
                got_ss.next_pump_stop == 30000 &&
                got_ss.defs[0] == 0 && got_ss.defs[1] == 1 &&
                got_ss.defs[2] == 2 && got_ss.defs[3] == 3 &&
                got_ss.defs[4] == 8 && got_ss.defs[5] == 9 &&
                got_ss.defs[6] == -1 &&
                got_ss.worsened[0] == 0 && got_ss.worsened[1] == 1 &&
                got_ss.worsened[2] == 1 && got_ss.worsened[3] == 1 &&
                got_ss.worsened[4] == 0 && got_ss.worsened[5] == 0 &&
                shift_budget_available() == 2360 &&
                shift_budget_left() == 2360 && shift_budget_spent() == 0 &&
                shift_handled_total() == 5 && shift_spent_total() == 640 &&
                shift_task_carried(4) == 0 && shift_task_carried(5) == 0 &&
                heating_outdoor_sensor_mode() == 2 &&
                heating_dhw_sensor_mode() == 2 &&
                heating_dhw_temp() == 75 && heating_auto_dhw_temp() == 22 &&
                heating_pump_running() == 0 &&
                heating_radiator_valve_open() == 0 &&
                strcmp(shift_task_title(4),
                       "5. PATTERIT HEHKUVAT (ASUNTO 11)") == 0 &&
                shift_task_urgency(4) == SHIFT_URG_NORMAL &&
                shift_report_minute(4) == 90 &&
                strcmp(shift_report_place(4), "ASUNTO 11") == 0 &&
                strcmp(shift_report_line(4, 0),
                       "ASUNNOISSA ON LIIAN KUUMAA.") == 0 &&
                strcmp(shift_report_line(4, 1),
                       "ULKONA ON VAIN -5 C.") == 0 &&
                strcmp(shift_pro_name(4), "AUTOMAATIOASENTAJA") == 0 &&
                shift_pro_base_price(4) == 140 &&
                shift_pro_work_minutes(4) == 60 &&
                shift_pro_price_now(4) == 190 &&
                strcmp(shift_log_option_text(4, 0),
                       "ULKOLAMPOTILA-ANTURI NAYTTAA -25 C.") == 0 &&
                strcmp(shift_log_option_text(4, 1),
                       "ULKOLAMPO -25 C, ULKONA -5 C. TAVOITE 58 C. ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA.") == 0 &&
                shift_log_option_good(4, 0) == 0 &&
                shift_log_option_good(4, 1) == 1 &&
                strcmp(shift_task_title(5),
                       "6. KUUMA VESI POLTTAA (ASUNTO 1)") == 0 &&
                shift_task_urgency(5) == SHIFT_URG_NOW &&
                shift_report_minute(5) == 120 &&
                strcmp(shift_report_place(5), "ASUNTO 1") == 0 &&
                strcmp(shift_report_line(5, 0),
                       "HANASTA TULEE KIEHUVA VETTA.") == 0 &&
                strcmp(shift_report_line(5, 1),
                       "VESI POLTTAA KASIA.") == 0 &&
                strcmp(shift_pro_name(5), "AUTOMAATIOASENTAJA") == 0 &&
                shift_pro_base_price(5) == 110 &&
                shift_pro_work_minutes(5) == 45 &&
                shift_pro_price_now(5) == 160 &&
                strcmp(shift_log_option_text(5, 0),
                       "KAYTTOVESI ON LIIAN KUUMAA.") == 0 &&
                strcmp(shift_log_option_text(5, 1),
                       "KAYTTOVESI 75 C, AUTOMAATIO 22 C. ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA.") == 0;
    sensor_note = 0;
    for (i = 0; i < shift_note_count(); ++i) {
        if (strcmp(shift_note_text(i),
                   "ULKOLAMPOTILA-ANTURI NAYTTAA LIIAN KYLMAA.") == 0)
            ++sensor_note;
        if (strcmp(shift_note_text(i),
                   "KAYTTOVEDEN LAMPOTILA-ANTURI NAYTTAA LIIAN KYLMAA.") == 0)
            ++sensor_note;
    }
    nights_ok = nights_ok && sensor_note == 2;
    
    /* Night 3: order U3 and U4 with careful logs; both repairs remove
       the correct fault. Finishing night 3 updates the totals and
       shift_next_night() returns 0. */
    shift_advance_minutes(120);
    for (i = 0; i < 6; ++i)
        shift_ack_report(i);
    shift_log_task(4, 1);
    order_try = shift_order_do(4);
    nights_ok = nights_ok && order_try == 1 &&
                shift_order_price(4) == 140 &&
                shift_budget_spent() == 140 && shift_budget_left() == 2220;
    shift_log_task(5, 1);
    order_try = shift_order_do(5);
    nights_ok = nights_ok && order_try == 1 &&
                shift_order_price(5) == 110 &&
                shift_budget_spent() == 250 && shift_budget_left() == 2110 &&
                heating_dhw_sensor_mode() == 2 &&
                heating_outdoor_sensor_mode() == 2;
        shift_advance_minutes(123);
    nights_ok = nights_ok && shift_order_state(4) == SHIFT_ORDER_DONE &&
                shift_order_state(5) == SHIFT_ORDER_DONE &&
                heating_outdoor_sensor_mode() == 0 &&
                heating_dhw_sensor_mode() == 0 &&
                heating_outdoor_sensor_fault() == 0 &&
                heating_dhw_temp() == 58 &&
                heating_auto_dhw_temp() == 58 &&
                strcmp(shift_pro_event_line(4, 0),
                       "ULKOLAMPOTILA-ANTURI VAIHDETTU.") == 0 &&
                strcmp(shift_pro_event_line(4, 1),
                       "LAMPO PALAA NORMAALIKSI.") == 0 &&
                strcmp(shift_pro_event_line(5, 0),
                       "KAYTTOVEDEN LAMPOTILA-ANTURI VAIHDETTU.") == 0 &&
                strcmp(shift_pro_event_line(5, 1),
                       "LAMMINVESI VIILENEE.") == 0;
        shift_ack_pro_event(4);
    shift_ack_pro_event(5);
    shift_finish_night();
        nights_ok = nights_ok && shift_handled_total() == 7 &&
                shift_spent_total() == 890 &&
                shift_budget_left() == 2110 &&
                shift_is_last_night() == 0 &&
                strcmp(shift_campaign_grade_text(),
                       "KAMPANJA JAETTI LIIAN MONELTA OSIN KESKEN.") == 0;
    shift_finish_night();
    night_try = shift_next_night();
    shift_get_state(&got_ss);
    nights_ok = nights_ok && night_try == 1 && shift_night() == 4 &&
                shift_is_last_night() == 0 &&
                got_ss.defs[0] == 0 && got_ss.defs[1] == 1 &&
                got_ss.defs[2] == 2 && got_ss.defs[3] == 3 &&
                got_ss.defs[4] == 18 && got_ss.defs[5] == 19 &&
                got_ss.defs[6] == 20 &&
                shift_task_carried(0) == 1 && shift_task_worsened(0) == 1 &&
                shift_task_carried(4) == 0 && shift_task_carried(5) == 0 &&
                shift_task_worsened(4) == 0 && shift_task_worsened(5) == 0 &&
                shift_handled_total() == 7 && shift_spent_total() == 890;
    
    /* Fresh templates: fix all six tasks on night 1; the next night
       then uses the exact night 2 template 6 7 10 3 4 12. Fix all six
       on night 2 to reach the exact night 3 template 0 11 2 13 8 9. */
    shift_init();
    shift_advance_minutes(120);
    for (i = 0; i < 6; ++i)
        shift_ack_report(i);
    heating_open_radiator_valve();          /* slot 0 DONE */
    for (i = 1; i < 6; ++i)
        shift_log_task(i, 1);               /* +15 -> elapsed 135 */
    for (i = 1; i < 6; ++i) {
        order_try = shift_order_do(i);
        nights_ok = nights_ok && order_try == 1;
    }
    nights_ok = nights_ok && shift_budget_spent() == 850 &&
                shift_budget_left() == 150;
    shift_advance_minutes(210);             /* elapsed 345; pump finishes 345 */
    for (i = 1; i < 6; ++i) {
        nights_ok = nights_ok && shift_order_state(i) == SHIFT_ORDER_DONE &&
                    shift_task_status(i) == SHIFT_TASK_PRO;
        shift_ack_pro_event(i);
    }
    nights_ok = nights_ok && shift_task_status(0) == SHIFT_TASK_DONE &&
                heating_pump_running() == 1 && heating_pump_noise() == 0;
    shift_finish_night();
    nights_ok = nights_ok && shift_handled_total() == 6 &&
                shift_spent_total() == 850 && shift_budget_left() == 150;
    night_try = shift_next_night();
    shift_get_state(&got_ss);
    nights_ok = nights_ok && night_try == 1 && shift_night() == 2 &&
                shift_minutes_elapsed() == 0 &&
                shift_budget_available() == 1150 &&
                shift_budget_left() == 1150 && shift_budget_spent() == 0 &&
                shift_handled_total() == 6 && shift_spent_total() == 850 &&
                got_ss.next_pump_stop == 30000 &&
                got_ss.defs[0] == 6 && got_ss.defs[1] == 7 &&
                got_ss.defs[2] == 10 && got_ss.defs[3] == 3 &&
                got_ss.defs[4] == 4 && got_ss.defs[5] == 12 &&
                got_ss.defs[6] == -1 &&
                shift_task_carried(0) == 0 && shift_task_carried(1) == 0 &&
                shift_task_carried(2) == 0 && shift_task_carried(3) == 0 &&
                shift_task_carried(4) == 0 && shift_task_carried(5) == 0 &&
                heating_valve_stuck() == 1 &&
                heating_return_sensor_mode() == 1 &&
                heating_pump_running() == 0 && heating_pump_noise() == 0 &&
                heating_supply_sensor_mode() == 1 &&
                heating_outdoor_sensor_mode() == 1 &&
                heating_dhw_sensor_mode() == 3 &&
                heating_dhw_temp() == 75 && heating_auto_dhw_temp() == 45 &&
                strcmp(shift_task_title(1),
                       "2. PATTERIT OVAT HAALEITA (ASUNTO 2)") == 0 &&
                strcmp(shift_task_title(2),
                       "3. PUMPPU SEISOO (ASUNTO 4)") == 0 &&
                strcmp(shift_task_title(5),
                       "6. KUUMA VESI POLTTAA (ASUNTO 10)") == 0 &&
                shift_task_urgency(1) == SHIFT_URG_NORMAL &&
                shift_report_minute(1) == 30 &&
                strcmp(shift_report_place(1), "ASUNTO 2") == 0 &&
                strcmp(shift_report_line(1, 0),
                       "PATTERIT OVAT VAIN HAALEITA.") == 0 &&
                strcmp(shift_report_line(1, 1),
                       "LAMPINTA VETTA TULEE KYLLA.") == 0 &&
                strcmp(shift_pro_name(1), "AUTOMAATIOASENTAJA") == 0 &&
                shift_pro_base_price(1) == 110 &&
                shift_pro_work_minutes(1) == 45 &&
                shift_pro_price_now(1) == 160 &&
                strcmp(shift_log_option_text(1, 0),
                       "PALUUVEDEN LAMPOTILA-ANTURI NAYTTAA 45 C.") == 0 &&
                strcmp(shift_log_option_text(1, 1),
                       "AUTOMAATIO NAYTTAA PALUUVETTA 45 C, MITTARI 31 C. ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA.") == 0 &&
                shift_log_option_good(1, 0) == 0 &&
                shift_log_option_good(1, 1) == 1 &&
                shift_task_urgency(2) == SHIFT_URG_URGENT &&
                shift_report_minute(2) == 45 &&
                strcmp(shift_report_place(2), "ASUNTO 4") == 0 &&
                strcmp(shift_report_line(2, 0),
                       "PATTERIT OVAT KYLMIA.") == 0 &&
                strcmp(shift_report_line(2, 1),
                       "MISTAAN EI KUULU MITAAN AANIA.") == 0 &&
                strcmp(shift_pro_name(2), "LVI-ASENTAJA") == 0 &&
                shift_pro_base_price(2) == 250 &&
                shift_pro_work_minutes(2) == 90 &&
                shift_pro_price_now(2) == 300 &&
                strcmp(shift_log_option_text(2, 0),
                       "PUMPPU SEISOO.") == 0 &&
                strcmp(shift_log_option_text(2, 1),
                       "PUMPPU SEISOO. PATTERIT KYLMIA. TILAA LVI-ASENTAJA.") == 0 &&
                shift_log_option_good(2, 0) == 0 &&
                shift_log_option_good(2, 1) == 1 &&
                shift_order_can_order(2) == 0;

    /* Night 2: all six tasks handled. U5 is fixed by the player from
       the pump panel; the others are ordered with careful logs. */
    shift_advance_minutes(120);
    for (i = 0; i < 6; ++i)
        shift_ack_report(i);
    nights_ok = nights_ok && shift_task_status(2) == SHIFT_TASK_OPEN &&
                shift_order_can_order(2) == 1;
    order_try = heating_restart_pump();
    shift_notify_pump_restarted();
    nights_ok = nights_ok && order_try == 1 &&
                heating_pump_running() == 1 && heating_pump_noise() == 0 &&
                shift_task_status(2) == SHIFT_TASK_DONE &&
                shift_order_can_order(2) == 0 &&
                strcmp(shift_log_option_text(2, 0),
                       "PUMPPU KAY, KAYNNISTETTY UUDELLEEN.") == 0 &&
                shift_log_option_good(2, 0) == 1 &&
                strcmp(shift_log_option_text(2, 1),
                       "PUMPPU SEISOO. KAYNNISTIN PUMPUN PANEELISTA. PUMPPU KAY.") == 0;
    shift_get_state(&got_ss);
    nights_ok = nights_ok && got_ss.next_pump_stop == 30000;
    for (i = 0; i < 6; ++i)
        shift_log_task(i, 1);               /* +18 -> elapsed 138 */
    for (i = 0; i < 6; ++i) {
        if (i == 2)
            continue;
        order_try = shift_order_do(i);
        nights_ok = nights_ok && order_try == 1;
    }
    nights_ok = nights_ok && shift_budget_spent() == 750 &&
                shift_budget_left() == 400;
    shift_advance_minutes(135);             /* elapsed 273; U7 finishes 273 */
    for (i = 0; i < 6; ++i) {
        if (i == 2)
            continue;
        nights_ok = nights_ok && shift_order_state(i) == SHIFT_ORDER_DONE &&
                    shift_task_status(i) == SHIFT_TASK_PRO;
        shift_ack_pro_event(i);
    }
    nights_ok = nights_ok && shift_task_status(2) == SHIFT_TASK_DONE &&
                heating_valve_stuck() == 0 &&
                heating_return_sensor_mode() == 0 &&
                heating_supply_sensor_fault() == 0 &&
                heating_outdoor_sensor_mode() == 0 &&
                heating_dhw_sensor_mode() == 0 && heating_dhw_temp() == 58 &&
                heating_pump_running() == 1 && heating_pump_noise() == 0 &&
                shift_handled_total() == 6;
    shift_finish_night();
    nights_ok = nights_ok && shift_handled_total() == 12 &&
                shift_spent_total() == 1600 && shift_budget_left() == 400;

    /* Night 3 fresh template 0 11 2 13 8 9: U6, U8, U3 and U4. */
    night_try = shift_next_night();
    shift_get_state(&got_ss);
    nights_ok = nights_ok && night_try == 1 && shift_night() == 3 &&
                shift_is_last_night() == 0 &&
                got_ss.defs[0] == 0 && got_ss.defs[1] == 11 &&
                got_ss.defs[2] == 2 && got_ss.defs[3] == 13 &&
                got_ss.defs[4] == 8 && got_ss.defs[5] == 9 &&
                got_ss.defs[6] == -1 &&
                got_ss.next_pump_stop == 240 &&
                shift_budget_left() == 1400 &&
                shift_budget_available() == 1400 &&
                shift_budget_spent() == 0 &&
                shift_handled_total() == 12 && shift_spent_total() == 1600 &&
                heating_radiator_valve_open() == 0 &&
                heating_return_sensor_mode() == 2 &&
                heating_return_sensor_fault() == 1 &&
                heating_pump_running() == 1 && heating_pump_noise() == 1 &&
                heating_supply_sensor_mode() == 2 &&
                heating_outdoor_sensor_mode() == 2 &&
                heating_dhw_sensor_mode() == 2 &&
                heating_dhw_temp() == 75 && heating_auto_dhw_temp() == 22 &&
                heating_auto_return_temp() == 25 &&
                heating_auto_supply_temp() == 60 &&
                heating_auto_supply_target() == 80 &&
                heating_supply_temp() == 80 && heating_return_temp() == 76 &&
                strcmp(shift_task_title(1),
                       "2. PATTERIT LIIAN KUUMIA (ASUNTO 4)") == 0 &&
                strcmp(shift_task_title(3),
                       "4. PATTERIT OVAT KYLMIA (ASUNTO 7)") == 0 &&
                strcmp(shift_task_title(4),
                       "5. PATTERIT HEHKUVAT (ASUNTO 11)") == 0 &&
                strcmp(shift_task_title(5),
                       "6. KUUMA VESI POLTTAA (ASUNTO 1)") == 0 &&
                shift_task_urgency(1) == SHIFT_URG_NORMAL &&
                shift_report_minute(1) == 20 &&
                strcmp(shift_report_place(1), "ASUNTO 4") == 0 &&
                strcmp(shift_report_line(1, 0),
                       "ASUNNOSSA ON LIIAN KUUMAA.") == 0 &&
                strcmp(shift_report_line(1, 1),
                       "LAPSI HERASI HIKISENA.") == 0 &&
                strcmp(shift_pro_name(1), "AUTOMAATIOASENTAJA") == 0 &&
                shift_pro_base_price(1) == 150 &&
                shift_pro_work_minutes(1) == 60 &&
                shift_pro_price_now(1) == 200 &&
                strcmp(shift_log_option_text(1, 0),
                       "PALUUVEDEN LAMPOTILA-ANTURI NAYTTAA 25 C.") == 0 &&
                strcmp(shift_log_option_text(1, 1),
                       "AUTOMAATIO NAYTTAA PALUUVETTA 25 C, MITTARI 51 C. ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA.") == 0 &&
                shift_log_option_good(1, 0) == 0 &&
                shift_log_option_good(1, 1) == 1 &&
                shift_task_urgency(3) == SHIFT_URG_URGENT &&
                shift_report_minute(3) == 60 &&
                strcmp(shift_report_place(3), "ASUNTO 7") == 0 &&
                strcmp(shift_report_line(3, 0),
                       "PATTERIT OVAT AIVAN KYLMIA.") == 0 &&
                strcmp(shift_report_line(3, 1),
                       "LAMMINTAA EI TUNNU TULEVAN.") == 0 &&
                strcmp(shift_pro_name(3), "AUTOMAATIOASENTAJA") == 0 &&
                shift_pro_base_price(3) == 200 &&
                shift_pro_work_minutes(3) == 90 &&
                shift_pro_price_now(3) == 250 &&
                strcmp(shift_log_option_text(3, 0),
                       "MENOVEDEN LAMPOTILA-ANTURI NAYTTAA 60 C.") == 0 &&
                strcmp(shift_log_option_text(3, 1),
                       "AUTOMAATIO NAYTTAA MENOVETTA 60 C, MITTARI 22 C. ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA.") == 0 &&
                shift_log_option_good(3, 0) == 0 &&
                shift_log_option_good(3, 1) == 1;
        sensor_note = 0;
    for (i = 0; i < shift_note_count(); ++i) {
        if (strcmp(shift_note_text(i),
                   "PALUUVEDEN LAMPOTILA-ANTURI NAYTTAA 25 C.") == 0)
            ++sensor_note;
        if (strcmp(shift_note_text(i),
                   "MENOVEDEN LAMPOTILA-ANTURI NAYTTAA 60 C.") == 0)
            ++sensor_note;
        if (strcmp(shift_note_text(i),
                   "ULKOLAMPOTILA-ANTURI NAYTTAA LIIAN KYLMAA.") == 0)
            ++sensor_note;
        if (strcmp(shift_note_text(i),
                   "KAYTTOVEDEN LAMPOTILA-ANTURI NAYTTAA LIIAN KYLMAA.") == 0)
            ++sensor_note;
    }
    nights_ok = nights_ok && sensor_note == 4;

    /* Save and load all three sensor modes on night 3. */
    nights_ok = nights_ok && save_game() == 1 && save_valid() == 1 &&
                save_night() == 3 &&
                test_file_has("NIGHT 3\n") &&
                test_file_has("HEAT 0 1 0 0 2 2 2 2 0 0 0 0 0 0 0 0 0 0 0\n");
    shift_init();
    heating_init();
    nights_ok = nights_ok && save_load() == 1 && shift_night() == 3 &&
                heating_supply_sensor_mode() == 2 &&
                heating_return_sensor_mode() == 2 &&
                heating_outdoor_sensor_mode() == 2 &&
                heating_dhw_sensor_mode() == 2 &&
                heating_pump_noise() == 1 && heating_pump_running() == 1;
        save_clear();

    /* Night 3: all six tasks handled; campaign totals reach 18/25 and
       the campaign continues to night 4. */
    shift_advance_minutes(120);
    for (i = 0; i < 6; ++i)
        shift_ack_report(i);
    heating_open_radiator_valve();          /* slot 0 DONE */
    for (i = 1; i < 6; ++i)
        shift_log_task(i, 1);               /* +15 -> elapsed 135 */
    for (i = 1; i < 6; ++i) {
        order_try = shift_order_do(i);
        nights_ok = nights_ok && order_try == 1;
    }
    nights_ok = nights_ok && shift_budget_spent() == 850 &&
                shift_budget_left() == 550;
    shift_advance_minutes(210);             /* elapsed 345; pump finishes 345 */
    for (i = 1; i < 6; ++i) {
        nights_ok = nights_ok && shift_order_state(i) == SHIFT_ORDER_DONE &&
                    shift_task_status(i) == SHIFT_TASK_PRO;
        shift_ack_pro_event(i);
    }
    nights_ok = nights_ok && shift_task_status(0) == SHIFT_TASK_DONE &&
                heating_return_sensor_mode() == 0 &&
                heating_supply_sensor_fault() == 0 &&
                heating_outdoor_sensor_mode() == 0 &&
                heating_dhw_sensor_mode() == 0 &&
                heating_pump_running() == 1 && heating_pump_noise() == 0 &&
                heating_outdoor_temp() == -10 &&
                heating_supply_temp() == 46 && heating_return_temp() == 41 &&
                heating_radiator_valve_open() == 1 &&
                shift_handled_total() == 12;
    shift_finish_night();
    nights_ok = nights_ok && shift_handled_total() == 18 &&
                shift_spent_total() == 2450 && shift_budget_left() == 550 &&
                shift_best_night_handled() == 6 &&
                shift_is_last_night() == 0 &&
                strcmp(shift_campaign_grade_text(),
                       "KAMPANJA JAETTI LIIAN MONELTA OSIN KESKEN.") == 0;
        shift_finish_night();
    night_try = shift_next_night();
    shift_get_state(&got_ss);

    /* Night 4: template 14 15 16 17 18 19 20 (seven tasks). */
    nights_ok = nights_ok && night_try == 1 && shift_night() == 4 &&
                shift_is_last_night() == 0 &&
                shift_minutes_elapsed() == 0 &&
                got_ss.next_pump_stop == 30000 &&
                got_ss.defs[0] == 14 && got_ss.defs[1] == 15 &&
                got_ss.defs[2] == 16 && got_ss.defs[3] == 17 &&
                got_ss.defs[4] == 18 && got_ss.defs[5] == 19 &&
                got_ss.defs[6] == 20 &&
                shift_task_count() == 7 &&
                shift_budget_available() == 1550 &&
                shift_budget_left() == 1550 &&
                shift_budget_spent() == 0 &&
                shift_handled_total() == 18 && shift_spent_total() == 2450 &&
                heating_radiator_leak() == 1 &&
                heating_radiator_valve_open() == 1 &&
                heating_pressure_sensor_fault() == 1 &&
                heating_flow_switch_fault() == 1 &&
                heating_supply_wire_fault() == 1 &&
                heating_motor_tripped() == 1 &&
                heating_pump_running() == 0 &&
                heating_pressure_dbar() == 14 &&
                heating_auto_pressure_dbar() == 7 &&
                heating_auto_pressure_alarm() == 1 &&
                heating_auto_pump_running() == 0 &&
                heating_auto_supply_temp() == 0 &&
                heating_auto_valve_position() == 0 &&
                heating_supply_temp() == 22 && heating_return_temp() == 22 &&
                iv_filter_clogged() == 1 && iv_pressure_diff_pa() == 240 &&
                got_ss.worsened[0] == 0 && got_ss.worsened[6] == 0 &&
                strcmp(shift_task_title(0),
                       "1. PATTERIVENTTIILI VUOTAA (ASUNTO 12)") == 0 &&
                strcmp(shift_task_title(6),
                       "7. PATTERIT OVAT KYLMIA (ASUNTO 2)") == 0 &&
                strcmp(shift_report_tone(0), "HYSTERINEN") == 0 &&
                strcmp(shift_report_tone(1), "VALINPITAMATON") == 0 &&
                strcmp(shift_report_tone(2), "JARJESTELMA") == 0 &&
                strcmp(shift_report_tone(3), "IKAANTYNYT") == 0 &&
                strcmp(shift_report_tone(4), "IKAANTYNYT") == 0 &&
                strcmp(shift_report_tone(5), "VALINPITAMATON") == 0 &&
                strcmp(shift_report_tone(6), "VALINPITAMATON") == 0 &&
                shift_report_minute(0) == 0 && shift_report_minute(1) == 20 &&
                shift_report_minute(2) == 40 && shift_report_minute(3) == 60 &&
                shift_report_minute(4) == 80 && shift_report_minute(5) == 100 &&
                shift_report_minute(6) == 120 &&
                shift_pro_base_price(0) == 150 &&
                shift_pro_base_price(1) == 190 &&
                shift_pro_base_price(2) == 150 &&
                shift_pro_base_price(3) == 170 &&
                shift_pro_base_price(4) == 160 &&
                shift_pro_base_price(5) == 180 &&
                shift_pro_base_price(6) == 220 &&
                shift_pro_work_minutes(0) == 60 &&
                shift_pro_work_minutes(1) == 60 &&
                shift_pro_work_minutes(2) == 45 &&
                shift_pro_work_minutes(3) == 60 &&
                shift_pro_work_minutes(4) == 45 &&
                shift_pro_work_minutes(5) == 60 &&
                shift_pro_work_minutes(6) == 75 &&
                shift_task_urgency(0) == SHIFT_URG_URGENT &&
                shift_task_urgency(1) == SHIFT_URG_NORMAL &&
                shift_task_urgency(2) == SHIFT_URG_URGENT &&
                shift_task_urgency(3) == SHIFT_URG_URGENT &&
                shift_task_urgency(4) == SHIFT_URG_NORMAL &&
                shift_task_urgency(5) == SHIFT_URG_NORMAL &&
                shift_task_urgency(6) == SHIFT_URG_URGENT &&
                strcmp(shift_report_place(0), "ASUNTO 12") == 0 &&
                strcmp(shift_report_place(2), "ETAVALVONTA") == 0 &&
                strcmp(shift_report_place(6), "ASUNTO 2") == 0 &&
                shift_pending_report() == 0;
        shift_advance_minutes(120);
    for (i = 0; i < 7; ++i)
        shift_ack_report(i);
    nights_ok = nights_ok && shift_active_count() == 7 &&
                shift_pending_report() == -1;
    
    /* Self-fixes: leaking radiator valve (5 min), tripped motor
       protection (5 min), ventilation filter (10 min) and the false
       alarm check. Each one closes its task without a professional. */
    map_set_room(ROOM_APT12);
    nights_ok = nights_ok &&
                strcmp(world_object_action_label(world_object_at(2, 1)),
                       "SULJE PATTERIVENTTIILI") == 0 &&
                strcmp(world_object_line(world_object_at(2, 1), 0),
                       "PATTERI ON LAMMIN. VENTTIILI VUOTAA.") == 0;
    restart_text = world_do_action(world_object_at(2, 1));
    nights_ok = nights_ok &&
                strcmp(restart_text,
                       "VENTTIILI SULJETTU. VUOTO LAKKASI.") == 0 &&
                heating_radiator_leak() == 0 &&
                heating_radiator_valve_open() == 0 &&
                shift_minutes_elapsed() == 125 &&
                shift_task_status(0) == SHIFT_TASK_DONE &&
                shift_order_can_order(0) == 0 &&
                shift_log_option_good(0, 0) == 1 &&
                strcmp(shift_log_option_text(0, 0),
                       "PATTERIVENTTIILI SULJETTU, VUOTO LAKKASI.") == 0 &&
                strcmp(shift_log_option_text(0, 1),
                       "PATTERIVENTTIILI VUOTI. SULJIN VENTTIILIN, VUOTO LAKKASI.") == 0;
    shift_log_task(0, 0);
    nights_ok = nights_ok && shift_task_status(0) == SHIFT_TASK_DONE &&
                shift_minutes_elapsed() == 126;
        map_set_room(ROOM_HEAT);
    nights_ok = nights_ok &&
                strcmp(world_object_line(world_object_at(17, 1), 0),
                       "SEISOO.") == 0 &&
                strcmp(world_object_action_label(world_object_at(17, 1)),
                       "KAYNNISTA PUMPPU") == 0 &&
                strcmp(world_do_action(world_object_at(17, 1)),
                       "PUMPPU EI KAYNNISTY. TARKISTA SAHKOPAAKESKUS.") == 0 &&
                heating_pump_running() == 0 &&
                shift_minutes_elapsed() == 126;
    map_set_room(ROOM_ELECTRIC);
    nights_ok = nights_ok &&
                strcmp(world_object_line(world_object_at(5, 2), 1),
                       "MOOTTORINSUOJA ON LAUENNUT.") == 0 &&
                strcmp(world_object_action_label(world_object_at(5, 2)),
                       "PALAUTA MOOTTORINSUOJA") == 0;
    restart_text = world_do_action(world_object_at(5, 2));
    nights_ok = nights_ok &&
                strcmp(restart_text,
                       "MOOTTORINSUOJA PALAUTETTU. PUMPPU KAYNNISTYI.") == 0 &&
                heating_motor_tripped() == 0 &&
                heating_pump_running() == 1 &&
                shift_minutes_elapsed() == 131 &&
                shift_task_status(6) == SHIFT_TASK_DONE &&
                shift_order_can_order(6) == 0 &&
                shift_log_option_good(6, 0) == 1 &&
                strcmp(shift_log_option_text(6, 0),
                       "MOOTTORINSUOJA PALAUTETTU, PUMPPU KAY.") == 0;
    shift_log_task(6, 0);
    nights_ok = nights_ok && shift_minutes_elapsed() == 132;
        map_set_room(ROOM_VENT);
    nights_ok = nights_ok &&
                strcmp(world_object_line(world_object_at(8, 3), 0),
                       "KONE KAYNNISSA. SUODATIN ON TUKOSSA.") == 0 &&
                strcmp(world_object_action_label(world_object_at(8, 3)),
                       "VAIHDA SUODATIN") == 0;
    restart_text = world_do_action(world_object_at(8, 3));
    nights_ok = nights_ok &&
                strcmp(restart_text,
                       "SUODATIN VAIHDETTU. ILMAVAIHTO TOIMII.") == 0 &&
                iv_filter_clogged() == 0 && iv_pressure_diff_pa() == 80 &&
                shift_minutes_elapsed() == 142 &&
                shift_task_status(5) == SHIFT_TASK_DONE &&
                shift_order_can_order(5) == 0 &&
                shift_log_option_good(5, 0) == 1 &&
                strcmp(shift_log_option_text(5, 0),
                       "ILMANVAIHTO KUNNOSSA, SUODATIN VAIHDETTU.") == 0;
    shift_log_task(5, 0);
    nights_ok = nights_ok && shift_minutes_elapsed() == 143;
        /* False alarm (7th task, slot 4): both log options close it and
       keep the base price; no fault exists. */
    nights_ok = nights_ok && shift_task_status(4) == SHIFT_TASK_OPEN &&
                shift_log_option_good(4, 0) == 1 &&
                shift_log_option_good(4, 1) == 1 &&
                strcmp(shift_log_option_text(4, 0),
                       "TARKISTUS: EI VIKAA, PATTERIT LAMPIMIA.") == 0 &&
                strcmp(shift_log_option_text(4, 1),
                       "TARKISTUSRAPORTTI: EI VIKAA, VERKKO JA PATTERIT KUNNOSSA.") == 0;
    shift_log_task(4, 0);
    nights_ok = nights_ok && shift_task_status(4) == SHIFT_TASK_DONE &&
                shift_order_can_order(4) == 0 &&
                shift_minutes_elapsed() == 144;
    
    /* The remaining three tasks need a professional. With careful
       logs they cost 190 + 150 + 170 = 510 EUR. */
    map_set_room(ROOM_HEAT);
    shift_log_task(1, 1);
    shift_log_task(2, 1);
    shift_log_task(3, 1);
    nights_ok = nights_ok && shift_minutes_elapsed() == 153 &&
                shift_pro_has_good_log(1) == 1 &&
                shift_pro_has_good_log(2) == 1 &&
                shift_pro_has_good_log(3) == 1 &&
                shift_pro_price_now(1) == 190 &&
                shift_pro_price_now(2) == 150 &&
                shift_pro_price_now(3) == 170;
    order_try = shift_order_do(1);
    nights_ok = nights_ok && order_try == 1 && shift_order_price(1) == 190 &&
                shift_order_finish_minute(1) == 153 + 60 + 60;
    order_try = shift_order_do(2);
    nights_ok = nights_ok && order_try == 1 && shift_order_price(2) == 150 &&
                shift_order_finish_minute(2) == 153 + 60 + 45;
    order_try = shift_order_do(3);
    nights_ok = nights_ok && order_try == 1 && shift_order_price(3) == 170 &&
                shift_order_finish_minute(3) == 153 + 60 + 60 &&
                shift_budget_spent() == 510 && shift_budget_left() == 1040;
        shift_advance_minutes(105);             /* elapsed 258: flow switch done */
    nights_ok = nights_ok && shift_order_state(2) == SHIFT_ORDER_DONE &&
                shift_task_status(2) == SHIFT_TASK_PRO &&
                heating_flow_switch_fault() == 0 &&
                heating_auto_pump_running() == 1 &&
                heating_supply_wire_fault() == 1 &&
                heating_pressure_sensor_fault() == 1 &&
                shift_order_state(1) == SHIFT_ORDER_ACTIVE &&
                shift_order_state(3) == SHIFT_ORDER_ACTIVE;
        shift_ack_pro_event(2);
    shift_advance_minutes(14);              /* elapsed 272: still working */
    nights_ok = nights_ok && shift_order_state(1) == SHIFT_ORDER_ACTIVE &&
                shift_order_state(3) == SHIFT_ORDER_ACTIVE &&
                heating_pressure_sensor_fault() == 1 &&
                heating_supply_wire_fault() == 1;
    shift_advance_minutes(1);               /* elapsed 273: both done */
    nights_ok = nights_ok && shift_order_state(1) == SHIFT_ORDER_DONE &&
                shift_task_status(1) == SHIFT_TASK_PRO &&
                heating_pressure_sensor_fault() == 0 &&
                heating_auto_pressure_dbar() == 14 &&
                heating_auto_pressure_alarm() == 0 &&
                shift_order_state(3) == SHIFT_ORDER_DONE &&
                shift_task_status(3) == SHIFT_TASK_PRO &&
                heating_supply_wire_fault() == 0 &&
                heating_auto_supply_temp() == 42 &&
                heating_supply_temp() == 42 && heating_return_temp() == 38 &&
                heating_valve_position() == 9 &&
                heating_pump_running() == 1 && heating_pump_noise() == 0 &&
                shift_task_status(0) == SHIFT_TASK_DONE &&
                shift_task_status(4) == SHIFT_TASK_DONE &&
                shift_task_status(5) == SHIFT_TASK_DONE &&
                shift_task_status(6) == SHIFT_TASK_DONE &&
                shift_handled_total() == 18;
        shift_ack_pro_event(1);
    shift_ack_pro_event(3);
    shift_finish_night();
    nights_ok = nights_ok && shift_handled_total() == 25 &&
                shift_best_night_handled() == 7 &&
                shift_spent_total() == 2960 && shift_budget_left() == 1040 &&
                shift_is_last_night() == 0 &&
                strcmp(shift_campaign_grade_text(),
                       "KAMPANJA MENI KOHTUULLISESTI.") == 0;
        shift_finish_night();
    night_try = shift_next_night();
    nights_ok = nights_ok && night_try == 1 && shift_night() == 5 &&
                shift_is_last_night() == 0 &&
                shift_minutes_elapsed() == 0 &&
                shift_budget_left() == 2040 && shift_budget_spent() == 0 &&
                shift_handled_total() == 25 && shift_spent_total() == 2960;

    /* Night 5 (0.21.0): template 21 22 23 24 25 26 27. IV electrical
       faults, clogged strainer, loose sensor hose, apartment leak,
       resident's closed valve and the neighbour's report. */
    shift_get_state(&got_ss);
    nights_ok = nights_ok && got_ss.defs[0] == 21 && got_ss.defs[1] == 22 &&
                got_ss.defs[2] == 23 && got_ss.defs[3] == 24 &&
                got_ss.defs[4] == 25 && got_ss.defs[5] == 26 &&
                got_ss.defs[6] == 27 &&
                strcmp(shift_task_title(0),
                       "1. ILMA ON TUKEVA (ASUNTO 5)") == 0 &&
                strcmp(shift_task_title(1),
                       "2. ILMANVAIHTO SEISOO (ASUNTO 11)") == 0 &&
                strcmp(shift_task_title(2),
                       "3. PATTERIT OVAT HAALEITA (ASUNTO 1)") == 0 &&
                strcmp(shift_task_title(3),
                       "4. ILMA TUNTUU TUKEVALTA (ASUNTO 7)") == 0 &&
                strcmp(shift_task_title(4),
                       "5. VETTA LATTIALLA (ASUNTO 4)") == 0 &&
                strcmp(shift_task_title(5),
                       "6. PATTERI ON KYLMAA (ASUNTO 6)") == 0 &&
                strcmp(shift_task_title(6),
                       "7. NAAPURIN ILMOITUS (ASUNTO 10)") == 0 &&
                shift_task_severe(0) == 1 && shift_task_severe(1) == 1 &&
                shift_task_severe(2) == 0 && shift_task_severe(3) == 0 &&
                shift_task_severe(4) == 1 && shift_task_severe(5) == 0 &&
                shift_task_severe(6) == 0 &&
                shift_report_minute(0) == 0 &&
                shift_report_minute(1) == 20 &&
                shift_report_minute(2) == 40 &&
                shift_report_minute(3) == 60 &&
                shift_report_minute(4) == 80 &&
                shift_report_minute(5) == 100 &&
                shift_report_minute(6) == 120 &&
                strcmp(shift_report_tone(5), "ASUKAS ITSE") == 0 &&
                strcmp(shift_report_tone(6), "NAAPURI") == 0 &&
                strcmp(shift_report_location(1),
                       "KELLARI, ILMANVAIHTOKONEHUONE") == 0 &&
                strcmp(shift_report_location(4),
                       "PORRASH. A, 2. KRS") == 0 &&
                strcmp(shift_report_location(5),
                       "PORRASH. A, 3. KRS") == 0 &&
                strcmp(shift_pro_name(0), "SAHKOMIES") == 0 &&
                shift_pro_base_price(0) == 190 &&
                shift_pro_work_minutes(0) == 60 &&
                strcmp(shift_pro_name(1), "SAHKOMIES") == 0 &&
                shift_pro_base_price(1) == 240 &&
                shift_pro_work_minutes(1) == 75 &&
                strcmp(shift_pro_name(2), "LVI-ASENTAJA") == 0 &&
                shift_pro_base_price(2) == 160 &&
                shift_pro_work_minutes(2) == 45 &&
                strcmp(shift_pro_name(3), "LVI-ASENTAJA") == 0 &&
                shift_pro_base_price(3) == 140 &&
                shift_pro_work_minutes(3) == 45 &&
                strcmp(shift_pro_name(4), "LVI-ASENTAJA") == 0 &&
                shift_pro_base_price(4) == 200 &&
                shift_pro_work_minutes(4) == 60 &&
                strcmp(shift_pro_name(5), "LVI-ASENTAJA") == 0 &&
                shift_pro_base_price(5) == 120 &&
                shift_pro_work_minutes(5) == 45 &&
                strcmp(shift_pro_name(6), "LVI-ASENTAJA") == 0 &&
                shift_pro_base_price(6) == 130 &&
                shift_pro_work_minutes(6) == 45 &&
                iv_fuse_blown() == 1 && iv_contactor_broken() == 1 &&
                iv_hose_loose() == 1 && iv_fan_running() == 0 &&
                iv_pressure_diff_pa() == 80 &&
                iv_auto_pressure_diff_pa() == 240 &&
                heating_strainer_clogged() == 1 &&
                heating_apartment_leak() == 1 &&
                heating_apt_valve_closed() == 6 &&
                heating_pump_running() == 1 &&
                heating_outdoor_temp() == SHIFT_WEATHER_START_C;
    shift_advance_minutes(120);
    nights_ok = nights_ok && shift_active_count() == 7 &&
                shift_pending_report() == 6;
    for (i = 0; i < 7; ++i)
        shift_ack_report(i);

    /* The neighbour calls back 15 minutes later; the second opening
       gives the updated line and closes the report. */
    shift_advance_minutes(14);
    nights_ok = nights_ok && shift_pending_report() == -1 &&
                strcmp(shift_report_line(6, 1),
                       "SOITAN UUDELLEEN, KUN SAAN HANET KIINNI.") == 0;
    shift_advance_minutes(1);
    nights_ok = nights_ok && shift_minutes_elapsed() == 135 &&
                shift_pending_report() == 6 &&
                strcmp(shift_report_line(6, 1),
                       "SOITTO UUDELLEEN: NAAPURI ON KUNNOSSA.") == 0;
    shift_ack_report(6);
    shift_get_state(&got_ss);
    nights_ok = nights_ok && shift_pending_report() == -1 &&
                got_ss.report_acked[6] == 2;
    shift_log_task(6, 0);
    nights_ok = nights_ok && shift_minutes_elapsed() == 136 &&
                shift_task_status(6) == SHIFT_TASK_DONE &&
                strcmp(shift_log_option_text(6, 0),
                       "TARKISTUS: EI VIKAA, PATTERIT LAMPIMIA.") == 0;

    /* Severe fault: a careful log alone is not enough; the status
       stays LOGGED and the note warns about the danger. */
    shift_log_task(1, 1);
    nights_ok = nights_ok && shift_minutes_elapsed() == 139 &&
                shift_task_status(1) == SHIFT_TASK_LOGGED &&
                shift_log_option_good(1, 1) == 1 &&
                strcmp(shift_task_status_text(1), "KIRJATTU") == 0;
    order_try = shift_order_do(1);
    nights_ok = nights_ok && order_try == 1 &&
                shift_order_price(1) == 240 &&
                shift_order_finish_minute(1) == 139 + 60 + 75 &&
                shift_budget_spent() == 240 && shift_budget_left() == 1800;

    /* Replace the IV fuse (5 min): task 1 is done, but the fan still
       waits for the contactor. */
    map_set_room(ROOM_VENT);
    nights_ok = nights_ok &&
                strcmp(world_object_line(world_object_at(8, 3), 0),
                       "KONE SEISOO. EI AANIA.") == 0 &&
                strcmp(world_object_line(world_object_at(8, 3), 1),
                       "SULAKE F1 ON PALANUT.") == 0 &&
                strcmp(world_object_action_label(world_object_at(8, 3)),
                       "VAIHDA SULAKE") == 0;
    restart_text = world_do_action(world_object_at(8, 3));
    nights_ok = nights_ok &&
                strcmp(restart_text,
                       "SULAKE VAIHDETTU. ILMAVAIHTO KAYNNISTYI.") == 0 &&
                iv_fuse_blown() == 0 && iv_contactor_broken() == 1 &&
                iv_fan_running() == 0 &&
                shift_minutes_elapsed() == 144 &&
                shift_task_status(0) == SHIFT_TASK_DONE &&
                shift_log_option_good(0, 0) == 1;
    shift_log_task(0, 0);
    nights_ok = nights_ok && shift_minutes_elapsed() == 145;

    /* Clean the strainer (10 min): flow and heat return to normal. */
    map_set_room(ROOM_HEAT);
    nights_ok = nights_ok &&
                strcmp(world_object_line(world_object_at(16, 1), 0),
                       "SIHTI ON TUKOSSA. VIRTAUS ON HEIKENTYNYT.") == 0 &&
                strcmp(world_object_action_label(world_object_at(16, 1)),
                       "PUHDISTA SIHTI") == 0;
    restart_text = world_do_action(world_object_at(16, 1));
    nights_ok = nights_ok &&
                strcmp(restart_text,
                       "SIHTI PUHDISTETTU. VIRTAUS PALAUTUI.") == 0 &&
                heating_strainer_clogged() == 0 &&
                heating_supply_temp() == 42 &&
                heating_return_temp() == 38 &&
                shift_minutes_elapsed() == 155 &&
                shift_task_status(2) == SHIFT_TASK_DONE &&
                shift_log_option_good(2, 0) == 1;
    shift_log_task(2, 0);
    nights_ok = nights_ok && shift_minutes_elapsed() == 156;

    /* While the contactor is broken the hose cannot be reached. */
    map_set_room(ROOM_VENT);
    nights_ok = nights_ok &&
                world_object_action_label(world_object_at(8, 3)) == 0;
    shift_advance_minutes(118);         /* elapsed 274: contactor done */
    nights_ok = nights_ok && shift_minutes_elapsed() == 274 &&
                shift_order_state(1) == SHIFT_ORDER_DONE &&
                shift_task_status(1) == SHIFT_TASK_PRO &&
                shift_pending_pro_event() == 1 &&
                iv_contactor_broken() == 0 && iv_fan_running() == 1 &&
                iv_pressure_diff_pa() == 80 &&
                iv_auto_pressure_diff_pa() == 240;
    shift_ack_pro_event(1);
    nights_ok = nights_ok &&
                strcmp(world_object_action_label(world_object_at(8, 3)),
                       "KIINNITA ANTURIN LETKU") == 0;
    restart_text = world_do_action(world_object_at(8, 3));
    nights_ok = nights_ok &&
                strcmp(restart_text,
                       "LETKU KIINNITETTY. PAINE-ERO 80 PA.") == 0 &&
                iv_hose_loose() == 0 &&
                iv_auto_pressure_diff_pa() == 80 &&
                shift_minutes_elapsed() == 279 &&
                shift_task_status(3) == SHIFT_TASK_DONE &&
                shift_log_option_good(3, 0) == 1;
    shift_log_task(3, 0);
    nights_ok = nights_ok && shift_minutes_elapsed() == 280;

    /* Close the apartment main valve (5 min): the leak stops. */
    map_set_room(ROOM_APT4);
    nights_ok = nights_ok &&
                strcmp(world_object_line(world_object_at(18, 1), 0),
                       "KYLPYHUONEESSA ON VETTA LATTIALLA.") == 0 &&
                strcmp(world_object_action_label(world_object_at(18, 1)),
                       "SULJE PAANEVENTTIILI") == 0;
    restart_text = world_do_action(world_object_at(18, 1));
    nights_ok = nights_ok &&
                strcmp(restart_text,
                       "PAANEVENTTIILI SULJETTU. VUOTO LAKKASI.") == 0 &&
                heating_apartment_leak() == 0 &&
                shift_minutes_elapsed() == 285 &&
                shift_task_status(4) == SHIFT_TASK_DONE &&
                shift_log_option_good(4, 0) == 1;
    shift_log_task(4, 0);
    nights_ok = nights_ok && shift_minutes_elapsed() == 286;

    /* Open the resident's own radiator valve in apartment 6 (5 min). */
    map_set_room(ROOM_APT6);
    nights_ok = nights_ok &&
                heating_apt_valve_closed() == 6 &&
                heating_apartment_radiator_temp(6) == 22 &&
                heating_apartment_radiator_temp(5) > 22 &&
                strcmp(world_object_line(world_object_at(17, 1), 0),
                       "PATTERI ON KYLMAA.") == 0 &&
                strcmp(world_object_line(world_object_at(17, 1), 1),
                       "PATTERIVENTTIILI ON KIINNI.") == 0 &&
                strcmp(world_object_action_label(world_object_at(17, 1)),
                       "AVAA PATTERIVENTTIILI") == 0;
    restart_text = world_do_action(world_object_at(17, 1));
    nights_ok = nights_ok &&
                strcmp(restart_text,
                       "VENTTIILI AVATTU. PATTERI ALKAA LAMMETA.") == 0 &&
                heating_apt_valve_closed() == 0 &&
                heating_apartment_radiator_temp(6) ==
                    heating_network_radiator_temp() &&
                shift_minutes_elapsed() == 291 &&
                shift_task_status(5) == SHIFT_TASK_DONE &&
                shift_log_option_good(5, 0) == 1;
    shift_log_task(5, 0);
    nights_ok = nights_ok && shift_minutes_elapsed() == 292;

    /* All seven tasks handled on night 5: campaign totals 32/46 and the
       campaign continues to night 6. */
    shift_finish_night();
    nights_ok = nights_ok && shift_handled_total() == 32 &&
                shift_best_night_handled() == 7 &&
                shift_spent_total() == 3200 && shift_budget_left() == 1800 &&
                shift_is_last_night() == 0 &&
                shift_task_consequence(0) == SHIFT_CONS_NONE &&
                shift_task_consequence(1) == SHIFT_CONS_NONE &&
                shift_task_consequence(4) == SHIFT_CONS_NONE &&
                strcmp(shift_campaign_grade_text(),
                       "KAMPANJA MENI KOHTUULLISESTI.") == 0 &&
                shift_campaign_tasks() == 46;
    shift_finish_night();
    night_try = shift_next_night();
    nights_ok = nights_ok && night_try == 1 && shift_night() == 6 &&
                shift_is_last_night() == 0 &&
                shift_minutes_elapsed() == 0 &&
                shift_nights_played() == 7 &&
                shift_budget_available() == 2800 &&
                shift_budget_left() == 2800 && shift_budget_spent() == 0 &&
                shift_handled_total() == 32 && shift_spent_total() == 3200;

    /* Night 6 (0.22.0): sensor and wiring faults. Template
       28 29 30 0 10 23 27. */
    shift_get_state(&got_ss);
    nights_ok = nights_ok && got_ss.defs[0] == 28 && got_ss.defs[1] == 29 &&
                got_ss.defs[2] == 30 && got_ss.defs[3] == 0 &&
                got_ss.defs[4] == 10 && got_ss.defs[5] == 23 &&
                got_ss.defs[6] == 27 &&
                strcmp(shift_task_title(0),
                       "1. PATTERIT HEHKUVAT (ASUNTO 8)") == 0 &&
                strcmp(shift_task_title(1),
                       "2. ILMA TUNTUU TUKEVALTA (ASUNTO 9)") == 0 &&
                strcmp(shift_task_title(2),
                       "3. PATTERIT OVAT HAALEITA (ASUNTO 2)") == 0 &&
                strcmp(shift_task_title(3),
                       "4. PATTERI ON KYLMA (ASUNTO 12)") == 0 &&
                strcmp(shift_task_title(4),
                       "5. PUMPPU SEISOO (ASUNTO 4)") == 0 &&
                strcmp(shift_task_title(5),
                       "6. PATTERIT OVAT HAALEITA (ASUNTO 1)") == 0 &&
                strcmp(shift_task_title(6),
                       "7. NAAPURIN ILMOITUS (ASUNTO 10)") == 0 &&
                shift_task_urgency(0) == SHIFT_URG_NORMAL &&
                shift_task_urgency(1) == SHIFT_URG_NORMAL &&
                shift_task_urgency(2) == SHIFT_URG_URGENT &&
                shift_task_urgency(3) == SHIFT_URG_NORMAL &&
                shift_task_urgency(4) == SHIFT_URG_URGENT &&
                shift_task_urgency(5) == SHIFT_URG_URGENT &&
                shift_task_urgency(6) == SHIFT_URG_NORMAL &&
                shift_task_severe(0) == 0 && shift_task_severe(1) == 0 &&
                shift_task_severe(2) == 0 && shift_task_severe(3) == 0 &&
                shift_task_severe(4) == 0 && shift_task_severe(5) == 0 &&
                shift_task_severe(6) == 0 &&
                shift_report_minute(0) == 40 &&
                shift_report_minute(1) == 80 &&
                shift_report_minute(2) == 100 &&
                shift_report_minute(3) == 0 &&
                shift_report_minute(4) == 45 &&
                shift_report_minute(5) == 40 &&
                shift_report_minute(6) == 120 &&
                strcmp(shift_pro_name(0), "AUTOMAATIOASENTAJA") == 0 &&
                shift_pro_base_price(0) == 150 &&
                shift_pro_work_minutes(0) == 60 &&
                strcmp(shift_pro_name(1), "LVI-ASENTAJA") == 0 &&
                shift_pro_base_price(1) == 140 &&
                shift_pro_work_minutes(1) == 45 &&
                strcmp(shift_pro_name(2), "LVI-ASENTAJA") == 0 &&
                shift_pro_base_price(2) == 190 &&
                shift_pro_work_minutes(2) == 90 &&
                heating_return_sensor_mode() == 3 &&
                heating_return_wire_fault() == 1 &&
                heating_auto_return_temp() == 0 &&
                heating_auto_supply_target() == 80 &&
                heating_pump_running() == 0 &&
                heating_strainer_clogged() == 1 &&
                heating_radiator_valve_open() == 0 &&
                iv_pressure_sensor_fault() == 1 &&
                iv_filter_clogged() == 0 && iv_hose_loose() == 0 &&
                iv_fan_running() == 1 && iv_pressure_diff_pa() == 80 &&
                iv_auto_pressure_diff_pa() == 240 &&
                heating_pressure_sensor_fault() == 1 &&
                heating_pressure_sensor_mode() == 2 &&
                heating_pressure_dbar() == 7 &&
                heating_auto_pressure_dbar() == 14 &&
                heating_auto_pressure_alarm() == 0 &&
                shift_task_room(0) == ROOM_HEAT &&
                shift_task_room(1) == ROOM_VENT &&
                shift_task_room(2) == ROOM_HEAT &&
                shift_task_room(3) == ROOM_APT12 &&
                shift_task_room(4) == ROOM_HEAT &&
                shift_task_room(5) == ROOM_HEAT &&
                shift_task_room(6) == ROOM_APT10 &&
                shift_task_room(7) == -1;
    sensor_note = 0;
    for (i = 0; i < shift_note_count(); ++i) {
        if (strcmp(shift_note_text(i),
                   "PALUUVEDEN ANTURIN JOHDINVIKA: AUTOMAATIO NAYTTAA 0 C.") == 0)
            ++sensor_note;
        if (strcmp(shift_note_text(i),
                   "ILMANVAIHDON PAINE-EROANTURI ON VIALLINEN.") == 0)
            ++sensor_note;
        if (strcmp(shift_note_text(i),
                   "PAINEANTURI VIALLINEN: AUTOMAATIO 1.4 BAR, MITTARI 0.7 BAR.") == 0)
            ++sensor_note;
    }
    nights_ok = nights_ok && sensor_note == 3;
    map_set_room(ROOM_VENT);
    nights_ok = nights_ok &&
                strcmp(world_object_line(world_object_at(8, 3), 0),
                       "KONE KAYNNISSA. AUTOMAATIO HALYTTAA.") == 0 &&
                strcmp(world_object_line(world_object_at(8, 3), 1),
                       "PAINE-ERO 240 PA. SUODATIN PUHDAS, LETKU KIINNI.") == 0 &&
                world_object_action_label(world_object_at(8, 3)) == 0;
    shift_advance_minutes(120);
    for (i = 0; i < 6; ++i)
        shift_ack_report(i);
    nights_ok = nights_ok && shift_pending_report() == 6;
    shift_advance_minutes(15);         /* 135: neighbour calls back */
    nights_ok = nights_ok && shift_minutes_elapsed() == 135 &&
                shift_pending_report() == 6;
    shift_ack_report(6);

    /* Self-fixes: open the radiator valve (5 min), restart the pump
       (5 min), clean the strainer (10 min), check the false alarm. */
    map_set_room(ROOM_APT12);
    nights_ok = nights_ok &&
                strcmp(world_object_action_label(world_object_at(2, 1)),
                       "AVAA PATTERIVENTTIILI") == 0;
    restart_text = world_do_action(world_object_at(2, 1));
    nights_ok = nights_ok &&
                strcmp(restart_text,
                       "VENTTIILI AVATTU. PATTERI ALKAA LAMMETA.") == 0 &&
                heating_radiator_valve_open() == 1 &&
                shift_minutes_elapsed() == 140 &&
                shift_task_status(3) == SHIFT_TASK_DONE;
    map_set_room(ROOM_HEAT);
    nights_ok = nights_ok &&
                strcmp(world_object_action_label(world_object_at(17, 1)),
                       "KAYNNISTA PUMPPU") == 0;
    restart_text = world_do_action(world_object_at(17, 1));
    nights_ok = nights_ok &&
                strcmp(restart_text,
                       "PUMPPU KAYNNISTYI UUDELLEEN.") == 0 &&
                heating_pump_running() == 1 &&
                shift_minutes_elapsed() == 145 &&
                shift_task_status(4) == SHIFT_TASK_DONE;
    nights_ok = nights_ok &&
                strcmp(world_object_action_label(world_object_at(16, 1)),
                       "PUHDISTA SIHTI") == 0;
    restart_text = world_do_action(world_object_at(16, 1));
    nights_ok = nights_ok &&
                strcmp(restart_text,
                       "SIHTI PUHDISTETTU. VIRTAUS PALAUTUI.") == 0 &&
                heating_strainer_clogged() == 0 &&
                shift_minutes_elapsed() == 155 &&
                shift_task_status(5) == SHIFT_TASK_DONE;
    shift_log_task(3, 0);
    shift_log_task(4, 0);
    shift_log_task(5, 0);
    shift_log_task(6, 0);
    nights_ok = nights_ok && shift_minutes_elapsed() == 159 &&
                shift_task_status(3) == SHIFT_TASK_DONE &&
                shift_task_status(4) == SHIFT_TASK_DONE &&
                shift_task_status(5) == SHIFT_TASK_DONE &&
                shift_task_status(6) == SHIFT_TASK_DONE &&
                shift_log_option_good(6, 0) == 1;

    /* Three professionals: 150 + 140 + 190 = 480 EUR. */
    shift_log_task(0, 1);
    shift_log_task(1, 1);
    shift_log_task(2, 1);
    nights_ok = nights_ok && shift_minutes_elapsed() == 168 &&
                strcmp(shift_log_option_text(0, 1),
                       "AUTOMAATIO NAYTTAA PALUUVETTA 0 C, MITTARI 72 C. JOHDINVIKA. TILAA AUTOMAATIOASENTAJA.") == 0 &&
                strcmp(shift_log_option_text(1, 0),
                       "PAINE-EROANTURI NAYTTAA 240 PA, SUODATIN PUHDAS.") == 0 &&
                strcmp(shift_log_option_text(2, 0),
                       "AUTOMAATIO 1.4 BAR, MITTARI 0.7 BAR.") == 0;
    order_try = shift_order_do(0);
    nights_ok = nights_ok && order_try == 1 &&
                shift_order_price(0) == 150 &&
                shift_order_finish_minute(0) == 168 + 60 + 60;
    order_try = shift_order_do(1);
    nights_ok = nights_ok && order_try == 1 &&
                shift_order_price(1) == 140 &&
                shift_order_finish_minute(1) == 168 + 60 + 45;
    order_try = shift_order_do(2);
    nights_ok = nights_ok && order_try == 1 &&
                shift_order_price(2) == 190 &&
                shift_order_finish_minute(2) == 168 + 60 + 90 &&
                shift_budget_spent() == 480 && shift_budget_left() == 2320;
    shift_advance_minutes(105);         /* 273: IV sensor replaced */
    nights_ok = nights_ok && shift_minutes_elapsed() == 273 &&
                shift_order_state(1) == SHIFT_ORDER_DONE &&
                shift_task_status(1) == SHIFT_TASK_PRO &&
                iv_pressure_sensor_fault() == 0 &&
                iv_auto_pressure_diff_pa() == 80 &&
                iv_pressure_diff_pa() == 80 &&
                iv_fan_running() == 1 &&
                heating_return_sensor_mode() == 3 &&
                heating_auto_supply_target() == 80 &&
                heating_auto_return_temp() == 0 &&
                heating_auto_supply_temp() == 56 &&
                heating_supply_temp() == 56 && heating_return_temp() == 54 &&
                heating_valve_position() == 81 &&
                heating_energy_power_kw() == 31 &&
                heating_primary_flow_dl_h() == 6 &&
                heating_pressure_dbar() == 7 &&
                heating_auto_pressure_dbar() == 14 &&
                heating_auto_pressure_alarm() == 0 &&
                shift_order_state(0) == SHIFT_ORDER_ACTIVE &&
                shift_order_state(2) == SHIFT_ORDER_ACTIVE;
    shift_ack_pro_event(1);
    shift_advance_minutes(15);          /* 288: return sensor fixed */
    nights_ok = nights_ok && shift_minutes_elapsed() == 288 &&
                shift_order_state(0) == SHIFT_ORDER_DONE &&
                shift_task_status(0) == SHIFT_TASK_PRO &&
                heating_return_sensor_mode() == 0 &&
                heating_return_wire_fault() == 0 &&
                heating_auto_return_temp() == 32 &&
                heating_auto_supply_target() == 43 &&
                heating_supply_temp() == 34 && heating_return_temp() == 32 &&
                heating_auto_supply_temp() == 34 &&
                heating_pressure_sensor_mode() == 2 &&
                heating_auto_pressure_dbar() == 14 &&
                heating_auto_pressure_alarm() == 0 &&
                shift_order_state(2) == SHIFT_ORDER_ACTIVE;
    shift_ack_pro_event(0);
    shift_advance_minutes(30);          /* 318: pressure sensor fixed */
    nights_ok = nights_ok && shift_minutes_elapsed() == 318 &&
                shift_order_state(2) == SHIFT_ORDER_DONE &&
                shift_task_status(2) == SHIFT_TASK_PRO &&
                heating_pressure_sensor_fault() == 0 &&
                heating_pressure_sensor_mode() == 0 &&
                heating_pressure_dbar() == 14 &&
                heating_auto_pressure_dbar() == 14 &&
                heating_auto_pressure_alarm() == 0 &&
                heating_auto_outdoor_temp() == -9 &&
                heating_supply_temp() == 45 && heating_return_temp() == 41 &&
                heating_valve_position() == 9 &&
                heating_energy_power_kw() == 58 &&
                heating_primary_flow_dl_h() == 11 &&
                shift_task_status(0) == SHIFT_TASK_PRO &&
                shift_task_status(1) == SHIFT_TASK_PRO &&
                shift_task_status(2) == SHIFT_TASK_PRO &&
                shift_task_status(3) == SHIFT_TASK_DONE &&
                shift_task_status(4) == SHIFT_TASK_DONE &&
                shift_task_status(5) == SHIFT_TASK_DONE &&
                shift_task_status(6) == SHIFT_TASK_DONE;
    shift_ack_pro_event(2);
    nights_ok = nights_ok && shift_pending_pro_event() == -1;

    /* Night 6 done: 39/46 tasks. The campaign continues to night 7
       (0.23.0). */
    shift_finish_night();
    nights_ok = nights_ok && shift_handled_total() == 39 &&
                shift_best_night_handled() == 7 &&
                shift_spent_total() == 3680 && shift_budget_left() == 2320 &&
                shift_is_last_night() == 0 &&
                strcmp(shift_campaign_grade_text(),
                       "KAMPANJA HOIDETTU HYVIN.") == 0 &&
                shift_campaign_tasks() == 46;
    shift_finish_night();
    night_try = shift_next_night();
    nights_ok = nights_ok && night_try == 1 && shift_night() == 7 &&
                shift_is_last_night() == 1 &&
                shift_minutes_elapsed() == 0 &&
                shift_budget_available() == 3320 &&
                shift_budget_left() == 3320 && shift_budget_spent() == 0 &&
                shift_handled_total() == 39 && shift_spent_total() == 3680;
    shift_get_state(&got_ss);
    nights_ok = nights_ok && got_ss.defs[0] == 31 && got_ss.defs[1] == 32 &&
                got_ss.defs[2] == 33 && got_ss.defs[3] == 34 &&
                got_ss.defs[4] == 35 && got_ss.defs[5] == 0 &&
                got_ss.defs[6] == 23 &&
                heating_apt_radiator_air() == 3 &&
                world_stair_lamp_burnt() == 1 &&
                heating_dhw_pump_stopped() == 1 &&
                world_apt_fuse_blown() == 1 &&
                heating_radiator_valve_open() == 0 &&
                heating_strainer_clogged() == 1;
    shift_finish_night();
    night_try = shift_next_night();
    nights_ok = nights_ok && night_try == 0 && shift_night() == 7 &&
                shift_handled_total() == 39 && shift_spent_total() == 3680 &&
                shift_is_last_night() == 1 &&
                shift_campaign_grade_text()[0] != 0;
    
    /* U1-U8 standalone heating checks. */
    heating_init();
    heating_set_valve_stuck(1);
    nights_ok = nights_ok && heating_valve_stuck() == 1 &&
                heating_auto_supply_target() == 42 &&
                heating_auto_supply_temp() == 22 &&
                heating_supply_temp() == 22 && heating_return_temp() == 22 &&
                heating_valve_position() == 0 &&
                heating_energy_power_kw() == 0 &&
                heating_primary_flow_dl_h() == 0 &&
                heating_pump_running() == 1 &&
                heating_pressure_dbar() == 14;
    heating_set_valve_stuck(0);
    nights_ok = nights_ok && heating_supply_temp() == 42 &&
                heating_return_temp() == 38 &&
                heating_valve_position() == 9;

    heating_init();
    heating_set_return_sensor_fault(1);
    heating_open_radiator_valve();
    nights_ok = nights_ok && heating_return_sensor_fault() == 1 &&
                heating_auto_return_temp() == 45 &&
                heating_auto_supply_target() == 35 &&
                heating_auto_supply_temp() == 35 &&
                heating_supply_temp() == 35 && heating_return_temp() == 31 &&
                heating_valve_position() == 15 &&
                heating_auto_valve_position() == 15 &&
                heating_energy_power_kw() == 50 &&
                heating_primary_flow_dl_h() == 11 &&
                heating_radiator_temp() == 33;
    heating_set_return_sensor_fault(0);
    nights_ok = nights_ok && heating_return_sensor_fault() == 0 &&
                heating_auto_return_temp() == 38 &&
                heating_auto_supply_target() == 42 &&
                heating_supply_temp() == 42 && heating_return_temp() == 38;

    heating_init();
    heating_set_outdoor_sensor_mode(2);
    nights_ok = nights_ok && heating_outdoor_sensor_fault() == 1 &&
                heating_outdoor_sensor_mode() == 2 &&
                heating_auto_outdoor_temp() == -25 &&
                heating_auto_supply_target() == 58 &&
                heating_auto_supply_temp() == 58 &&
                heating_supply_temp() == 58 && heating_return_temp() == 54 &&
                heating_valve_position() == 9 &&
                heating_energy_power_kw() == 50 &&
                heating_primary_flow_dl_h() == 11;
    heating_open_radiator_valve();
    nights_ok = nights_ok && heating_radiator_temp() == 56;
    heating_set_outdoor_sensor_mode(1);
    nights_ok = nights_ok && heating_auto_outdoor_temp() == 10 &&
                heating_auto_supply_target() == 30 &&
                heating_supply_temp() == 30;

    heating_init();
    heating_set_dhw_sensor_mode(2);
    nights_ok = nights_ok && heating_dhw_sensor_fault() == 1 &&
                heating_dhw_sensor_mode() == 2 &&
                heating_auto_dhw_temp() == 22 && heating_dhw_temp() == 75 &&
                heating_dhw_target_temp() == 58 &&
                heating_supply_temp() == 42 && heating_return_temp() == 38;
    heating_set_dhw_sensor_mode(0);
    nights_ok = nights_ok && heating_dhw_temp() == 58 &&
                heating_auto_dhw_temp() == 58;
    heating_set_dhw_sensor_mode(1);
    nights_ok = nights_ok &&                 heating_auto_dhw_temp() == 58 &&
                heating_dhw_temp() == 22;

    /* U5 pump stopped: no circulation or heat; restart returns it. */
    heating_init();
    heating_set_pump_stopped(1);
    nights_ok = nights_ok && heating_pump_running() == 0 &&
                heating_pump_noise() == 0 &&
                heating_auto_supply_target() == 42 &&
                heating_supply_temp() == 22 && heating_return_temp() == 22 &&
                heating_energy_power_kw() == 0 &&
                heating_primary_flow_dl_h() == 0 &&
                heating_pump_temp() == 22 &&
                heating_network_radiator_temp() == 22 &&
                heating_restart_pump() == 1 &&
                heating_pump_running() == 1 &&
                heating_supply_temp() == 42 && heating_return_temp() == 38 &&
                heating_restart_pump() == 0;

    /* U6 return sensor stuck at 25 C raises the target to 55 C. */
    heating_init();
    heating_set_return_sensor_mode(2);
    heating_open_radiator_valve();
    nights_ok = nights_ok && heating_return_sensor_fault() == 1 &&
                heating_return_sensor_mode() == 2 &&
                heating_auto_return_temp() == 25 &&
                heating_auto_supply_target() == 55 &&
                heating_auto_supply_temp() == 55 &&
                heating_supply_temp() == 55 && heating_return_temp() == 51 &&
                heating_valve_position() == 9 &&
                heating_auto_valve_position() == 9 &&
                heating_energy_power_kw() == 50 &&
                heating_primary_flow_dl_h() == 11 &&
                heating_radiator_temp() == 53;
    heating_set_return_sensor_mode(0);
    nights_ok = nights_ok && heating_auto_return_temp() == 38 &&
                heating_auto_supply_target() == 42 &&
                heating_supply_temp() == 42 && heating_return_temp() == 38;

    /* U7 hot water sensor stuck at 45 C: real water is 75 C. */
    heating_init();
    heating_set_dhw_sensor_mode(3);
    nights_ok = nights_ok && heating_dhw_sensor_fault() == 1 &&
                heating_dhw_sensor_mode() == 3 &&
                heating_auto_dhw_temp() == 45 && heating_dhw_temp() == 75 &&
                heating_dhw_target_temp() == 58 &&
                heating_supply_temp() == 42 && heating_return_temp() == 38;
    heating_set_dhw_sensor_mode(0);
    nights_ok = nights_ok && heating_auto_dhw_temp() == 58 &&
                heating_dhw_temp() == 58;

    /* U8 supply sensor stuck at 60 C: the automation closes the valve
       and real supply falls to 22 C while the display shows 60 C. */
    heating_init();
    heating_set_supply_sensor_mode(2);
    nights_ok = nights_ok && heating_supply_sensor_fault() == 1 &&
                heating_supply_sensor_mode() == 2 &&
                heating_auto_supply_temp() == 60 &&
                heating_auto_supply_target() == 42 &&
                heating_supply_temp() == 22 && heating_return_temp() == 22 &&
                heating_valve_position() == 0 &&
                heating_energy_power_kw() == 0 &&
                heating_primary_flow_dl_h() == 0 &&
                heating_pump_running() == 1;
    heating_set_supply_sensor_mode(0);
    nights_ok = nights_ok && heating_auto_supply_temp() == 42 &&
                heating_supply_temp() == 42 && heating_return_temp() == 38;

    /* 0.22.0 sensor phase 3: return sensor wiring fault (mode 3, the
       automation reads 0 C) raises the target to the maximum. */
    heating_init();
    heating_set_return_sensor_mode(3);
    heating_open_radiator_valve();
    nights_ok = nights_ok && heating_return_sensor_mode() == 3 &&
                heating_return_wire_fault() == 1 &&
                heating_return_sensor_fault() == 1 &&
                heating_auto_return_temp() == 0 &&
                heating_auto_supply_target() == 80 &&
                heating_auto_supply_temp() == 80 &&
                heating_supply_temp() == 80 && heating_return_temp() == 76 &&
                heating_valve_position() == 9 &&
                heating_auto_valve_position() == 9 &&
                heating_energy_power_kw() == 50 &&
                heating_primary_flow_dl_h() == 11 &&
                heating_radiator_temp() == 78 &&
                strcmp(world_measure_pipes(),
                       "MITTAUS: MENOVESI 80 C PALUUVESI 76 C") == 0;
    heating_set_return_sensor_mode(0);
    nights_ok = nights_ok && heating_return_wire_fault() == 0 &&
                heating_return_sensor_fault() == 0 &&
                heating_auto_return_temp() == 38 &&
                heating_auto_supply_target() == 42 &&
                heating_supply_temp() == 42 && heating_return_temp() == 38 &&
                heating_valve_position() == 9;

    /* Pressure sensor mode 2 hides low pressure: the automation reads
       1.4 bar with no alarm while the true pressure is 0.7 bar. */
    heating_init();
    heating_set_pressure_sensor_mode(2);
    nights_ok = nights_ok && heating_pressure_sensor_fault() == 1 &&
                heating_pressure_sensor_mode() == 2 &&
                heating_pressure_dbar() == 7 &&
                heating_auto_pressure_dbar() == 14 &&
                heating_auto_pressure_alarm() == 0 &&
                heating_supply_temp() == 34 && heating_return_temp() == 32 &&
                heating_valve_position() == 33 &&
                heating_auto_supply_target() == 42 &&
                heating_auto_supply_temp() == 34 &&
                heating_energy_power_kw() == 30 &&
                heating_primary_flow_dl_h() == 6 &&
                strcmp(world_measure_pipes(),
                       "MITTAUS: MENOVESI 34 C PALUUVESI 32 C") == 0;
    heating_set_pressure_sensor_mode(0);
    nights_ok = nights_ok && heating_pressure_sensor_fault() == 0 &&
                heating_pressure_dbar() == 14 &&
                heating_auto_pressure_dbar() == 14 &&
                heating_supply_temp() == 42 && heating_return_temp() == 38 &&
                heating_valve_position() == 9;
    heating_set_pressure_sensor_mode(1);
    nights_ok = nights_ok && heating_pressure_sensor_fault() == 1 &&
                heating_auto_pressure_dbar() == 7 &&
                heating_auto_pressure_alarm() == 1 &&
                heating_valve_position() == 0;
    heating_set_pressure_sensor_mode(0);

    /* IV pressure difference sensor fault: filter clean and hose
       attached, true difference 80 Pa, automation reads 240 Pa. */
    iv_init();
    iv_set_pressure_sensor_fault(1);
    nights_ok = nights_ok && iv_pressure_sensor_fault() == 1 &&
                iv_filter_clogged() == 0 && iv_hose_loose() == 0 &&
                iv_fan_running() == 1 && iv_pressure_diff_pa() == 80 &&
                iv_auto_pressure_diff_pa() == 240;
    iv_set_pressure_sensor_fault(0);
    nights_ok = nights_ok && iv_pressure_sensor_fault() == 0 &&
                iv_auto_pressure_diff_pa() == 80;
    iv_init();

    /* 0.22.0 floor map: visited rooms are tracked per room bit and a
       room is not marked visited by map_set_room alone. */
    map_reset_visited();
    map_set_room(ROOM_APT5);
    nights_ok = nights_ok && map_visited_count() == 0 &&
                map_visited_mask() == 0UL &&
                map_room_visited(ROOM_APT5) == 0 &&
                map_room_visited(-1) == 0 &&
                map_room_visited(ROOM_COUNT) == 0;
    map_visit_room(ROOM_HEAT);
    map_visit_room(ROOM_HEAT);
    map_visit_room(ROOM_VENT);
    map_visit_room(-1);
    map_visit_room(ROOM_COUNT);
    nights_ok = nights_ok && map_visited_count() == 2 &&
                map_room_visited(ROOM_HEAT) == 1 &&
                map_room_visited(ROOM_VENT) == 1 &&
                map_room_visited(ROOM_APT5) == 0 &&
                map_visited_mask() == ((1UL << ROOM_HEAT) | (1UL << ROOM_VENT));
    nights_ok = nights_ok && map_set_visited_mask(1UL << ROOM_APT1) == 1 &&
                map_visited_count() == 1 &&
                map_room_visited(ROOM_APT1) == 1 &&
                map_room_visited(ROOM_HEAT) == 0;
    nights_ok = nights_ok && map_set_visited_mask(1UL << ROOM_COUNT) == 0 &&
                map_visited_count() == 1 &&
                map_room_visited(ROOM_APT1) == 1;
    map_reset_visited();
    nights_ok = nights_ok && map_visited_count() == 0 &&
                map_visited_mask() == 0UL;

    /* Task rooms for the map: night 1 defaults and empty slot. */
    shift_set_start_night(1);
    shift_init();
    nights_ok = nights_ok && shift_task_room(0) == ROOM_APT12 &&
                shift_task_room(1) == ROOM_HEAT &&
                shift_task_room(5) == ROOM_HEAT &&
                shift_task_room(6) == -1 && shift_task_room(7) == -1 &&
                shift_task_room(-1) == -1;

    /* 0.20.0: new standalone behaviours, tools, difficulty, worsening,
       save v2 with slots and backup, version 1 fixture and stats. */
    extra_ok = (shift_task_count() == 7 && SHIFT_NIGHTS == 7 &&
                SHIFT_DEF_COUNT == 36 && SHIFT_CAMPAIGN_TASKS == 46 &&
                shift_campaign_tasks() == 46 && shift_nights_played() == 7);

    /* Leaking radiator valve: the radiator heats and leaks until the
       player closes the valve (5 minutes). */
    heating_init();
    heating_set_radiator_valve_open(1);
    heating_set_radiator_leak(1);
    map_set_room(ROOM_APT12);
    extra_ok = extra_ok &&
        heating_radiator_leak() == 1 && heating_radiator_heats() == 1 &&
        heating_radiator_temp() == 40 &&
        strcmp(world_object_line(world_object_at(2, 1), 0),
               "PATTERI ON LAMMIN. VENTTIILI VUOTAA.") == 0 &&
        strcmp(world_object_line(world_object_at(2, 1), 1),
               "LATTIALLA ON VETTA. SULJE VENTTIILI.") == 0 &&
        strcmp(world_object_action_label(world_object_at(2, 1)),
               "SULJE PATTERIVENTTIILI") == 0;
    shift_init();
    heating_set_radiator_valve_open(1);
    heating_set_radiator_leak(1);
    restart_text = world_do_action(world_object_at(2, 1));
    extra_ok = extra_ok &&
        strcmp(restart_text, "VENTTIILI SULJETTU. VUOTO LAKKASI.") == 0 &&
        heating_radiator_leak() == 0 &&
        heating_radiator_valve_open() == 0 &&
        shift_minutes_elapsed() == 5 &&
        strcmp(world_object_action_label(world_object_at(2, 1)),
               "AVAA PATTERIVENTTIILI") == 0;

    /* Pressure sensor fault: the automation reads 0.7 bar and alarms
       while the true pressure is 1.4 bar; the valve is closed. */
    heating_init();
    heating_set_pressure_sensor_fault(1);
    extra_ok = extra_ok &&
        heating_pressure_sensor_fault() == 1 &&
        heating_auto_pressure_dbar() == 7 &&
        heating_auto_pressure_alarm() == 1 &&
        heating_pressure_dbar() == 14 &&
        heating_auto_valve_position() == 0 &&
        heating_valve_position() == 0 &&
        heating_supply_temp() == 22 && heating_return_temp() == 22 &&
        heating_pump_running() == 1;
    heating_set_pressure_sensor_fault(0);
    extra_ok = extra_ok &&
        heating_auto_pressure_dbar() == 14 &&
        heating_auto_pressure_alarm() == 0 &&
        heating_valve_position() == 9 &&
        heating_supply_temp() == 42 && heating_return_temp() == 38;

    /* Flow switch fault: the pump runs but the automation reads
       "pump stopped". */
    heating_init();
    heating_set_flow_switch_fault(1);
    extra_ok = extra_ok &&
        heating_flow_switch_fault() == 1 &&
        heating_pump_running() == 1 &&
        heating_auto_pump_running() == 0 &&
        heating_supply_temp() == 42 && heating_return_temp() == 38 &&
        heating_valve_position() == 9 &&
        heating_auto_supply_temp() == 42;
    heating_set_flow_switch_fault(0);
    extra_ok = extra_ok && heating_auto_pump_running() == 1;

    /* Supply sensor wiring fault: the automation reads 0 C, closes the
       valve and the true network cools to 22 C. */
    heating_init();
    heating_set_supply_wire_fault(1);
    extra_ok = extra_ok &&
        heating_supply_wire_fault() == 1 &&
        heating_auto_supply_temp() == 0 &&
        heating_auto_valve_position() == 0 &&
        heating_auto_supply_target() == 42 &&
        heating_supply_temp() == 22 && heating_return_temp() == 22 &&
        heating_pump_running() == 1;
    heating_set_supply_wire_fault(0);
    extra_ok = extra_ok &&
        heating_auto_supply_temp() == 42 &&
        heating_valve_position() == 9 &&
        heating_supply_temp() == 42 && heating_return_temp() == 38;

    /* Tripped motor protection: the pump stops, the pump panel restart
       fails and the electrical room reset (5 min) starts the pump. */
    heating_init();
    heating_set_motor_tripped(1);
    extra_ok = extra_ok &&
        heating_motor_tripped() == 1 && heating_pump_running() == 0 &&
        heating_supply_temp() == 22 && heating_return_temp() == 22 &&
        heating_restart_pump() == 0 &&
        heating_auto_pump_running() == 0;
    map_set_room(ROOM_HEAT);
    extra_ok = extra_ok &&
        strcmp(world_object_line(world_object_at(17, 1), 0),
               "SEISOO.") == 0 &&
        strcmp(world_object_action_label(world_object_at(17, 1)),
               "KAYNNISTA PUMPPU") == 0 &&
        strcmp(world_do_action(world_object_at(17, 1)),
               "PUMPPU EI KAYNNISTY. TARKISTA SAHKOPAAKESKUS.") == 0 &&
        heating_pump_running() == 0;
    map_set_room(ROOM_ELECTRIC);
    extra_ok = extra_ok &&
        strcmp(world_object_line(world_object_at(5, 2), 1),
               "MOOTTORINSUOJA ON LAUENNUT.") == 0 &&
        strcmp(world_object_action_label(world_object_at(5, 2)),
               "PALAUTA MOOTTORINSUOJA") == 0;
    restart_text = world_do_action(world_object_at(5, 2));
    extra_ok = extra_ok &&
        strcmp(restart_text,
               "MOOTTORINSUOJA PALAUTETTU. PUMPPU KAYNNISTYI.") == 0 &&
        heating_motor_tripped() == 0 &&
        heating_pump_running() == 1 &&
        heating_supply_temp() == 42 && heating_return_temp() == 38 &&
        strcmp(world_object_line(world_object_at(5, 2), 1),
               "EI HAVAINTOJA. EI TOIMENPITEITA.") == 0;

    /* Ventilation filter: 240 Pa when clogged, 80 Pa when clean. The
       filter change takes 10 minutes. */
    iv_init();
    extra_ok = extra_ok && iv_filter_clogged() == 0 &&
               iv_pressure_diff_pa() == 80;
    shift_init();
    iv_set_filter_clogged(1);
    map_set_room(ROOM_VENT);
    extra_ok = extra_ok && iv_filter_clogged() == 1 &&
               iv_pressure_diff_pa() == 240 &&
               strcmp(world_object_line(world_object_at(8, 3), 0),
                      "KONE KAYNNISSA. SUODATIN ON TUKOSSA.") == 0 &&
               strcmp(world_object_line(world_object_at(8, 3), 1),
                      "PAINE-ERO 240 PA. TULOILMA +16 C.") == 0 &&
               strcmp(world_object_action_label(world_object_at(8, 3)),
                      "VAIHDA SUODATIN") == 0;
    restart_text = world_do_action(world_object_at(8, 3));
    extra_ok = extra_ok &&
               strcmp(restart_text,
                      "SUODATIN VAIHDETTU. ILMAVAIHTO TOIMII.") == 0 &&
               iv_filter_clogged() == 0 && iv_pressure_diff_pa() == 80 &&
               shift_minutes_elapsed() == 10 &&
               strcmp(world_object_line(world_object_at(8, 3), 0),
                      "KONE KAYNNISSA. PUHALTAA TASAISESTI.") == 0;

    /* Special tools bought from the maintenance budget at the cart. */
    tools_ok = 1;
    shift_set_difficulty(SHIFT_DIFF_NORMAL);
    world_reset();
    shift_init();
    map_set_room(ROOM_HEAT);
    tools_ok = tools_ok &&
        world_tool_owned(WORLD_TOOL_CAMERA) == 0 &&
        world_tool_owned(WORLD_TOOL_MULTIMETER) == 0 &&
        world_tool_price(WORLD_TOOL_CAMERA) == 300 &&
        world_tool_price(WORLD_TOOL_MULTIMETER) == 200 &&
        world_object_tool_shop(world_object_at(4, 10)) == 1 &&
        world_object_tool_shop(0) == 0 &&
        world_has_camera() == 0 && world_has_multimeter() == 0 &&
        world_measure_object(6)[0] == 0 &&
        world_measure_pipes()[0] == 0 &&
        world_multimeter_test()[0] == 0 &&
        shift_budget_left() == 1000 && shift_budget_spent() == 0;
    restart_text = world_buy_tool(WORLD_TOOL_CAMERA);
    tools_ok = tools_ok &&
        strcmp(restart_text,
               "OSTIT LAMPOKAMERAN. BUDJETTIA JALJELLA 700 EUR.") == 0 &&
        world_has_camera() == 1 && world_tool_owned(WORLD_TOOL_CAMERA) == 1 &&
        shift_budget_spent() == 300 && shift_budget_left() == 700;
    restart_text = world_buy_tool(WORLD_TOOL_MULTIMETER);
    tools_ok = tools_ok &&
        strcmp(restart_text,
               "OSTIT YLEISMITTARIN. BUDJETTIA JALJELLA 500 EUR.") == 0 &&
        world_has_multimeter() == 1 && world_has_thermometer() == 0 &&
        shift_budget_spent() == 500 && shift_budget_left() == 500 &&
        world_inventory_count() == 2 &&
        strcmp(world_inventory_item(0), "LAMPOKAMERA") == 0 &&
        strcmp(world_inventory_item(1), "YLEISMITTARI") == 0 &&
        strcmp(world_measure_object(6), "PATTERIN PINTA: 22 C") == 0 &&
        strcmp(world_measure_pipes(),
               "MITTAUS: MENOVESI 22 C PALUUVESI 22 C") == 0 &&
        strcmp(world_multimeter_test(),
               "YLEISMITTARI: MENOANTURIN PIIRI EHJA.") == 0;
    heating_set_supply_wire_fault(1);
    tools_ok = tools_ok &&
        strcmp(world_multimeter_test(),
               "YLEISMITTARI: MENOANTURIN PIIRI AUKI. JOHDINVIKA.") == 0;
    heating_set_supply_wire_fault(0);
    heating_set_return_sensor_mode(3);
    tools_ok = tools_ok &&
        strcmp(world_multimeter_test(),
               "YLEISMITTARI: PALUUANTURIN PIIRI AUKI. JOHDINVIKA.") == 0;
    heating_set_return_sensor_mode(0);
    heating_set_pressure_sensor_mode(2);
    tools_ok = tools_ok &&
        strcmp(world_multimeter_test(),
               "YLEISMITTARI: PAINEANTURI VIALLINEN.") == 0;
    heating_set_pressure_sensor_fault(1);
    tools_ok = tools_ok &&
        strcmp(world_multimeter_test(),
               "YLEISMITTARI: PAINEANTURI VIALLINEN.") == 0;
    heating_set_pressure_sensor_mode(0);
    iv_set_pressure_sensor_fault(1);
    map_set_room(ROOM_VENT);
    tools_ok = tools_ok &&
        strcmp(world_multimeter_test(),
               "YLEISMITTARI: PAINE-EROANTURI VIALLINEN.") == 0;
    iv_set_pressure_sensor_fault(0);
    map_set_room(ROOM_HEAT);
    restart_text = world_buy_tool(WORLD_TOOL_CAMERA);
    tools_ok = tools_ok &&
        strcmp(restart_text, "OMISTAT JO TAMAN TYOKALUN.") == 0 &&
        shift_budget_spent() == 500;
    order_try = world_use_object(world_object_at(4, 10));
    tools_ok = tools_ok && order_try == 1 && world_inventory_count() == 3 &&
        world_has_thermometer() == 1 &&
        strcmp(world_object_line(world_object_at(4, 10), 0),
               "LAMPOMITTARI ON OTETTU.") == 0 &&
        shift_budget_spent() == 500;
    /* Not enough budget: the purchase fails and nothing is charged. */
    world_reset();
    shift_init();
    tools_ok = tools_ok && shift_spend_tools(1001) == 0 &&
        shift_budget_left() == 1000 && shift_budget_spent() == 0 &&
        shift_spend_tools(900) == 1 && shift_budget_left() == 100 &&
        strcmp(world_buy_tool(WORLD_TOOL_CAMERA),
               "BUDJETTI EI RIITA.") == 0 &&
        world_has_camera() == 0 && shift_budget_spent() == 900;

    /* Difficulty levels: fixed rules, no random numbers. */
    diff_ok = 1;
    shift_set_difficulty(SHIFT_DIFF_CALM);
    shift_init();
    diff_ok = diff_ok && shift_difficulty() == SHIFT_DIFF_CALM &&
        strcmp(shift_difficulty_text(SHIFT_DIFF_CALM), "RAUHALLINEN") == 0 &&
        shift_difficulty_line(SHIFT_DIFF_CALM)[0] != 0 &&
        shift_difficulty_line(SHIFT_DIFF_NORMAL)[0] != 0 &&
        shift_difficulty_line(SHIFT_DIFF_BUSY)[0] != 0 &&
        shift_budget_start() == 1200 && shift_budget_left() == 1200 &&
        shift_budget_spent() == 0 && shift_pro_arrive_minutes() == 45 &&
        shift_report_minute(1) == 10 && shift_report_minute(5) == 120 &&
        shift_minutes_elapsed() == 0;
        shift_finish_night();
    night_try = shift_next_night();
    diff_ok = diff_ok && night_try == 1 && shift_night() == 2 &&
        shift_budget_left() == 2400 && shift_budget_available() == 2400;
        shift_set_difficulty(SHIFT_DIFF_BUSY);
    shift_init();
    diff_ok = diff_ok && shift_difficulty() == SHIFT_DIFF_BUSY &&
        strcmp(shift_difficulty_text(SHIFT_DIFF_BUSY), "KIIREINEN") == 0 &&
        shift_budget_start() == 900 && shift_budget_left() == 900 &&
        shift_pro_arrive_minutes() == 90 &&
        shift_report_minute(0) == 0 && shift_report_minute(1) == 5 &&
        shift_report_minute(2) == 15 && shift_report_minute(3) == 30 &&
        shift_report_minute(4) == 45 && shift_report_minute(5) == 60 &&
        shift_report_minute(6) == 0 && shift_active_count() == 1;
        shift_advance_minutes(5);
    diff_ok = diff_ok && shift_active_count() == 2 &&
        shift_task_arrived(1) == 1 && shift_pending_report() == 1;
        shift_ack_report(0);
    shift_ack_report(1);
    shift_log_task(1, 1);
    order_try = shift_order_do(1);
    diff_ok = diff_ok && order_try == 1 && shift_minutes_elapsed() == 8 &&
        shift_order_price(1) == 190 && shift_budget_left() == 710 &&
        shift_order_finish_minute(1) == 8 + 90 + 120;
        shift_set_difficulty(SHIFT_DIFF_NORMAL);
    shift_init();
    diff_ok = diff_ok && shift_difficulty() == SHIFT_DIFF_NORMAL &&
        strcmp(shift_difficulty_text(SHIFT_DIFF_NORMAL), "TAVALLINEN") == 0 &&
        shift_budget_start() == 1000 && shift_budget_left() == 1000 &&
        shift_pro_arrive_minutes() == 60 && shift_report_minute(1) == 10;

    /* Neglect: tasks left open, logged or handed over carry to the next
       night as worsened (+50 EUR on top of the search fee) and the
       summary notes mention them. */
    worse_ok = 1;
    shift_init();
    shift_advance_minutes(10);
    shift_ack_report(0);
    shift_ack_report(1);
    shift_log_task(1, 0);
    worse_ok = worse_ok && shift_task_status(1) == SHIFT_TASK_LOGGED &&
        shift_task_worsened(0) == 0 && shift_minutes_elapsed() == 11;
    shift_finish_night();
    night_try = shift_next_night();
    worse_ok = worse_ok && night_try == 1 && shift_night() == 2 &&
        shift_task_carried(0) == 1 && shift_task_worsened(0) == 1 &&
        shift_task_carried(1) == 1 && shift_task_worsened(1) == 1 &&
        shift_task_carried(2) == 1 && shift_task_worsened(2) == 1 &&
        shift_task_carried(5) == 1 && shift_task_worsened(5) == 1 &&
        shift_task_worsened(6) == 0 &&
        shift_task_status(0) == SHIFT_TASK_OPEN &&
        shift_task_status(1) == SHIFT_TASK_LOGGED &&
        shift_task_status(6) == SHIFT_TASK_OPEN &&
        shift_task_title(6)[0] == 0 &&
        shift_pro_base_price(0) == 150 &&
        shift_pro_price_now(0) == 150 + 50 + 50 &&
        shift_pro_price_now(1) == 190 + 50 + 50 &&
        shift_budget_left() == 2000 && shift_budget_spent() == 0;
    sensor_note = 0;
    for (i = 0; i < shift_note_count(); ++i) {
        if (strcmp(shift_note_text(i),
                   "TEHTAVA 1: VIKA PAHENTUNUT, EI TOIMENPITEITA.") == 0)
            ++sensor_note;
        if (strcmp(shift_note_text(i),
                   "TEHTAVA 2: VIKA PAHENTUNUT, KIRJAUS PUUTTEELLINEN.") == 0)
            ++sensor_note;
    }
    worse_ok = worse_ok && sensor_note == 2;
    shift_log_task(0, 1);
    worse_ok = worse_ok && shift_task_status(0) == SHIFT_TASK_HANDED &&
        shift_pro_has_good_log(0) == 1 &&
        shift_pro_price_now(0) == 150 + 50 &&
        shift_minutes_elapsed() == 3;
    order_try = shift_order_do(0);
    worse_ok = worse_ok && order_try == 1 &&
        shift_order_price(0) == 200 &&
        shift_budget_spent() == 200 && shift_budget_left() == 1800;
    shift_advance_minutes(119);
    worse_ok = worse_ok && heating_radiator_valve_open() == 0 &&
        shift_order_state(0) == SHIFT_ORDER_ACTIVE;
    shift_advance_minutes(1);
    worse_ok = worse_ok && shift_order_state(0) == SHIFT_ORDER_DONE &&
        heating_radiator_valve_open() == 1 &&
        shift_task_status(0) == SHIFT_TASK_PRO;

    /* Save version 2 with all new fields: muted audio, calm difficulty,
       both special tools, a false leak/electrical state and the IV
       filter. */
    v2_ok = 1;
    save_set_file("HUOLTO.TST");
    save_clear();
    shift_set_difficulty(SHIFT_DIFF_CALM);
    world_reset();
    shift_init();
    map_set_room(ROOM_HEAT);
    audio_set_muted(1);
    order_try = world_use_object(world_object_at(4, 10));
    restart_text = world_buy_tool(WORLD_TOOL_CAMERA);
    v2_ok = v2_ok && order_try == 1 &&
        strcmp(restart_text,
               "OSTIT LAMPOKAMERAN. BUDJETTIA JALJELLA 900 EUR.") == 0;
    restart_text = world_buy_tool(WORLD_TOOL_MULTIMETER);
    v2_ok = v2_ok && world_has_camera() == 1 &&
        world_has_multimeter() == 1 && shift_budget_left() == 700 &&
        shift_budget_spent() == 500;
    heating_set_radiator_leak(1);
    heating_set_pressure_sensor_fault(1);
    heating_set_flow_switch_fault(1);
    heating_set_supply_wire_fault(1);
    heating_set_motor_tripped(1);
    iv_set_filter_clogged(1);
    shift_advance_minutes(47);
    shift_ack_report(0);
    shift_ack_report(1);
    shift_log_task(1, 1);
    map_set_room(ROOM_APT12);
    player_init(9, 10);
    player_set_dir(DIR_UP);
    shift_get_state(&exp_ss);
    heating_get_state(&exp_hs);
    world_get_state(&exp_ws);
    exp_room = map_room();
    exp_x = player_x();
    exp_y = player_y();
    exp_dir = player_dir();
    order_try = save_game();
        v2_ok = v2_ok && exp_ss.elapsed_min == 50 &&
        exp_ss.difficulty == SHIFT_DIFF_CALM &&
        order_try == 1 && save_valid() == 1 && save_night() == 1 &&
        test_file_has("HUOLTO-SAVE 6\n") &&
        test_file_has("NIGHT 1\n") &&
        test_file_has("ELAPSED 50\n") &&
        test_file_has("BESTNIGHT 0\n") &&
        test_file_has("DIFFICULTY 0\n") &&
        test_file_has("STARTNIGHT 1\n") &&
        test_file_has("SEED 0\n") &&
        test_file_has("DEFS 0 1 2 3 4 5 -1\n") &&
        test_file_has("TASK 1 1 1 0 -1 -1 0 0 0\n") &&
        test_file_has("WORSE 0 0 0 0 0 0 0\n") &&
        test_file_has("REPORT 0 10 30 60 90 120 0\n") &&
        test_file_has("CONSEQ 0 0 0 0 0 0 0\n") &&
        test_file_has("HEAT 0 1 1 0 1 0 1 1 0 1 1 1 1 1 0 0 0 0 0\n") &&
        test_file_has("AUDIO 1 1\n") &&
        test_file_has("WORLD 1 1 1 1 0 0\n") &&
        test_file_has("IV 1 0 0 0 0\n") &&
        test_file_has("PLAYER 18 292 324 0\n");
    shift_set_difficulty(SHIFT_DIFF_NORMAL);
    world_reset();
    audio_set_muted(0);
    iv_init();
    heating_init();
    shift_init();
    map_set_room(ROOM_HEAT);
    player_init(2, 2);
    player_set_dir(DIR_DOWN);
    v2_ok = v2_ok && audio_is_muted() == 0 && iv_filter_clogged() == 0 &&
        world_has_camera() == 0 && save_load() == 1;
    shift_get_state(&got_ss);
    heating_get_state(&got_hs);
    world_get_state(&got_ws);
    v2_ok = v2_ok && shift_states_equal(&exp_ss, &got_ss) &&
        heating_states_equal(&exp_hs, &got_hs) &&
        world_states_equal(&exp_ws, &got_ws) &&
        shift_difficulty() == SHIFT_DIFF_CALM &&
        shift_budget_left() == 700 && shift_budget_spent() == 500 &&
        shift_minutes_elapsed() == 50 &&
        audio_is_muted() == 1 && iv_filter_clogged() == 1 &&
        iv_pressure_diff_pa() == 240 &&
        world_has_camera() == 1 && world_has_multimeter() == 1 &&
        world_has_thermometer() == 1 &&
        heating_radiator_leak() == 1 && heating_motor_tripped() == 1 &&
        heating_pressure_sensor_fault() == 1 &&
        heating_flow_switch_fault() == 1 &&
        heating_supply_wire_fault() == 1 &&
        map_room() == ROOM_APT12 && player_x() == exp_x &&
        player_y() == exp_y && player_dir() == exp_dir &&
        save_error_text()[0] == 0;
    /* Invalid values in the new fields reject the whole file. */
    v2_ok = v2_ok && test_file_replace("AUDIO 1 1\n", "AUDIO 2 1\n") &&
        save_valid() == 0 && save_load() == 0 &&
        audio_is_muted() == 1 && shift_minutes_elapsed() == 50;

    /* Three save slots with a backup file. The test base "HT" gives
       HT.SAV, HT1.SAV and HT2.SAV. */
    save_set_slot_base("HT");
    save_slot_clear(1);
    save_slot_clear(2);
    save_slot_clear(3);
    shift_set_difficulty(SHIFT_DIFF_NORMAL);
    world_reset();
    audio_set_muted(0);
    iv_init();
    heating_init();
    shift_init();
    map_set_room(ROOM_HEAT);
    player_init(2, 2);
    player_set_dir(DIR_DOWN);
    shift_advance_minutes(10);
        v2_ok = v2_ok && save_current_slot() == 1 &&
        save_slot_valid(1) == 0 && save_slot_valid(2) == 0 &&
        save_slot_valid(3) == 0 && save_valid() == 0 &&
        save_game() == 1 && save_slot_valid(1) == 1 &&
        save_slot_valid(2) == 0 && save_slot_valid(3) == 0 &&
        save_slot_night(1) == 1 && save_slot_night(2) == 0 &&
        save_slot_night(3) == 0 &&
        named_file_has("HT.SAV", "ELAPSED 10\n") &&
        named_file_has("HT.SAV", "HUOLTO-SAVE 6\n") &&
        !file_exists("HT.BAK");
    shift_advance_minutes(25);
    order_try = save_game();
        v2_ok = v2_ok && order_try == 1 &&
        named_file_has("HT.SAV", "ELAPSED 35\n") &&
        named_file_has("HT.BAK", "ELAPSED 10\n") &&
        named_file_has("HT.BAK", "HUOLTO-SAVE 6\n");
    save_select_slot(2);
    shift_advance_minutes(5);
    order_try = save_game();
        v2_ok = v2_ok && save_current_slot() == 2 && order_try == 1 &&
        save_slot_valid(1) == 1 && save_slot_valid(2) == 1 &&
        save_slot_valid(3) == 0 &&
        named_file_has("HT1.SAV", "ELAPSED 40\n") &&
        named_file_has("HT1.SAV", "HUOLTO-SAVE 6\n") &&
        save_slot_night(1) == 1 && save_slot_night(2) == 1;
    save_select_slot(3);
    shift_advance_minutes(6);
    order_try = save_game();
        v2_ok = v2_ok && order_try == 1 && save_slot_valid(3) == 1 &&
        named_file_has("HT2.SAV", "ELAPSED 46\n") &&
        named_file_has("HT1.SAV", "ELAPSED 40\n") &&
        named_file_has("HT.SAV", "ELAPSED 35\n") &&
        save_slot_night(3) == 1;
    save_slot_clear(3);
        v2_ok = v2_ok && save_slot_valid(3) == 0 && save_valid() == 0 &&
        save_slot_valid(1) == 1 && save_slot_valid(2) == 1 &&
        !file_exists("HT2.SAV") && !file_exists("HT2.BAK");
    save_select_slot(1);
    order_try = save_load();
        v2_ok = v2_ok && save_current_slot() == 1 && order_try == 1 &&
        shift_minutes_elapsed() == 35 && save_slot_night(1) == 1;
    save_slot_clear(1);
    v2_ok = v2_ok && save_slot_valid(1) == 0 && save_slot_valid(2) == 1 &&
        !file_exists("HT.SAV") && !file_exists("HT.BAK");
    remove("HT.SAV");
    remove("HT1.SAV");
    remove("HT2.SAV");
    remove("HT.BAK");
    remove("HT1.BAK");
    remove("HT2.BAK");
    remove("HT.TMP");
    remove("HT1.TMP");
    remove("HT2.TMP");
    save_set_file("HUOLTO.TST");
    save_clear();

    /* Campaign statistics file (HUOLTO.REC; test file HUOLTO.TSR). */
    stats_ok = 1;
    stats_set_file("HUOLTO.TSR");
    stats_set_date("2026-12-24");
    remove("HUOLTO.TSR");
    remove("HUOLTO.STX");
    stats_ok = stats_ok && stats_load(&st) == 0 && st.campaigns == 0 &&
        st.best_handled == 0 && st.best_night == 0 &&
        st.lowest_spent == 0;
    stats_record(18, 6, 2450, SHIFT_DIFF_NORMAL, 7, "");
    stats_ok = stats_ok &&
        named_file_has("HUOLTO.TSR", "HUOLTO-STATS 3\n") &&
        named_file_has("HUOLTO.TSR", "HISTORY 1\n") &&
        named_file_has("HUOLTO.TSR", "CAMPAIGN 18 6 2450 1 7 2026-12-24 -\n") &&
        named_file_has("HUOLTO.TSR", "CAMPAIGNS 1\n") &&
        named_file_has("HUOLTO.TSR", "BEST_HANDLED 18\n") &&
        named_file_has("HUOLTO.TSR", "BEST_NIGHT 6\n") &&
        named_file_has("HUOLTO.TSR", "LOWEST_SPENT 2450\n") &&
        named_file_has("HUOLTO.TSR", "\nEND\n") &&
        stats_load(&st) == 1 && st.campaigns == 1 &&
        st.best_handled == 18 && st.best_night == 6 &&
        st.lowest_spent == 2450 &&
        st.count == 1 && st.history[0].handled == 18 &&
        st.history[0].best_night == 6 && st.history[0].spent == 2450 &&
        st.history[0].difficulty == SHIFT_DIFF_NORMAL &&
        st.history[0].nights == 7 &&
        strcmp(st.history[0].date, "2026-12-24") == 0 &&
        st.history[0].challenge[0] == 0;
    stats_record(25, 7, 2960, SHIFT_DIFF_CALM, 7, "KOKO_KAMPANJA");
    stats_ok = stats_ok && stats_load(&st) == 1 && st.campaigns == 2 &&
        st.best_handled == 25 && st.best_night == 7 &&
        st.lowest_spent == 2450 &&
        st.count == 2 && st.history[0].handled == 18 &&
        st.history[1].handled == 25 && st.history[1].best_night == 7 &&
        st.history[1].spent == 2960 &&
        st.history[1].difficulty == SHIFT_DIFF_CALM &&
        st.history[1].nights == 7 &&
        strcmp(st.history[1].challenge, "KOKO_KAMPANJA") == 0 &&
        named_file_has("HUOLTO.TSR", "HISTORY 2\n") &&
        named_file_has("HUOLTO.TSR",
                       "CAMPAIGN 25 7 2960 0 7 2026-12-24 KOKO_KAMPANJA\n");
    stats_record(12, 5, 1200, SHIFT_DIFF_BUSY, 1, "KOYHA_YO");
    stats_ok = stats_ok && stats_load(&st) == 1 && st.campaigns == 3 &&
        st.best_handled == 25 && st.best_night == 7 &&
        st.lowest_spent == 1200 &&
        st.count == 3 && st.history[2].handled == 12 &&
        st.history[2].best_night == 5 && st.history[2].spent == 1200 &&
        st.history[2].difficulty == SHIFT_DIFF_BUSY &&
        st.history[2].nights == 1 &&
        strcmp(st.history[2].challenge, "KOYHA_YO") == 0 &&
        named_file_has("HUOLTO.TSR",
                       "CAMPAIGN 12 5 1200 2 1 2026-12-24 KOYHA_YO\n") &&
        strcmp(stats_challenge_label("KOYHA_YO"), "KOYHA YO") == 0 &&
        strcmp(stats_challenge_label("PUHDAS_POYTA"), "PUHDAS POYTA") == 0 &&
        strcmp(stats_challenge_label(""), "") == 0;
    /* A version 2 statistics file is still read: the old entries get
       default values for the new fields. */
    stats_ok = stats_ok &&
        write_text_file("HUOLTO.TSR",
            "HUOLTO-STATS 2\nCAMPAIGNS 1\nBEST_HANDLED 20\nBEST_NIGHT 6\nLOWEST_SPENT 1500\nHISTORY 1\nCAMPAIGN 20 6 1500\nEND\n") &&
        stats_load(&st) == 1 && st.campaigns == 1 && st.count == 1 &&
        st.history[0].handled == 20 && st.history[0].spent == 1500 &&
        st.history[0].difficulty == -1 && st.history[0].nights == 0 &&
        st.history[0].date[0] == 0 && st.history[0].challenge[0] == 0;
    /* A version 1 statistics file is still read; the history list is
       simply empty. */
    stats_ok = stats_ok &&
        write_text_file("HUOLTO.TSR",
            "HUOLTO-STATS 1\nCAMPAIGNS 2\nBEST_HANDLED 20\nBEST_NIGHT 6\nLOWEST_SPENT 1500\nEND\n") &&
        stats_load(&st) == 1 && st.campaigns == 2 &&
        st.best_handled == 20 && st.best_night == 6 &&
        st.lowest_spent == 1500 && st.count == 0;
    /* A broken version 3 line is rejected. */
    stats_ok = stats_ok &&
        write_text_file("HUOLTO.TSR",
            "HUOLTO-STATS 3\nCAMPAIGNS 1\nBEST_HANDLED 20\nBEST_NIGHT 6\nLOWEST_SPENT 1500\nHISTORY 1\nCAMPAIGN 20 6 1500 5 7 - -\nEND\n") &&
        stats_load(&st) == 0;
    stats_ok = stats_ok && write_text_file("HUOLTO.TSR", "RIKKI\nTAULU\n") &&
        stats_load(&st) == 0 && st.campaigns == 0;
    stats_record(20, 6, 2000, SHIFT_DIFF_NORMAL, 7, "");
    stats_ok = stats_ok && stats_load(&st) == 1 && st.campaigns == 1 &&
        st.best_handled == 20 && st.best_night == 6 &&
        st.lowest_spent == 2000 && !file_exists("HUOLTO.STX");
    remove("HUOLTO.TSR");
    remove("HUOLTO.STX");
    stats_set_file("HUOLTO.REC");
    stats_set_date("");

    /* 0.21.0: report time seed, weather, practice mode, consequences,
       volume, save v3 with the new fields, slot info and a version 2
       save compatibility check. */
    /* Seed 0 keeps the old fixed report times. */
    shift_set_difficulty(SHIFT_DIFF_NORMAL);
    shift_set_start_night(1);
    shift_set_seed(0);
    shift_init();
    extra_ok = extra_ok && shift_seed() == 0 &&
        shift_report_minute(0) == 0 && shift_report_minute(1) == 10 &&
        shift_report_minute(2) == 30 && shift_report_minute(3) == 60 &&
        shift_report_minute(4) == 90 && shift_report_minute(5) == 120 &&
        shift_report_minute(6) == 0;

    /* A seed gives the night its own report times: the first report
       arrives 0-20 min after 22:00 and the gaps are 12-41 minutes.
       The same seed gives the same times; KIIREINEN halves them. */
    shift_set_seed(4242);
    shift_init();
    shift_get_state(&exp_ss);
    extra_ok = extra_ok && shift_seed() == 4242 &&
        exp_ss.report_min[0] >= 0 && exp_ss.report_min[0] <= 20 &&
        exp_ss.report_min[6] == 0;
    for (i = 1; i < 6; ++i)
        extra_ok = extra_ok &&
            exp_ss.report_min[i] > exp_ss.report_min[i - 1] &&
            exp_ss.report_min[i] - exp_ss.report_min[i - 1] >= 12 &&
            exp_ss.report_min[i] - exp_ss.report_min[i - 1] <= 41;
    sensor_note = 0;
    if (exp_ss.report_min[0] != 0 || exp_ss.report_min[1] != 10 ||
        exp_ss.report_min[2] != 30 || exp_ss.report_min[3] != 60 ||
        exp_ss.report_min[4] != 90 || exp_ss.report_min[5] != 120)
        sensor_note = 1;
    extra_ok = extra_ok && sensor_note == 1 &&
        exp_ss.report_min[5] <= 266 &&
        shift_report_minute(0) == exp_ss.report_min[0] &&
        shift_report_minute(1) == exp_ss.report_min[1] &&
        shift_report_minute(5) == exp_ss.report_min[5];
    shift_set_seed(4242);
    shift_init();
    shift_get_state(&got_ss);
    extra_ok = extra_ok && got_ss.report_min[0] == exp_ss.report_min[0] &&
        got_ss.report_min[1] == exp_ss.report_min[1] &&
        got_ss.report_min[5] == exp_ss.report_min[5];
    shift_set_difficulty(SHIFT_DIFF_BUSY);
    shift_init();
    extra_ok = extra_ok &&
        shift_report_minute(0) == exp_ss.report_min[0] / 2 &&
        shift_report_minute(1) == exp_ss.report_min[1] / 2 &&
        shift_report_minute(5) == exp_ss.report_min[5] / 2;
    shift_set_difficulty(SHIFT_DIFF_NORMAL);
    shift_set_seed(1000001);
    extra_ok = extra_ok && shift_seed() == 1;
    shift_set_seed(0);

    /* Weather: -5 C until 02:00, then the frost deepens so that the
       last minute of the shift (05:59) is -18 C. */
    shift_set_start_night(4);
    shift_init();
    heating_init();
    extra_ok = extra_ok && heating_outdoor_temp() == -5 &&
        heating_auto_outdoor_temp() == -5 &&
        heating_auto_supply_target() == 42 &&
        heating_supply_temp() == 42 && heating_return_temp() == 38;
    shift_advance_minutes(240);
    extra_ok = extra_ok && shift_minutes_elapsed() == 240 &&
        heating_outdoor_temp() == -5 &&
        heating_auto_supply_target() == 42 &&
        heating_supply_temp() == 42 && heating_return_temp() == 38;
    shift_advance_minutes(120);
    extra_ok = extra_ok && shift_minutes_elapsed() == 360 &&
        heating_outdoor_temp() == -11 &&
        heating_auto_outdoor_temp() == -11 &&
        heating_auto_supply_target() == 46 &&
        heating_supply_temp() == 46;
    shift_advance_minutes(119);
    extra_ok = extra_ok && shift_minutes_elapsed() == 479 &&
        heating_outdoor_temp() == -18 &&
        heating_auto_outdoor_temp() == -18 &&
        heating_auto_supply_target() == 52 &&
        heating_supply_temp() == 52 && heating_return_temp() == 47;

    /* Practice mode: start from a later night; only the remaining
       nights count towards the campaign total. */
    shift_set_difficulty(SHIFT_DIFF_NORMAL);
    shift_set_start_night(5);
    shift_set_seed(0);
    shift_init();
    extra_ok = extra_ok && shift_start_night() == 5 && shift_night() == 5 &&
        shift_is_last_night() == 0 && shift_nights_played() == 3 &&
        shift_campaign_tasks() == 21 && shift_handled_total() == 0 &&
        shift_spent_total() == 0 && shift_budget_left() == 1000 &&
        shift_budget_spent() == 0;
    shift_get_state(&got_ss);
    extra_ok = extra_ok && got_ss.defs[0] == 21 && got_ss.defs[1] == 22 &&
        got_ss.defs[2] == 23 && got_ss.defs[3] == 24 &&
        got_ss.defs[4] == 25 && got_ss.defs[5] == 26 &&
        got_ss.defs[6] == 27 &&
        iv_fuse_blown() == 1 && heating_apartment_leak() == 1 &&
        heating_apt_valve_closed() == 6 && heating_strainer_clogged() == 1;
    shift_set_start_night(6);
    shift_init();
    extra_ok = extra_ok && shift_night() == 6 && shift_is_last_night() == 0 &&
        shift_nights_played() == 2 && shift_campaign_tasks() == 14 &&
        heating_return_sensor_mode() == 3 && iv_pressure_sensor_fault() == 1 &&
        heating_pressure_sensor_mode() == 2 && heating_pump_running() == 0 &&
        shift_report_minute(0) == 40 && shift_report_minute(1) == 80 &&
        shift_report_minute(2) == 100 && shift_report_minute(6) == 120;
    shift_set_start_night(4);
    shift_init();
    extra_ok = extra_ok && shift_night() == 4 && shift_is_last_night() == 0 &&
        shift_nights_played() == 4 && shift_campaign_tasks() == 28 &&
        heating_radiator_leak() == 1 && heating_motor_tripped() == 1 &&
        heating_pump_running() == 0 &&
        shift_report_minute(0) == 0 && shift_report_minute(6) == 120;
    shift_set_start_night(9);
    shift_set_start_night(0);
    extra_ok = extra_ok && shift_start_night() == 4;
    shift_set_start_night(1);
    shift_init();
    extra_ok = extra_ok && shift_night() == 1 && shift_start_night() == 1 &&
        shift_nights_played() == 7 && shift_campaign_tasks() == 46 &&
        shift_seed() == 0;

    /* Consequences: a severe fault left untreated costs extra at the
       end of the night. All four types: scald hazard 80 EUR (night 2,
       hot water 75 C), water damage 150 EUR (night 4, leaking
       radiator valve), ventilation outage 60 EUR (night 5) and
       apartment water damage 200 EUR (night 5). */
    shift_set_start_night(2);
    shift_init();
    shift_finish_night();
    extra_ok = extra_ok && shift_task_status(5) == SHIFT_TASK_OPEN &&
        shift_task_severe(5) == 1 &&
        shift_task_consequence(5) == SHIFT_CONS_SCALD &&
        strcmp(shift_consequence_text(5),
               "PALOVAMMAVAARA: KUUMA VESI 75 C, LISAKULU 80 EUR.") == 0 &&
        shift_budget_left() == 920 && shift_budget_spent() == 80 &&
        shift_spent_total() == 80;

    /* Night 4: a careful log entry on the leaking radiator valve is not
       enough; the fault is still open and the water damage is charged. */
    shift_set_start_night(4);
    shift_init();
    shift_advance_minutes(120);
    for (i = 0; i < 7; ++i)
        shift_ack_report(i);
    shift_log_task(0, 1);
    extra_ok = extra_ok && shift_task_status(0) == SHIFT_TASK_LOGGED &&
        shift_log_option_good(0, 1) == 1 && shift_task_severe(0) == 1;
    sensor_note = 0;
    for (i = 0; i < shift_note_count(); ++i)
        if (strcmp(shift_note_text(i),
                   "TEHTAVA 1: VALITON VAARA, KIRJAUS EI RIITA.") == 0)
            ++sensor_note;
    extra_ok = extra_ok && sensor_note == 1;
    shift_finish_night();
    extra_ok = extra_ok && shift_task_consequence(0) == SHIFT_CONS_WATER &&
        strcmp(shift_consequence_text(0),
               "VESIVAHINKO: PATTERIVENTTIILI VUOTI, LISAKULU 150 EUR.") == 0 &&
        shift_task_consequence(1) == SHIFT_CONS_NONE &&
        shift_budget_left() == 850 && shift_budget_spent() == 150 &&
        shift_spent_total() == 150;

    /* Night 5: the IV unit stopped (fuse and contactor) causes two
       ventilation outage fees; the apartment leak causes 200 EUR. */
    shift_set_start_night(5);
    shift_init();
    shift_advance_minutes(120);
    for (i = 0; i < 7; ++i)
        shift_ack_report(i);
    shift_log_task(0, 1);
    shift_finish_night();
    extra_ok = extra_ok && shift_task_status(0) == SHIFT_TASK_LOGGED &&
        shift_task_status(1) == SHIFT_TASK_OPEN &&
        shift_task_consequence(0) == SHIFT_CONS_VENT &&
        shift_task_consequence(1) == SHIFT_CONS_VENT &&
        shift_task_consequence(2) == SHIFT_CONS_NONE &&
        shift_task_consequence(3) == SHIFT_CONS_NONE &&
        shift_task_consequence(4) == SHIFT_CONS_APT &&
        shift_task_consequence(5) == SHIFT_CONS_NONE &&
        shift_task_consequence(6) == SHIFT_CONS_NONE &&
        strcmp(shift_consequence_text(0),
               "ILMANVAIHTOKATKO: KONE SEISOO, LISAKULU 60 EUR.") == 0 &&
        strcmp(shift_consequence_text(4),
               "VESIVAHINKO: ASUNNON VESIVUOTO, LISAKULU 200 EUR.") == 0 &&
        shift_budget_left() == 680 && shift_budget_spent() == 320 &&
        shift_spent_total() == 320;

    /* Volume setting: quiet, normal and loud; invalid values ignored. */
    audio_set_muted(0);
    audio_set_volume(AUDIO_VOL_QUIET);
    extra_ok = extra_ok && audio_volume() == AUDIO_VOL_QUIET &&
        strcmp(audio_volume_text(AUDIO_VOL_QUIET), "HILJAINEN") == 0;
    audio_set_volume(AUDIO_VOL_LOUD);
    extra_ok = extra_ok && audio_volume() == AUDIO_VOL_LOUD &&
        strcmp(audio_volume_text(AUDIO_VOL_LOUD), "KOVA") == 0;
    audio_set_volume(7);
    extra_ok = extra_ok && audio_volume() == AUDIO_VOL_LOUD;
    audio_set_volume(AUDIO_VOL_NORMAL);
    extra_ok = extra_ok && audio_volume() == AUDIO_VOL_NORMAL &&
        strcmp(audio_volume_text(AUDIO_VOL_NORMAL), "NORMAALI") == 0;

    /* Save version 3 with all new fields: practice night, seed, volume,
       IV faults, strainer, resident valve, apartment leak and report
       times. */
    save_set_file("HUOLTO.TST");
    save_clear();
    shift_set_difficulty(SHIFT_DIFF_CALM);
    shift_set_start_night(5);
    shift_set_seed(4242);
    world_reset();
    audio_set_muted(0);
    audio_set_volume(AUDIO_VOL_LOUD);
    shift_init();
    heating_set_strainer_clogged(1);
    heating_set_apt_valve_closed(6);
    heating_set_apartment_leak(1);
    iv_set_fuse_blown(1);
    iv_set_contactor_broken(1);
    iv_set_hose_loose(1);
    shift_advance_minutes(135);
    for (i = 0; i < 7; ++i)
        shift_ack_report(i);
    map_set_room(ROOM_APT6);
    player_init(17, 2);
    player_set_dir(DIR_UP);
    shift_get_state(&exp_ss);
    heating_get_state(&exp_hs);
    world_get_state(&exp_ws);
    sprintf(tbuf, "REPORT %d %d %d %d %d %d %d\n",
            exp_ss.report_min[0], exp_ss.report_min[1],
            exp_ss.report_min[2], exp_ss.report_min[3],
            exp_ss.report_min[4], exp_ss.report_min[5],
            exp_ss.report_min[6]);
    extra_ok = extra_ok && save_game() == 1 && save_valid() == 1 &&
        save_night() == 5 &&
        test_file_has("HUOLTO-SAVE 6\n") &&
        test_file_has("NIGHT 5\n") &&
        test_file_has("STARTNIGHT 5\n") &&
        test_file_has("SEED 4242\n") &&
        test_file_has("DIFFICULTY 0\n") &&
        test_file_has("DEFS 21 22 23 24 25 26 27\n") &&
        test_file_has("CONSEQ 0 0 0 0 0 0 0\n") &&
        test_file_has(tbuf) &&
        test_file_has("HEAT 0 0 0 0 0 0 0 0 0 0 0 0 0 0 1 6 1 0 0\n") &&
        test_file_has("AUDIO 0 2\n") &&
        test_file_has("IV 0 1 1 1 0\n");

    /* Slot summary for the save slot menu. */
    save_set_slot_base("HV");
    save_slot_clear(1);
    save_slot_clear(2);
    save_slot_clear(3);
    save_select_slot(1);
    extra_ok = extra_ok && save_game() == 1 &&
        save_slot_info(1, &sinfo) == 1 && sinfo.valid == 1 &&
        sinfo.night == 5 && sinfo.difficulty == SHIFT_DIFF_CALM &&
        sinfo.start_night == 5 && sinfo.elapsed_min == 135 &&
        sinfo.budget_left == 1200 &&
        save_slot_info(2, &sinfo) == 0 && sinfo.valid == 0 &&
        save_slot_valid(1) == 1 && save_slot_valid(2) == 0;
    save_slot_clear(1);
    save_slot_clear(2);
    save_slot_clear(3);
    save_select_slot(1);
    save_set_file("HUOLTO.TST");

    /* Reset everything, then load the version 3 save back. */
    shift_set_difficulty(SHIFT_DIFF_NORMAL);
    shift_set_start_night(1);
    shift_set_seed(0);
    audio_set_muted(1);
    audio_set_volume(AUDIO_VOL_QUIET);
    shift_init();
    world_reset();
    map_set_room(ROOM_HEAT);
    player_init(2, 2);
    player_set_dir(DIR_DOWN);
    extra_ok = extra_ok && shift_start_night() == 1 && shift_seed() == 0 &&
        iv_fuse_blown() == 0 && heating_strainer_clogged() == 0 &&
        audio_volume() == AUDIO_VOL_QUIET && save_load() == 1;
    shift_get_state(&got_ss);
    heating_get_state(&got_hs);
    world_get_state(&got_ws);
    extra_ok = extra_ok && shift_states_equal(&exp_ss, &got_ss) &&
        heating_states_equal(&exp_hs, &got_hs) &&
        world_states_equal(&exp_ws, &got_ws) &&
        shift_start_night() == 5 && shift_seed() == 4242 &&
        shift_night() == 5 && shift_difficulty() == SHIFT_DIFF_CALM &&
        shift_budget_left() == 1200 && shift_minutes_elapsed() == 135 &&
        audio_volume() == AUDIO_VOL_LOUD && audio_is_muted() == 0 &&
        iv_fuse_blown() == 1 && iv_contactor_broken() == 1 &&
        iv_hose_loose() == 1 && iv_fan_running() == 0 &&
        heating_strainer_clogged() == 1 &&
        heating_apt_valve_closed() == 6 && heating_apartment_leak() == 1 &&
        map_room() == ROOM_APT6 &&
        shift_report_minute(0) == exp_ss.report_min[0] &&
        shift_report_minute(1) == exp_ss.report_min[1] &&
        shift_report_minute(5) == exp_ss.report_min[5];

    /* A version 2 save (0.20.0) is still read: new fields get default
       values (fixed report times, normal volume, no new faults). */
    save_set_file("HUOLTO.TST");
    save_clear();
    shift_set_difficulty(SHIFT_DIFF_NORMAL);
    shift_set_start_night(1);
    shift_set_seed(0);
    world_reset();
    audio_set_muted(0);
    audio_set_volume(AUDIO_VOL_NORMAL);
    shift_init();
    map_reset_visited();
    map_set_room(ROOM_HEAT);
    map_visit_room(ROOM_HEAT);
    player_init(2, 2);
    player_set_dir(DIR_DOWN);
    extra_ok = extra_ok && save_game() == 1 &&
        test_file_replace("HUOLTO-SAVE 6", "HUOLTO-SAVE 2") &&
        test_file_replace("STARTNIGHT 1\n", "") &&
        test_file_replace("SEED 0\n", "") &&
        test_file_replace("CHALLENGE 0\n", "") &&
        test_file_replace("REPORT 0 10 30 60 90 120 0\n", "") &&
        test_file_replace("CONSEQ 0 0 0 0 0 0 0\n", "") &&
        test_file_replace("NREPORTS 0\n", "") &&
        test_file_replace("COLLEAGUE 0\n", "") &&
        test_file_replace("COL 0 0 -1 0 0\n", "") &&
        test_file_replace("COL 1 0 -1 0 0\n", "") &&
        test_file_replace("COL 2 0 -1 0 0\n", "") &&
        test_file_replace("COL 3 0 -1 0 0\n", "") &&
        test_file_replace("COL 4 0 -1 0 0\n", "") &&
        test_file_replace("COL 5 0 -1 0 0\n", "") &&
        test_file_replace("COL 6 0 -1 0 0\n", "") &&
        test_file_replace("HEAT 0 1 1 0 1 0 1 1 0 0 0 0 0 0 0 0 0 0 0\n",
                          "HEAT 0 1 1 0 1 0 1 1 0 0 0 0 0 0\n") &&
        test_file_replace("AUDIO 0 1\n", "AUDIO 0\n") &&
        test_file_replace("WORLD 0 0 0 0 0 0\n", "WORLD 0 0 0 0\n") &&
        test_file_replace("IV 0 0 0 0 0\n", "IV 0\n") &&
        test_file_replace("VISITED 1048576\n", "") &&
        save_valid() == 1;
    shift_set_difficulty(SHIFT_DIFF_CALM);
    shift_set_seed(4242);
    extra_ok = extra_ok && save_load() == 1 && shift_start_night() == 1 &&
        shift_seed() == 0 && shift_night() == 1 &&
        shift_difficulty() == SHIFT_DIFF_NORMAL &&
        shift_report_minute(0) == 0 && shift_report_minute(1) == 10 &&
        shift_report_minute(5) == 120 && shift_report_minute(6) == 0 &&
        audio_volume() == AUDIO_VOL_NORMAL && audio_is_muted() == 0 &&
        iv_fuse_blown() == 0 && iv_contactor_broken() == 0 &&
        iv_hose_loose() == 0 && heating_strainer_clogged() == 0 &&
        heating_apt_valve_closed() == 0 && heating_apartment_leak() == 0 &&
        shift_task_consequence(0) == SHIFT_CONS_NONE &&
        shift_task_consequence(4) == SHIFT_CONS_NONE &&
        map_visited_count() == 1 && map_room_visited(ROOM_HEAT) == 1;

    /* A version 3 save (0.21.0) is still read: the IV pressure sensor
       field and the visited mask get default values. */
    save_clear();
    extra_ok = extra_ok && save_game() == 1 &&
        test_file_replace("HUOLTO-SAVE 6", "HUOLTO-SAVE 3") &&
        test_file_replace("CHALLENGE 0\n", "") &&
        test_file_replace("NREPORTS 0\n", "") &&
        test_file_replace("COLLEAGUE 0\n", "") &&
        test_file_replace("COL 0 0 -1 0 0\n", "") &&
        test_file_replace("COL 1 0 -1 0 0\n", "") &&
        test_file_replace("COL 2 0 -1 0 0\n", "") &&
        test_file_replace("COL 3 0 -1 0 0\n", "") &&
        test_file_replace("COL 4 0 -1 0 0\n", "") &&
        test_file_replace("COL 5 0 -1 0 0\n", "") &&
        test_file_replace("COL 6 0 -1 0 0\n", "") &&
        test_file_replace("HEAT 0 1 1 0 1 0 1 1 0 0 0 0 0 0 0 0 0 0 0\n",
                          "HEAT 0 1 1 0 1 0 1 1 0 0 0 0 0 0 0 0 0\n") &&
        test_file_replace("WORLD 0 0 0 0 0 0\n", "WORLD 0 0 0 0\n") &&
        test_file_replace("IV 0 0 0 0 0\n", "IV 0 0 0 0\n") &&
        test_file_replace("VISITED 1048576\n", "") &&
        save_valid() == 1 && save_load() == 1 &&
        iv_pressure_sensor_fault() == 0 &&
        heating_pressure_sensor_mode() == 0 &&
        map_visited_count() == 1 && map_room_visited(ROOM_HEAT) == 1;

    shift_set_start_night(1);
    shift_set_seed(0);
    shift_set_difficulty(SHIFT_DIFF_NORMAL);
    audio_set_volume(AUDIO_VOL_NORMAL);
    audio_set_muted(0);

    save_clear();
    save_set_slot_base("HUOLTO");
    shift_set_difficulty(SHIFT_DIFF_NORMAL);
    audio_set_muted(0);
    shift_init();
    heating_init();
    iv_init();
    world_reset();
    map_set_room(ROOM_HEAT);
    player_init(2, 2);
    player_set_dir(DIR_DOWN);

    /* Test image: heat distribution room, player facing the door. */
    map_set_room(ROOM_HEAT);
    player_init(2, 10);
    player_set_dir(DIR_DOWN);
    draw_room();
    video_save_raw("TESTIMG.RAW");

    /* Audio smoke test: OPL2 writes for the pump hum, knock, footstep,
       door, alarm and chime must not hang. */
    audio_init();
    for (i = 0; i < 20; ++i)
        audio_refresh();
    audio_footstep();
    audio_door();
    audio_alarm();
    audio_paper();
    audio_order();
    audio_set_muted(1);
    for (i = 0; i < 20; ++i)
        audio_refresh();
    audio_chime();
    audio_set_muted(0);
    audio_refresh();
    audio_shutdown();

    video_set_mode(0x03);
    printf("TEST right wall x=%d (want 520)\n", x_wall);
    printf("TEST south wall y=%d (want 328)\n", y_wall);
    printf("TEST block y=%d (want 72)\n", y_block);
    printf("TEST front object=%d (want 0)\n", front);
    printf("TEST pickup=%d/%d second=%d/%d (want 1/1 0/1)\n",
           picked1, count1, picked2, count2);
    printf("TEST thermometer=%d measure=%d (want 1 1)\n",
           thermo_ok, measure_ok);
    printf("TEST heating pump=%d supply=%d return=%d pressure=%d\n",
           heating_pump_running(), heating_supply_temp(),
           heating_return_temp(), heating_pressure_dbar());
    printf("TEST heating primary=%d/%d diff=%d power=%d flow=%d\n",
           heating_primary_supply_temp(), heating_primary_return_temp(),
           heating_primary_pressure_diff_dbar(), heating_energy_power_kw(),
           heating_primary_flow_dl_h());
    printf("TEST heating target=%d valve=%d dhw=%d/%d normal=%d\n",
           heating_auto_supply_target(), heating_valve_position(),
           heating_dhw_temp(), heating_dhw_target_temp(), normal_ok);
    printf("TEST faults pump=%d pressure=%d valve=%d reset=%d (want 1 1 1 1)\n",
           pump_ok, press_ok, valve_ok, reset_ok);
    printf("TEST meter view board=%d front=%d (want 1 7)\n",
           board_ok, board_front);
    printf("TEST rooms=%d doors=%d walk=%d objects=%d tiles=%d (want 1 1 1 1 1)\n",
           rooms_ok, doors_ok, door_walk_ok, objects_ok, tiles_ok);
    printf("TEST radiator before=%d after=%d (want 0 1)\n",
           heat_before, heat_after);
    printf("TEST shift open=%d pump_fail=%d restart=%d again=%d/%d over=%d (want 1 1 1 1/1 1)\n",
           shift_open, pump_fail, pump_restart_ok, pump_again_run,
           pump_again_stop, over_ok);
    printf("TEST log opts=%d minutes=%d ok=%d ok2=%d (want 1 3 1 1)\n",
           log_opts_ok, log_minutes, log_ok, log2_ok);
    printf("TEST reports ok=%d (want 1)\n", reports_ok);
    printf("TEST pro price=%d order=%d done=%d cancel=%d\n",
           pro_price_ok, pro_order_ok, pro_done_ok, pro_cancel_ok);
    printf("TEST pro budget=%d pump=%d radiator=%d notes=%d (want 1)\n",
           pro_budget_ok, pro_pump_ok, pro_rad_ok, pro_note_ok);
    printf("TEST sensor=%d pipes=%d task4=%d (want 1 1 1)\n",
           sensor_ok, pipes_ok, task4_ok);
    printf("TEST sensors2=%d task56=%d (want 1 1)\n",
           sensor2_ok, task56_ok);
    printf("TEST fast=%d (want 1)\n", fast_ok);
    printf("TEST save=%d (want 1)\n", save_ok);
    test23_ok = run_test_v23();
    printf("TEST nights=%d (want 1)\n", nights_ok);
    printf("TEST extra=%d tools=%d diff=%d worse=%d save2=%d stats=%d (want 1)\n",
           extra_ok, tools_ok, diff_ok, worse_ok, v2_ok, stats_ok);
    printf("TEST v23=%d (want 1)\n", test23_ok);
    if (x_wall == 520 && y_wall == 328 && y_block == 72 &&
        front == 0 && picked1 == 1 && count1 == 1 &&
        picked2 == 0 && count2 == 1 && thermo_ok && measure_ok &&
        board_ok &&
        rooms_ok && doors_ok && door_walk_ok && objects_ok && tiles_ok &&
        normal_ok && pump_ok && press_ok && valve_ok && reset_ok &&
        heat_before == 0 && heat_after == 1 &&
        shift_open && pump_fail && pump_restart_ok &&
        pump_again_run == 1 && pump_again_stop && over_ok &&
        log_opts_ok && log_minutes == 3 && log_ok && log2_ok &&
        reports_ok && pro_price_ok && pro_order_ok && pro_done_ok &&
        pro_cancel_ok && pro_budget_ok && pro_pump_ok && pro_rad_ok &&
        pro_note_ok && sensor_ok && pipes_ok && task4_ok &&
        sensor2_ok && task56_ok && fast_ok && save_ok && nights_ok &&
        extra_ok && tools_ok && diff_ok && worse_ok && v2_ok && stats_ok &&
        test23_ok)
        printf("TEST OK\n");
    else
        printf("TEST FAIL\n");
}

static void run_shots(void)
{
    int i;

    video_set_mode(0x12);
    shift_init();
    map_set_room(ROOM_HEAT);

    player_init(16, 1);
    player_set_dir(DIR_RIGHT);
    draw_room();
    video_save_raw("SHOT1.RAW");

    /* Fast clock on: the HUD shows the F indicator. */
    shift_init();
    shift_toggle_time_fast();
    draw_room();
    video_save_raw("SHOT29.RAW");
    shift_init();

    /* Esc menu with the movement and clock hints. */
    draw_room();
    draw_menu(0, "");
    video_save_raw("SHOT30.RAW");

    draw_room();
    draw_tasks_panel();
    video_save_raw("SHOT2.RAW");

    world_use_object(world_object_at(4, 10));
    draw_room();
    draw_inventory_panel();
    video_save_raw("SHOT3.RAW");

    draw_room();
    draw_object_panel(0, 0, "");
    video_save_raw("SHOT4.RAW");

    /* Radiator panel in apartment 12 before and after the fixing
       action. */
    map_set_room(ROOM_APT12);
    player_init(2, 2);
    player_set_dir(DIR_UP);
    draw_room();
    draw_object_panel(world_object_at(2, 1), 0, "");
    video_save_raw("SHOT5.RAW");
    world_do_action(world_object_at(2, 1));
    draw_room();
    draw_object_panel(world_object_at(2, 1), 0,
                      "VENTTIILI AVATTU. PATTERI ALKAA LAMMETA.");
    video_save_raw("SHOT6.RAW");
    map_set_room(ROOM_HEAT);

    /* Meter view: normal state, low pressure and stopped pump. */
    heating_init();
    meter_view_draw();
    video_save_raw("SHOT7.RAW");

    heating_init();
    heating_set_pressure_fault(1);
    meter_view_draw();
    video_save_raw("SHOT8.RAW");

    heating_init();
    heating_set_pump_stopped(1);
    heating_set_pump_noise(1);
    meter_view_draw();
    video_save_raw("SHOT9.RAW");
    heating_init();

    /* Log view and shift summary. */
    shift_init();
    map_set_room(ROOM_APT12);
    world_do_action(world_object_at(2, 1));
    map_set_room(ROOM_HEAT);
    shift_log_task(0, 1);
    shift_log_task(1, 1);
    shift_log_task(2, 0);
    shift_advance_minutes(240);
    log_view_draw(0, 1, 1);
    video_save_raw("SHOT10.RAW");
    log_view_draw(1, 1, 1);
    video_save_raw("SHOT11.RAW");
    summary_view_draw();
    video_save_raw("SHOT12.RAW");

    /* Phone report views: understated and overstated urgency. */
    shift_init();
    shift_advance_minutes(10);
    report_view_draw(1);
    video_save_raw("SHOT13.RAW");

    shift_init();
    shift_advance_minutes(30);
    report_view_draw(2);
    video_save_raw("SHOT14.RAW");

    /* Task list with all six reports arrived. */
    shift_advance_minutes(90);
    draw_room();
    draw_tasks_panel();
    video_save_raw("SHOT15.RAW");

    /* Order screen without fault isolation (search fee added). */
    order_view_draw(1);
    video_save_raw("SHOT16.RAW");

    /* Pump repaired by an ordered professional: popup and summary. */
    shift_init();
    shift_advance_minutes(30);
    shift_log_task(2, 1);
    shift_order_do(2);
    shift_advance_minutes(210);
    pro_event_view_draw(2);
    video_save_raw("SHOT17.RAW");
    summary_view_draw();
    video_save_raw("SHOT18.RAW");
    shift_init();

    /* Porrashuone A, 1. kerros ja asunto 12. */
    map_set_room(ROOM_STAIR_A1);
    player_init(9, 10);
    player_set_dir(DIR_DOWN);
    draw_room();
    video_save_raw("SHOT19.RAW");

    map_set_room(ROOM_APT12);
    player_init(2, 2);
    player_set_dir(DIR_UP);
    draw_room();
    video_save_raw("SHOT20.RAW");

    /* Sensor fault: the automation shows supply 45 C while the analog
       meters and the contact thermometer show 22 C. */
    heating_init();
    heating_set_pressure_fault(1);
    heating_set_supply_sensor_fault(1);
    meter_view_draw();
    video_save_raw("SHOT21.RAW");

    meter_view_draw_with_result(world_measure_pipes());
    video_save_raw("SHOT22.RAW");
    heating_init();

    /* Phone report for task 4 and the maintenance log with six tasks. */
    shift_init();
    shift_advance_minutes(60);
    report_view_draw(3);
    video_save_raw("SHOT23.RAW");

    log_view_draw(0, 3, 1);
    video_save_raw("SHOT24.RAW");

    /* Outdoor temperature sensor fault: the automation shows +10 C and
       lowers the heating curve target to 30 C, so the radiators stay
       lukewarm. */
    heating_init();
    heating_set_outdoor_sensor_fault(1);
    meter_view_draw();
    video_save_raw("SHOT25.RAW");
    heating_init();

    /* Hot water sensor fault: the true water is 22 C while the
       automation display shows the target 58 C. */
    heating_init();
    heating_set_dhw_sensor_fault(1);
    meter_view_draw();
    video_save_raw("SHOT26.RAW");
    heating_init();

    /* Phone report for task 5 and the maintenance log with six tasks. */
    shift_init();
    shift_advance_minutes(90);
    report_view_draw(4);
    video_save_raw("SHOT27.RAW");

    shift_advance_minutes(30);
    shift_log_task(1, 1);
    shift_order_do(1);
    log_view_draw(0, 4, 4);
    video_save_raw("SHOT28.RAW");

    /* Building 0.15.0: piha, porrashuoneet, asunnot ja kellaritilat. */
    map_set_room(ROOM_PIHA);
    player_init(10, 9);
    player_set_dir(DIR_UP);
    draw_room();
    video_save_raw("SHOT31.RAW");

    map_set_room(ROOM_PIHA);
    player_init(5, 6);
    player_set_dir(DIR_UP);
    draw_room();
    video_save_raw("SHOT32.RAW");

    map_set_room(ROOM_STAIR_B1);
    player_init(9, 10);
    player_set_dir(DIR_DOWN);
    draw_room();
    video_save_raw("SHOT33.RAW");

    map_set_room(ROOM_APT1);
    player_init(9, 10);
    player_set_dir(DIR_UP);
    draw_room();
    video_save_raw("SHOT34.RAW");

    map_set_room(ROOM_APT2);
    player_init(10, 10);
    player_set_dir(DIR_UP);
    draw_room();
    video_save_raw("SHOT35.RAW");

    map_set_room(ROOM_APT3);
    player_init(9, 10);
    player_set_dir(DIR_UP);
    draw_room();
    video_save_raw("SHOT36.RAW");

    map_set_room(ROOM_APT4);
    player_init(10, 10);
    player_set_dir(DIR_UP);
    draw_room();
    video_save_raw("SHOT37.RAW");

    /* Toisen asunnon patterin paneeli asunnossa 1. */
    heating_init();
    map_set_room(ROOM_APT1);
    player_init(2, 2);
    player_set_dir(DIR_UP);
    draw_room();
    draw_object_panel(world_object_at(2, 1), 0, "");
    video_save_raw("SHOT38.RAW");

    map_set_room(ROOM_APT6);
    player_init(10, 10);
    player_set_dir(DIR_UP);
    draw_room();
    video_save_raw("SHOT39.RAW");

    map_set_room(ROOM_KELLARI);
    player_init(9, 10);
    player_set_dir(DIR_UP);
    draw_room();
    video_save_raw("SHOT40.RAW");

    map_set_room(ROOM_VENT);
    player_init(8, 4);
    player_set_dir(DIR_UP);
    draw_room();
    video_save_raw("SHOT41.RAW");

    map_set_room(ROOM_ELECTRIC);
    player_init(5, 3);
    player_set_dir(DIR_UP);
    draw_room();
    video_save_raw("SHOT42.RAW");

    map_set_room(ROOM_STORAGE);
    player_init(4, 3);
    player_set_dir(DIR_UP);
    draw_room();
    video_save_raw("SHOT43.RAW");

    /* 0.16.0: start menu with a save (JATKA PELIA visible) and the
       Esc menu with TALLENNA PELI and the saved message. */
    draw_start_menu(1, 1);
    video_save_raw("SHOT44.RAW");

    map_set_room(ROOM_HEAT);
    player_init(2, 10);
    player_set_dir(DIR_DOWN);
    draw_room();
    draw_menu(1, "PELI TALLENNETTU.");
    video_save_raw("SHOT45.RAW");

    /* 0.17.0: night 2 task list and log view with carried tasks. */
    shift_init();
    shift_advance_minutes(120);
    for (i = 0; i < 6; ++i)
        shift_ack_report(i);
    heating_open_radiator_valve();  /* slot 0 fixed */
    shift_log_task(1, 1);           /* slot 1 HANDED, carries */
    shift_log_task(2, 0);           /* slot 2 LOGGED, carries */
    shift_log_task(5, 1);
    shift_order_do(5);              /* slot 5 PRO at 232 */
    shift_advance_minutes(105);
    shift_ack_pro_event(5);
    shift_finish_night();
    shift_next_night();
    map_set_room(ROOM_HEAT);
    player_init(2, 2);
    player_set_dir(DIR_DOWN);
    draw_room();
    draw_tasks_panel();
    video_save_raw("SHOT46.RAW");
    log_view_draw(0, 0, 1);
    video_save_raw("SHOT47.RAW");

    /* U1: stuck control valve. */
    heating_init();
    heating_set_valve_stuck(1);
    meter_view_draw();
    video_save_raw("SHOT48.RAW");

    /* U2: return sensor stuck at 45 C, real return 31 C. */
    heating_init();
    heating_set_return_sensor_fault(1);
    heating_open_radiator_valve();
    meter_view_draw();
    video_save_raw("SHOT49.RAW");

    /* U3: outdoor sensor stuck at -25 C. */
    heating_init();
    heating_set_outdoor_sensor_mode(2);
    meter_view_draw();
    video_save_raw("SHOT50.RAW");

    /* U4: hot water sensor shows 22 C, real water 75 C. */
    heating_init();
    heating_set_dhw_sensor_mode(2);
    meter_view_draw();
    video_save_raw("SHOT51.RAW");

    /* Final campaign summary after three nights. */
    shift_init();
    shift_advance_minutes(120);
    for (i = 0; i < 6; ++i)
        shift_ack_report(i);
    for (i = 1; i < 6; ++i)
        shift_log_task(i, 1);
    heating_open_radiator_valve();
    shift_finish_night();
    shift_next_night();
    shift_ack_report(0);
    shift_log_task(0, 1);
    shift_order_do(0);
    shift_advance_minutes(123);
    shift_ack_pro_event(0);
    shift_finish_night();
    shift_next_night();
    shift_ack_report(0);
    shift_log_task(0, 1);
    shift_order_do(0);
    shift_advance_minutes(123);
    shift_ack_pro_event(0);
    shift_finish_night();
    final_view_draw();
    video_save_raw("SHOT52.RAW");

    /* Night 2 fresh template 6 7 10 3 4 12 (U1, U2, U5, U7). It is
       reached by fixing all six tasks on night 1. */
    shift_init();
    shift_advance_minutes(120);
    for (i = 0; i < 6; ++i)
        shift_ack_report(i);
    heating_open_radiator_valve();
    for (i = 1; i < 6; ++i) {
        shift_log_task(i, 1);
        shift_order_do(i);
    }
    shift_advance_minutes(210);
    for (i = 1; i < 6; ++i)
        shift_ack_pro_event(i);
    shift_finish_night();
    shift_next_night();
    shift_advance_minutes(120);
    for (i = 0; i < 6; ++i)
        shift_ack_report(i);
    map_set_room(ROOM_HEAT);
    player_init(2, 2);
    player_set_dir(DIR_DOWN);
    draw_room();
    draw_tasks_panel();
    video_save_raw("SHOT53.RAW");

    /* U5: pump stopped. */
    heating_init();
    heating_set_pump_stopped(1);
    meter_view_draw();
    video_save_raw("SHOT54.RAW");

    /* U6: return sensor stuck at 25 C. */
    heating_init();
    heating_set_return_sensor_mode(2);
    heating_open_radiator_valve();
    meter_view_draw();
    video_save_raw("SHOT55.RAW");

    /* U7: hot water sensor shows 45 C, real water 75 C. */
    heating_init();
    heating_set_dhw_sensor_mode(3);
    meter_view_draw();
    video_save_raw("SHOT56.RAW");

    /* U8: supply sensor shows 60 C, real supply 22 C. */
    heating_init();
    heating_set_supply_sensor_mode(2);
    meter_view_draw();
    video_save_raw("SHOT57.RAW");

    /* 0.20.0: slot menu, difficulty menu, help screen and the Esc menu
       with the mute item. */
    draw_slot_menu(2, 0, "");
    video_save_raw("SHOT58.RAW");

    draw_difficulty_menu(0, "UUSI PELI");
    video_save_raw("SHOT59.RAW");

    help_view_draw();
    video_save_raw("SHOT60.RAW");

    draw_room();
    audio_set_muted(1);
    draw_menu(2, "AANET POIS.");
    video_save_raw("SHOT61.RAW");
    audio_set_muted(0);

    /* Tool cart with the thermal camera bought from the budget. */
    shift_set_difficulty(SHIFT_DIFF_NORMAL);
    world_reset();
    shift_init();
    world_use_object(world_object_at(4, 10));
    world_buy_tool(WORLD_TOOL_CAMERA);
    map_set_room(ROOM_HEAT);
    player_init(4, 9);
    player_set_dir(DIR_DOWN);
    draw_room();
    draw_object_panel(world_object_at(4, 10), 0,
                      "OSTIT LAMPOKAMERAN. BUDJETTIA JALJELLA 700 EUR.");
    video_save_raw("SHOT62.RAW");

    /* Pressure sensor fault: automation shows 0.7 bar and alarms while
       the analog gauge shows 1.4 bar and the network is cold. */
    heating_init();
    heating_set_pressure_sensor_fault(1);
    meter_view_draw();
    video_save_raw("SHOT63.RAW");
    heating_init();

    /* Night 4 with seven tasks: reach it by fixing all six tasks on
       nights 1-3. */
    shift_init();
    shift_advance_minutes(120);
    for (i = 0; i < 6; ++i)
        shift_ack_report(i);
    heating_open_radiator_valve();
    for (i = 1; i < 6; ++i) {
        shift_log_task(i, 1);
        shift_order_do(i);
    }
    shift_advance_minutes(210);
    for (i = 1; i < 6; ++i)
        shift_ack_pro_event(i);
    shift_finish_night();
    shift_next_night();
    shift_advance_minutes(120);
    for (i = 0; i < 6; ++i)
        shift_ack_report(i);
    heating_restart_pump();
    shift_notify_pump_restarted();
    for (i = 0; i < 6; ++i)
        shift_log_task(i, 1);
    for (i = 0; i < 6; ++i)
        if (i != 2)
            shift_order_do(i);
    shift_advance_minutes(135);
    for (i = 0; i < 6; ++i)
        if (i != 2)
            shift_ack_pro_event(i);
    shift_finish_night();
    shift_next_night();
    shift_advance_minutes(120);
    for (i = 0; i < 6; ++i)
        shift_ack_report(i);
    heating_open_radiator_valve();
    for (i = 1; i < 6; ++i)
        shift_log_task(i, 1);
    for (i = 1; i < 6; ++i)
        shift_order_do(i);
    shift_advance_minutes(210);
    for (i = 1; i < 6; ++i)
        shift_ack_pro_event(i);
    shift_finish_night();
    shift_next_night();

    shift_advance_minutes(120);
    for (i = 0; i < 7; ++i)
        shift_ack_report(i);
    report_view_draw(0);
    video_save_raw("SHOT64.RAW");

    map_set_room(ROOM_HEAT);
    player_init(2, 2);
    player_set_dir(DIR_DOWN);
    draw_room();
    draw_tasks_panel();
    video_save_raw("SHOT65.RAW");

    log_view_draw(0, 0, 1);
    video_save_raw("SHOT66.RAW");

    /* Three professionals ordered on night 4; the flow switch task is
       done at 234 minutes. */
    shift_log_task(1, 1);
    shift_log_task(2, 1);
    shift_log_task(3, 1);
    shift_order_do(1);
    shift_order_do(2);
    shift_order_do(3);
    shift_advance_minutes(105);
    shift_ack_pro_event(2);
    log_view_draw(0, 2, 1);
    video_save_raw("SHOT67.RAW");

    summary_view_draw();
    video_save_raw("SHOT68.RAW");

    /* 0.21.0: practice night menu, start menu, night 5, IV electrical
       faults, strainer, apartment leak, resident valve, weather,
       statistics screen and a summary with consequences. */
    draw_night_menu(SHIFT_NIGHTS - 1);
    video_save_raw("SHOT69.RAW");

    audio_set_volume(AUDIO_VOL_NORMAL);
    draw_start_menu(0, 0);
    video_save_raw("SHOT70.RAW");

    shift_set_start_night(5);
    shift_set_seed(0);
    shift_init();
    shift_advance_minutes(120);
    for (i = 0; i < 7; ++i)
        shift_ack_report(i);
    report_view_draw(4);
    video_save_raw("SHOT71.RAW");

    map_set_room(ROOM_HEAT);
    player_init(2, 2);
    player_set_dir(DIR_DOWN);
    draw_room();
    draw_tasks_panel();
    video_save_raw("SHOT72.RAW");

    log_view_draw(0, 0, 1);
    video_save_raw("SHOT73.RAW");

    /* IV unit: blown fuse, then broken contactor. */
    map_set_room(ROOM_VENT);
    player_init(8, 4);
    player_set_dir(DIR_UP);
    draw_room();
    draw_object_panel(world_object_at(8, 3), 0,
                      "KONE SEISOO. EI AANIA.");
    video_save_raw("SHOT74.RAW");

    shift_init();
    iv_init();
    iv_set_contactor_broken(1);
    draw_room();
    draw_object_panel(world_object_at(8, 3), 0, "SULAKE EHJA. KONTAKTORI EI VEDA.");
    video_save_raw("SHOT75.RAW");

    /* Clogged strainer: network runs at half flow, radiators haalea. */
    heating_init();
    heating_set_strainer_clogged(1);
    meter_view_draw();
    video_save_raw("SHOT76.RAW");
    heating_init();

    /* Apartment water leak and the resident's own closed valve. */
    heating_init();
    heating_set_apartment_leak(1);
    map_set_room(ROOM_APT4);
    player_init(18, 2);
    player_set_dir(DIR_UP);
    draw_room();
    draw_object_panel(world_object_at(18, 1), 0,
                      "KYLPYHUONEESSA ON VETTA LATTIALLA.");
    video_save_raw("SHOT77.RAW");
    heating_init();
    heating_set_apt_valve_closed(6);
    map_set_room(ROOM_APT6);
    player_init(17, 2);
    player_set_dir(DIR_UP);
    draw_room();
    draw_object_panel(world_object_at(17, 1), 0, "PATTERI ON KYLMAA.");
    video_save_raw("SHOT78.RAW");

    /* Deepening frost at the end of the night: -18 C, target 52 C. */
    heating_init();
    heating_set_outdoor_temp(SHIFT_WEATHER_END_C);
    meter_view_draw();
    video_save_raw("SHOT79.RAW");

    /* Full statistics screen with a temporary record file. */
    remove("HSHOT.REC");
    stats_set_file("HSHOT.REC");
    stats_set_date("2026-12-24");
    stats_record(29, 7, 2140, SHIFT_DIFF_NORMAL, 7, "");
    stats_record(24, 6, 2680, SHIFT_DIFF_CALM, 7, "KOKO_KAMPANJA");
    stats_record(30, 7, 1900, SHIFT_DIFF_BUSY, 1, "KOYHA_YO");
    stats_view_draw();
    video_save_raw("SHOT80.RAW");
    remove("HSHOT.REC");
    stats_set_file("HUOLTO.REC");
    stats_set_date("");

    /* Night 5 summary with the consequences of untreated severe faults. */
    shift_set_start_night(5);
    shift_set_seed(0);
    shift_init();
    shift_advance_minutes(120);
    for (i = 0; i < 7; ++i)
        shift_ack_report(i);
    shift_finish_night();
    summary_view_draw();
    video_save_raw("SHOT81.RAW");

    /* 0.22.0: floor map, return sensor wiring fault, masked low
       pressure and faulty IV pressure sensor. SHOT86-87 now show
       the night 7 task list and summary (SHIFT_NIGHTS). */
    shift_set_start_night(5);
    shift_set_seed(0);
    shift_init();
    map_reset_visited();
    map_visit_room(ROOM_HEAT);
    map_visit_room(ROOM_KELLARI);
    map_visit_room(ROOM_VENT);
    map_visit_room(ROOM_ELECTRIC);
    map_visit_room(ROOM_APT4);
    map_visit_room(ROOM_APT6);
    map_visit_room(ROOM_APT10);
    map_visit_room(ROOM_STAIR_A1);
    map_visit_room(ROOM_STAIR_A2);
    map_visit_room(ROOM_STAIR_B1);
    map_visit_room(ROOM_STAIR_B2);
    map_visit_room(ROOM_PIHA);
    map_set_room(ROOM_VENT);
    floormap_draw();
    video_save_raw("SHOT82.RAW");

    heating_init();
    heating_set_return_sensor_mode(3);
    meter_view_draw();
    video_save_raw("SHOT83.RAW");

    heating_init();
    heating_set_pressure_sensor_mode(2);
    meter_view_draw();
    video_save_raw("SHOT84.RAW");

    heating_init();
    iv_init();
    iv_set_pressure_sensor_fault(1);
    map_set_room(ROOM_VENT);
    player_init(8, 4);
    player_set_dir(DIR_UP);
    draw_room();
    draw_object_panel(world_object_at(8, 3), 0,
                      "YLEISMITTARI: PAINE-EROANTURI VIALLINEN.");
    video_save_raw("SHOT85.RAW");

    shift_set_start_night(SHIFT_NIGHTS);
    shift_set_seed(0);
    shift_init();
    shift_advance_minutes(120);
    for (i = 0; i < 7; ++i)
        shift_ack_report(i);
    map_set_room(ROOM_HEAT);
    player_init(2, 2);
    player_set_dir(DIR_DOWN);
    draw_room();
    draw_tasks_panel();
    video_save_raw("SHOT86.RAW");

    /* Night 7 summary: all seven tasks handled. */
    shift_log_task(0, 1);
    shift_log_task(1, 1);
    shift_log_task(2, 1);
    shift_order_do(0);
    shift_order_do(1);
    shift_order_do(2);
    heating_open_radiator_valve();
    heating_restart_pump();
    heating_set_strainer_clogged(0);
    shift_log_task(3, 0);
    shift_log_task(4, 0);
    shift_log_task(5, 0);
    shift_log_task(6, 0);
    shift_advance_minutes(240);
    shift_ack_pro_event(0);
    shift_ack_pro_event(1);
    shift_ack_pro_event(2);
    shift_finish_night();
    summary_view_draw();
    video_save_raw("SHOT87.RAW");

    shift_set_start_night(1);
    shift_set_seed(0);
    map_reset_visited();
    map_set_room(ROOM_HEAT);
    video_set_mode(0x03);
    printf("SHOTS OK\n");
}

int main(int argc, char *argv[])
{
    int key, old_x, old_y;
    int script_mode = 0;
    int running = 1;
    int pending = 0;
    int move_dx = 0, move_dy = 0;
    int move_fast = 0;
    int step, moved, dx, dy, nx, ny;

    if (argc > 1 && strcmp(argv[1], "test") == 0) {
        video_set_mode(0x12);
        run_test();
        return 0;
    }
    if (argc > 1 && strcmp(argv[1], "shots") == 0) {
        run_shots();
        return 0;
    }
    if (argc > 2 && strcmp(argv[1], "play") == 0) {
        if (!script_start(argv[2])) {
            printf("HUOLTO.EXE %s - playtest: script error\n", GAME_VERSION);
            return 2;
        }
        script_mode = 1;
    }

    video_set_mode(0x12);
    input_init();
    audio_init();
    if (!start_session()) {
        audio_shutdown();
        video_set_mode(0x03);
        if (script_mode) {
            script_stop();
            printf("HUOLTO.EXE %s - playtest %s\n", GAME_VERSION,
                   script_passed() ? "OK" : "FAIL");
            return script_passed() ? 0 : 1;
        }
        return 0;
    }
    draw_room();

    while (running) {
        if (script_mode && script_finished())
            break;
        video_wait_vsync();
        ++hint_frame;
        audio_refresh();
        if (!script_mode)
            shift_tick();
        if (shift_is_over()) {
            if (!night_end_flow()) {
                running = 0;
                break;
            }
            pending = 0;
            move_dx = 0;
            move_dy = 0;
            move_fast = 0;
            draw_room();
            continue;
        }
        if (check_reports())
            draw_room();
        if (check_pro_events())
            draw_room();
        if (check_col_events())
            draw_room();
        draw_clock();
        animate_hints();
        key = input_read_key();
        if (key != 0) {
            if (key == KEY_ESC) {
                pending = 0;
                if (run_menu())
                    running = 0;
                else
                    draw_room();
                continue;
            }
            if ((key & 0xFF) == 'm' || (key & 0xFF) == 'M') {
                pending = 0;
                show_tasks_panel();
                draw_room();
                continue;
            }
            if ((key & 0xFF) == 'i' || (key & 0xFF) == 'I') {
                pending = 0;
                show_inventory_panel();
                draw_room();
                continue;
            }
            if ((key & 0xFF) == 'k' || (key & 0xFF) == 'K') {
                pending = 0;
                show_log_view();
                draw_room();
                continue;
            }
            if ((key & 0xFF) == 'h' || (key & 0xFF) == 'H') {
                pending = 0;
                help_view_show();
                draw_room();
                continue;
            }
            if ((key & 0xFF) == 'p' || (key & 0xFF) == 'P') {
                pending = 0;
                floormap_show();
                draw_room();
                continue;
            }
            if ((key & 0xFF) == 'j' || (key & 0xFF) == 'J') {
                pending = 0;
                diary_view_show();
                draw_room();
                continue;
            }
            if ((key & 0xFF) == 'f' || (key & 0xFF) == 'F') {
                pending = 0;
                shift_toggle_time_fast();
                draw_hud(1);
                continue;
            }
            if (key == KEY_ENTER) {
                int obj;

                pending = 0;
                if (enter_door()) {
                    audio_door();
                    draw_room();
                    continue;
                }
                obj = front_object();
                if (obj >= 0) {
                    if (world_object_opens_meter_view(obj))
                        meter_view_show();
                    else
                        show_object_panel(obj);
                    draw_room();
                }
                continue;
            }

            /* Arrow keys queue a short movement. The movement is
               drawn in small steps on each frame, so the character
               glides instead of jumping on every key repeat. */
            nx = 0;
            ny = 0;
            if (key == KEY_UP)
                ny = -1;
            else if (key == KEY_DOWN)
                ny = 1;
            else if (key == KEY_LEFT)
                nx = -1;
            else if (key == KEY_RIGHT)
                nx = 1;
            else
                continue;
            if (nx != move_dx || ny != move_dy) {
                move_dx = nx;
                move_dy = ny;
                pending = 0;
            }
            /* Shift held down gives four times faster movement. */
            queue_move(&pending, &move_fast, input_shift_down());
        }

        if (pending <= 0)
            continue;
        step = move_frame_step(pending, move_fast);
        old_x = player_x();
        old_y = player_y();
        player_move(move_dx * step, move_dy * step);
        dx = player_x() - old_x;
        if (dx < 0)
            dx = -dx;
        dy = player_y() - old_y;
        if (dy < 0)
            dy = -dy;
        moved = dx + dy;
        if (moved == 0)
            pending = 0;
        else
            pending -= moved;

        if (player_x() != old_x || player_y() != old_y) {
            player_draw();
            draw_hud(0);
            audio_footstep();
        }
    }

    audio_shutdown();
    video_set_mode(0x03);
    if (script_mode) {
        script_stop();
        printf("HUOLTO.EXE %s - playtest %s\n", GAME_VERSION,
               script_passed() ? "OK" : "FAIL");
        return script_passed() ? 0 : 1;
    }
    printf("HUOLTO.EXE %s - peli paattyi. x=%d y=%d\n",
           GAME_VERSION, player_x(), player_y());
    return 0;
}
