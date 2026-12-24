#include <stdio.h>
#include <string.h>
#include <time.h>
#include "video.h"
#include "font.h"
#include "input.h"
#include "map.h"
#include "player.h"
#include "ui.h"
#include "world.h"
#include "heating.h"
#include "meter_view.h"
#include "shift.h"
#include "shift_view.h"
#include "audio.h"
#include "save.h"
#include "script.h"

#define PLAYER_SPEED 4
#define MOVE_STEP    2   /* pixels drawn per frame while a key repeats */
#define KEY_STEP     5   /* pixels added per arrow key press/repeat */
#define MOVE_PENDING 10  /* max stored distance waiting for the next frame */
#define FAST_FACTOR  4   /* Shift + arrow moves four times faster */
#define FAST_STEP    (MOVE_STEP * FAST_FACTOR)
#define FAST_KEY_STEP (KEY_STEP * FAST_FACTOR)
#define FAST_PENDING (MOVE_PENDING * FAST_FACTOR)
#define GAME_VERSION "0.17.0"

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
    if (shift_time_fast())
        font_draw_text(76, 452, "F = NOPEA AIKA x8", 14, 1);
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

static void draw_room(void)
{
    map_draw();
    player_forget();
    player_draw();
    draw_hud(1);
}

static void draw_tasks_panel(void)
{
    int i, n, open, st, task, urg;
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
        ui_text(36, 52 + i * 55, shift_task_title(task), color);
        urg = shift_task_urgency(task);
        font_draw_text(604 - font_text_width(shift_urgency_text(urg), 1),
                       56 + i * 55, shift_urgency_text(urg),
                       (unsigned char)shift_urgency_color(urg), 1);
        shift_report_time_text(task, clk);
        sprintf(buf, "TILA: %s   ILMOITUS KLO %s%s",
                shift_task_status_text(task), clk,
                shift_task_carried(task) ? "   JATKUU EDELTA YOLTA" : "");
        font_draw_text(48, 71 + i * 55, buf, UI_HINT, 1);
        sprintf(buf, "%s: %s", shift_report_place(task),
                shift_report_line(task, 0));
        font_draw_text(48, 83 + i * 55, buf, UI_TEXT, 1);
    }
    sprintf(buf, "AVOIMIA TYO: %d", open);
    ui_text(36, 372, buf, UI_TITLE);
    ui_text(36, 392, "ESC = SULJE  K = KIRJAUS", UI_HINT);
}

static void draw_inventory_panel(void)
{
    int i, n;

    ui_panel(16, 56, 608, 220, "INVENTAARIO");
    n = world_inventory_count();
    if (n == 0) {
        ui_text(36, 108, "TYHJA. TYOKALUT OVAT AUTOSSA.", UI_TEXT);
    } else {
        for (i = 0; i < n; ++i)
            ui_text(36, 108 + i * 30, world_inventory_item(i), UI_TEXT);
    }
    if (world_has_thermometer()) {
        ui_text(36, 148, "KAYTA ESINEEN PANEELISSA:", UI_HINT);
        ui_text(36, 172, "L = MITTAA LAMPOTILA.", UI_HINT);
        ui_text(36, 196, "L = MITTAA MYOS MITTARINAKYMASSA.", UI_HINT);
    }
    ui_text(36, 244, "ESC = SULJE", UI_HINT);
}

static void draw_object_panel(int index, int picked, const char *result)
{
    char hint[64];
    const char *label;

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
    if (world_has_thermometer() && world_object_can_measure(index))
        ui_text(36, 236, "L = MITTAA LAMPOTILA", UI_HINT);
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

static void center_text(int y, const char *text, unsigned char color,
                        int scale)
{
    font_draw_text((VGA_WIDTH - font_text_width(text, scale)) / 2, y, text,
                   color, scale);
}

/* Esc menu: JATKA / TALLENNA PELI / LOPETA. A message line shows the
   result of the last save. */
static void draw_menu(int sel, const char *message)
{
    ui_panel(160, 40, 320, 336, "VALIKKO");
    ui_text(188, 104, ">", sel == 0 ? UI_TITLE : UI_BG);
    ui_text(212, 104, "JATKA", UI_TEXT);
    ui_text(188, 138, ">", sel == 1 ? UI_TITLE : UI_BG);
    ui_text(212, 138, "TALLENNA PELI", UI_TEXT);
    ui_text(188, 172, ">", sel == 2 ? UI_TITLE : UI_BG);
    ui_text(212, 172, "LOPETA", UI_TEXT);
    if (message != 0 && message[0] != 0)
        center_text(208, message, UI_TITLE, 2);
    center_text(250, "SHIFT + NUOLI = NOPEA LIIKE", UI_HINT, 1);
    center_text(266, "F = NOPEA AIKA x8", UI_HINT, 1);
    center_text(286, "MUISTA TALLENTAA ENNEN LOPETUSTA.", UI_HINT, 1);
    center_text(340, "ENTER = VALITSE", UI_HINT, 1);
}

/* Returns 1 if the player chose to quit. */
static int run_menu(void)
{
    int key, sel;
    char msg[40];

    sel = 0;
    msg[0] = 0;
    for (;;) {
        draw_menu(sel, msg);
        key = ui_wait_key();
        if (key == KEY_UP)
            sel = (sel == 0) ? 2 : sel - 1;
        else if (key == KEY_DOWN)
            sel = (sel == 2) ? 0 : sel + 1;
        else if (key == KEY_ESC)
            return 0;
        else if (key == KEY_ENTER) {
            if (sel == 0)
                return 0;
            if (sel == 1) {
                if (save_game())
                    strcpy(msg, "PELI TALLENNETTU.");
                else
                    strcpy(msg, save_error_text());
            } else {
                return 1;
            }
        }
    }
}

/* Start menu shown before the first night: UUSI PELI, JATKA PELIA
   (only when a valid save exists) and LOPETA. */
static void draw_start_menu(int sel, int can_continue, int night)
{
    int i, count, y;
    const char *label;
    char cont[40];

    video_clear(0);
    center_text(56, "HUOLTOMIES - YOVUORO", UI_TITLE, 2);
    center_text(88, "KERROSTALON YOVUORO", UI_HINT, 1);
    ui_panel(150, 130, 340, 236, "PAAVALIKKO");
    count = can_continue ? 3 : 2;
    for (i = 0; i < count; ++i) {
        if (i == 0)
            label = "UUSI PELI";
        else if (can_continue && i == 1) {
            sprintf(cont, "JATKA PELIA (YO %d/%d)", night, SHIFT_NIGHTS);
            label = cont;
        } else
            label = "LOPETA";
        y = 194 + i * 36;
        ui_text(192, y, ">", i == sel ? UI_TITLE : UI_BG);
        ui_text(216, y, label, UI_TEXT);
    }
    center_text(392, "YLOS/ALAS = VALITSE   ENTER = VAHVISTA", UI_HINT, 1);
    center_text(412, "ESC = LOPETA", UI_HINT, 1);
}

/* Returns 0 = new game, 1 = continue, 2 = quit. */
static int run_start_menu(void)
{
    int key, sel, can, count, night;

    can = save_valid();
    night = can ? save_night() : 0;
    count = can ? 3 : 2;
    sel = can ? 1 : 0;
    for (;;) {
        draw_start_menu(sel, can, night);
        key = ui_wait_key();
        if (key == KEY_UP)
            sel = (sel + count - 1) % count;
        else if (key == KEY_DOWN)
            sel = (sel + 1) % count;
        else if (key == KEY_ESC)
            return 2;
        else if (key == KEY_ENTER) {
            if (!can)
                return (sel == 0) ? 0 : 2;
            return sel;
        }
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
        save_clear();
        return 0;
    }
    if (!shift_next_night())
        return 0;
    map_set_room(ROOM_HEAT);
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

/* Choose and start a new game or load a saved game. Returns 0 if the
   player chose LOPETA. */
static int start_session(void)
{
    int choice;

    for (;;) {
        choice = run_start_menu();
        if (choice == 2)
            return 0;
        if (choice == 1) {
            if (save_load())
                return 1;
            notice_show("TALLENNUS", "TALLENNUS EI KELPAA.", "");
            continue;
        }
        if (save_valid()) {
            if (!confirm_new_game())
                continue;
            save_clear();
        }
        shift_init();
        world_reset();
        map_set_room(ROOM_HEAT);
        player_init(2, 2);
        player_set_dir(DIR_DOWN);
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
        a->handled_total != b->handled_total)
        return 0;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        if (a->defs[i] != b->defs[i] ||
            a->log_opt[i] != b->log_opt[i] ||
            a->report_acked[i] != b->report_acked[i] ||
            a->order_state[i] != b->order_state[i] ||
            a->order_arrive[i] != b->order_arrive[i] ||
            a->order_finish[i] != b->order_finish[i] ||
            a->order_price[i] != b->order_price[i] ||
            a->pro_event_pending[i] != b->pro_event_pending[i] ||
            a->carried[i] != b->carried[i])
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
           a->radiator_valve_open == b->radiator_valve_open;
}

static int world_states_equal(const WorldState *a, const WorldState *b)
{
    return a->cart_used == b->cart_used &&
           a->has_thermometer == b->has_thermometer;
}

static int test_file_has(const char *needle)
{
    FILE *f;
    static char buf[1024];
    int n;

    f = fopen("HUOLTO.TST", "rb");
    if (f == 0)
        return 0;
    n = (int)fread(buf, 1, sizeof(buf) - 1, f);
    fclose(f);
    buf[n] = 0;
    return strstr(buf, needle) != 0;
}

static int test_file_replace(const char *from, const char *to)
{
    FILE *f;
    static char buf[1024];
    static char out[1024];
    int n, i, j, k, flen, tlen;
    char *pos;

    f = fopen("HUOLTO.TST", "rb");
    if (f == 0)
        return 0;
    n = (int)fread(buf, 1, sizeof(buf) - 1, f);
    fclose(f);
    buf[n] = 0;
    pos = strstr(buf, from);
    if (pos == 0)
        return 0;
    i = (int)(pos - buf);
    flen = (int)strlen(from);
    tlen = (int)strlen(to);
    if (n - flen + tlen >= (int)sizeof(out))
        return 0;
    for (j = 0; j < i; ++j)
        out[j] = buf[j];
    for (k = 0; k < tlen; ++k)
        out[j + k] = to[k];
    j += tlen;
    for (k = i + flen; k < n; ++k)
        out[j++] = buf[k];
    out[j] = 0;
    f = fopen("HUOLTO.TST", "wb");
    if (f == 0)
        return 0;
    if (fputs(out, f) == EOF) {
        fclose(f);
        return 0;
    }
    return fclose(f) == 0;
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

static void run_test(void)
{
    int i;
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
    unsigned long wait_start, wait_end;
    static ShiftState exp_ss, got_ss;
    static HeatingState exp_hs, got_hs;
    static WorldState exp_ws, got_ws;
    int exp_room, exp_x, exp_y, exp_dir;
    const char *restart_label;
    const char *restart_text;
    char clk[8];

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
                  shift_task_count() == 6 &&
                  shift_task_status(0) == SHIFT_TASK_OPEN &&
                  shift_task_status(1) == SHIFT_TASK_OPEN &&
                  shift_task_status(2) == SHIFT_TASK_OPEN &&
                  shift_task_status(3) == SHIFT_TASK_OPEN &&
                  shift_task_status(4) == SHIFT_TASK_OPEN &&
                  shift_task_status(5) == SHIFT_TASK_OPEN);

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
    task4_ok = (shift_task_count() == 6 &&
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
    world_reset();
    map_set_room(ROOM_HEAT);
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
    save_ok = save_ok && test_file_has("HUOLTO-SAVE 1\n") &&
              test_file_has("BUDGET_LEFT 510\n") &&
              test_file_has("BUDGET_SPENT 490\n") &&
              test_file_has("DEFS 0 1 2 3 4 5\n") &&
              test_file_has("TASK 1 1 1 1 110 230 190 0 0\n") &&
              test_file_has("TASK 2 -1 1 1 110 260 300 0 0\n") &&
              test_file_has("HEAT 0 1 1 0 1 1 1 2 1\n") &&
              test_file_has("WORLD 1 1\n") &&
              test_file_has("PLAYER 18 292 324 0\n") &&
              test_file_has("\nEND\n");

    /* Reset everything, then load the saved state back. */
    shift_init();
    heating_init();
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
              world_has_thermometer() == 1 && save_valid() == 1;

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
    map_set_room(ROOM_HEAT);
    player_init(2, 2);
    player_set_dir(DIR_UP);
    shift_advance_minutes(12);
    save_ok = save_ok && save_game() == 1;

    save_ok = save_ok && save_game() == 1 &&
              test_file_replace("HUOLTO-SAVE 1", "HUOLTO-SAVE 2") &&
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
              test_file_replace("DEFS 0 1 2 3 4 5\n", "") &&
              save_valid() == 0 && save_load() == 0 &&
              shift_minutes_elapsed() == 12;

    save_ok = save_ok && save_game() == 1 &&
              test_file_replace("DEFS 0 1 2 3 4 5", "DEFS 0 1 2 3 4 14") &&
              save_valid() == 0 && save_load() == 0 &&
              shift_minutes_elapsed() == 12;

    save_ok = save_ok && save_game() == 1 &&
              test_file_replace("DEFS 0 1 2 3 4 5", "DEFS 0 1 2 3 4 4") &&
              save_valid() == 0 && save_load() == 0 &&
              shift_minutes_elapsed() == 12;

    save_ok = save_ok && save_game() == 1 &&
              test_file_replace("HEAT 0 1 1 0 1 0 1 1 0",
                                "HEAT 0 1 1 0 1 0 3 1 0") &&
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
    save_set_file("HUOLTO.SAV");

    /* 0.17.0: three-night campaign. Tests use HUOLTO.TST. */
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
                test_file_has("DEFS 0 1 2 3 4 12\n") &&
                test_file_has("TASK 0 -1 1 0 -1 -1 0 0 1\n") &&
                test_file_has("TASK 1 1 1 0 -1 -1 0 0 1\n") &&
                test_file_has("TASK 2 0 1 0 -1 -1 0 0 1\n") &&
                test_file_has("TASK 3 -1 0 0 -1 -1 0 0 0\n") &&
                test_file_has("TASK 5 -1 0 0 -1 -1 0 0 0\n");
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

    /* A 0.16.0 save (NIGHT 1) is read as night 1. */
    nights_ok = nights_ok &&
                test_file_replace("NIGHT 2", "NIGHT 1") &&
                test_file_replace("DEFS 0 1 2 3 4 12",
                                  "DEFS 0 1 2 3 4 5") &&
                save_valid() == 1 && save_night() == 1 &&
                save_load() == 1 && shift_night() == 1 &&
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
    nights_ok = nights_ok && order_try == 1 &&
                shift_order_price(4) == 140 &&
                shift_budget_spent() == 480 && shift_budget_left() == 1410 &&
                heating_outdoor_sensor_fault() == 1;
    shift_advance_minutes(120);
    nights_ok = nights_ok && shift_order_state(4) == SHIFT_ORDER_DONE &&
                heating_outdoor_sensor_mode() == 0 &&
                heating_pump_running() == 0;
    shift_ack_pro_event(4);
    shift_finish_night();
    nights_ok = nights_ok && shift_handled_total() == 5 &&
                shift_spent_total() == 590 &&
                shift_budget_left() == 1410;
    night_try = shift_next_night();
    shift_get_state(&got_ss);
    nights_ok = nights_ok && night_try == 1 && shift_night() == 3 &&
                shift_is_last_night() == 1 &&
                got_ss.next_pump_stop == 30000 &&
                got_ss.defs[0] == 0 && got_ss.defs[1] == 1 &&
                got_ss.defs[2] == 2 && got_ss.defs[3] == 3 &&
                got_ss.defs[4] == 8 && got_ss.defs[5] == 9 &&
                shift_budget_available() == 2410 &&
                shift_budget_left() == 2410 && shift_budget_spent() == 0 &&
                shift_handled_total() == 5 && shift_spent_total() == 590 &&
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
                shift_budget_spent() == 140 && shift_budget_left() == 2270;
    shift_log_task(5, 1);
    order_try = shift_order_do(5);
    nights_ok = nights_ok && order_try == 1 &&
                shift_order_price(5) == 110 &&
                shift_budget_spent() == 250 && shift_budget_left() == 2160 &&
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
                shift_spent_total() == 840 &&
                shift_budget_left() == 2160 &&
                shift_is_last_night() == 1 &&
                strcmp(shift_campaign_grade_text(),
                       "KAMPANJA MENI KOHTUULLISESTI.") == 0;
    shift_finish_night();
    night_try = shift_next_night();
    nights_ok = nights_ok && night_try == 0 && shift_night() == 3 &&
                shift_handled_total() == 7 && shift_spent_total() == 840;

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
                shift_is_last_night() == 1 &&
                got_ss.defs[0] == 0 && got_ss.defs[1] == 11 &&
                got_ss.defs[2] == 2 && got_ss.defs[3] == 13 &&
                got_ss.defs[4] == 8 && got_ss.defs[5] == 9 &&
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
                test_file_has("HEAT 0 1 0 0 2 2 2 2 0\n");
    shift_init();
    heating_init();
    nights_ok = nights_ok && save_load() == 1 && shift_night() == 3 &&
                heating_supply_sensor_mode() == 2 &&
                heating_return_sensor_mode() == 2 &&
                heating_outdoor_sensor_mode() == 2 &&
                heating_dhw_sensor_mode() == 2 &&
                heating_pump_noise() == 1 && heating_pump_running() == 1;
    save_clear();

    /* Night 3: all six tasks handled; campaign totals reach 18/18. */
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
                heating_supply_temp() == 42 && heating_return_temp() == 38 &&
                heating_radiator_valve_open() == 1 &&
                shift_handled_total() == 12;
    shift_finish_night();
    nights_ok = nights_ok && shift_handled_total() == 18 &&
                shift_spent_total() == 2450 && shift_budget_left() == 550 &&
                shift_is_last_night() == 1 &&
                strcmp(shift_campaign_grade_text(),
                       "KOLME YOTA HOIDETTU ERINOMAISESTI.") == 0;
    shift_finish_night();
    night_try = shift_next_night();
    nights_ok = nights_ok && night_try == 0 && shift_night() == 3 &&
                shift_handled_total() == 18 && shift_spent_total() == 2450;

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

    save_clear();
    save_set_file("HUOLTO.SAV");
    shift_init();
    heating_init();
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
    for (i = 0; i < 20; ++i)
        audio_refresh();
    audio_chime();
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
    printf("TEST nights=%d (want 1)\n", nights_ok);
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
        sensor2_ok && task56_ok && fast_ok && save_ok && nights_ok)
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
    draw_start_menu(1, 1, 1);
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
        draw_clock();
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
