#include <stdio.h>
#include <string.h>
#include "save.h"
#include "shift.h"
#include "heating.h"
#include "world.h"
#include "map.h"
#include "player.h"

#define SAVE_LINE_MAX 160

static char save_file[64] = "HUOLTO.SAV";
static char save_tmp[64] = "HUOLTO.TMP";
static char save_error[48] = "";

static void set_error_text(int write_error)
{
    if (write_error)
        strcpy(save_error, "TALLENNUS EPAONNISTUI.");
    else
        strcpy(save_error, "TALLENNUS EI KELPAA.");
}

static void set_file_name(const char *name)
{
    int i, dot, slash;

    strncpy(save_file, name, sizeof(save_file) - 1);
    save_file[sizeof(save_file) - 1] = 0;
    strcpy(save_tmp, save_file);
    dot = -1;
    slash = -1;
    for (i = 0; save_tmp[i] != 0; ++i) {
        if (save_tmp[i] == '\\' || save_tmp[i] == '/' || save_tmp[i] == ':')
            slash = i;
        else if (save_tmp[i] == '.')
            dot = i;
    }
    if (dot > slash) {
        strcpy(save_tmp + dot + 1, "TMP");
    } else {
        strcat(save_tmp, ".TMP");
    }
}

void save_set_file(const char *name)
{
    if (name == 0 || name[0] == 0)
        return;
    set_file_name(name);
}

const char *save_error_text(void)
{
    return save_error;
}

int save_game(void)
{
    ShiftState ss;
    HeatingState hs;
    WorldState ws;
    FILE *f;
    int i, ok;

    shift_get_state(&ss);
    heating_get_state(&hs);
    world_get_state(&ws);

    f = fopen(save_tmp, "wb");
    if (f == 0) {
        set_error_text(1);
        return 0;
    }
    fprintf(f, "HUOLTO-SAVE 1\n");
    fprintf(f, "NIGHT %d\n", ss.night);
    fprintf(f, "ELAPSED %d\n", ss.elapsed_min);
    fprintf(f, "PUMP_STOP %d\n", ss.next_pump_stop);
    fprintf(f, "BUDGET_LEFT %ld\n", ss.budget_left);
    fprintf(f, "BUDGET_SPENT %ld\n", ss.budget_spent);
    fprintf(f, "SPENT_TOTAL %ld\n", ss.spent_total);
    fprintf(f, "HANDLED_TOTAL %d\n", ss.handled_total);
    fprintf(f, "DEFS");
    for (i = 0; i < SHIFT_TASK_COUNT; ++i)
        fprintf(f, " %d", ss.defs[i]);
    fprintf(f, "\n");
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        fprintf(f, "TASK %d %d %d %d %d %d %d %d %d\n",
                i, ss.log_opt[i], ss.report_acked[i],
                ss.order_state[i], ss.order_arrive[i],
                ss.order_finish[i], ss.order_price[i],
                ss.pro_event_pending[i], ss.carried[i]);
    }
    fprintf(f, "HEAT %d %d %d %d %d %d %d %d %d\n",
            hs.pump_stopped, hs.pump_noise_fault, hs.pressure_fault,
            hs.valve_stuck, hs.supply_sensor_fault, hs.return_sensor_fault,
            hs.outdoor_sensor_mode, hs.dhw_sensor_mode,
            hs.radiator_valve_open);
    fprintf(f, "WORLD %d %d\n", ws.cart_used, ws.has_thermometer);
    fprintf(f, "PLAYER %d %d %d %d\n",
            map_room(), player_x(), player_y(), player_dir());
    fprintf(f, "END\n");

    ok = (ferror(f) == 0);
    if (fclose(f) != 0)
        ok = 0;
    if (!ok) {
        remove(save_tmp);
        set_error_text(1);
        return 0;
    }

    /* Replace the old save only after the new one is fully written. */
    remove(save_file);
    if (rename(save_tmp, save_file) != 0) {
        remove(save_tmp);
        set_error_text(1);
        return 0;
    }
    save_error[0] = 0;
    return 1;
}

/* Read one line. Returns 1 for a line, 0 for end of file, -1 if the
   line is too long for the buffer. */
static int read_line(FILE *f, char *buf, int size)
{
    int len;

    if (fgets(buf, size, f) == 0)
        return 0;
    len = (int)strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[--len] = 0;
    } else if (len >= size - 1) {
        return -1;
    }
    if (len > 0 && buf[len - 1] == '\r')
        buf[--len] = 0;
    return 1;
}

static int line_to_long(const char *line, const char *key, long *out)
{
    int n;
    char tail;
    long v;

    n = (int)strlen(key);
    if (strncmp(line, key, n) != 0 || line[n] != ' ')
        return 0;
    if (sscanf(line + n + 1, "%ld %c", &v, &tail) != 1)
        return 0;
    *out = v;
    return 1;
}

static int read_long(FILE *f, const char *key, long *out)
{
    char line[SAVE_LINE_MAX];

    if (read_line(f, line, SAVE_LINE_MAX) != 1)
        return 0;
    return line_to_long(line, key, out);
}

/* Validate the player position against the saved room. All four
   corners of the 24 x 24 player must be on walkable floor. */
static int player_position_ok(int room, int x, int y, int dir)
{
    int right, bottom;

    if (room < 0 || room >= ROOM_COUNT)
        return 0;
    if (dir < 0 || dir > 3)
        return 0;
    right = x + PLAYER_SIZE - 1;
    bottom = y + PLAYER_SIZE - 1;
    if (x < 0 || y < 0)
        return 0;
    if (right >= MAP_COLS * TILE_SIZE || bottom >= MAP_ROWS * TILE_SIZE)
        return 0;
    if (map_room_is_solid(room, x / TILE_SIZE, y / TILE_SIZE))
        return 0;
    if (map_room_is_solid(room, right / TILE_SIZE, y / TILE_SIZE))
        return 0;
    if (map_room_is_solid(room, x / TILE_SIZE, bottom / TILE_SIZE))
        return 0;
    if (map_room_is_solid(room, right / TILE_SIZE, bottom / TILE_SIZE))
        return 0;
    return 1;
}

static int parse_save(ShiftState *ss, HeatingState *hs, WorldState *ws,
                      int *p_room, int *p_x, int *p_y, int *p_dir,
                      int report)
{
    FILE *f;
    char line[SAVE_LINE_MAX];
    char tail;
    long v, a[9];
    long budget_left, budget_spent, spent_total;
    int i, j, ok, room, px, py, dir;

    save_error[0] = 0;
    f = fopen(save_file, "rb");
    if (f == 0) {
        if (report)
            set_error_text(0);
        return 0;
    }
    ok = 0;

    if (read_line(f, line, SAVE_LINE_MAX) != 1 ||
        strcmp(line, "HUOLTO-SAVE 1") != 0)
        goto done;

    if (!read_long(f, "NIGHT", &v) || v < 1 || v > SHIFT_NIGHTS)
        goto done;
    ss->night = (int)v;

    if (!read_long(f, "ELAPSED", &v) ||
        v < 0 || v > SHIFT_ELAPSED_MAX)
        goto done;
    ss->elapsed_min = (int)v;

    if (!read_long(f, "PUMP_STOP", &v) || v < 0 || v > 30000)
        goto done;
    ss->next_pump_stop = (int)v;

    if (!read_long(f, "BUDGET_LEFT", &budget_left) ||
        budget_left < 0 || budget_left > 100000L)
        goto done;
    if (!read_long(f, "BUDGET_SPENT", &budget_spent) ||
        budget_spent < 0 || budget_spent > 100000L)
        goto done;
    if (!read_long(f, "SPENT_TOTAL", &spent_total) ||
        spent_total < 0 || spent_total > 100000L)
        goto done;
    if (!read_long(f, "HANDLED_TOTAL", &v) || v < 0 ||
        v > SHIFT_NIGHTS * SHIFT_TASK_COUNT)
        goto done;
    ss->handled_total = (int)v;

    if (read_line(f, line, SAVE_LINE_MAX) != 1 ||
        sscanf(line, "DEFS %ld %ld %ld %ld %ld %ld %c",
               &a[0], &a[1], &a[2], &a[3], &a[4], &a[5], &tail) != 6)
        goto done;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        if (a[i] < 0 || a[i] > 13)
            goto done;
        for (j = i + 1; j < SHIFT_TASK_COUNT; ++j)
            if (a[i] == a[j])
                goto done;
        ss->defs[i] = (int)a[i];
    }

    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        if (read_line(f, line, SAVE_LINE_MAX) != 1 ||
            sscanf(line, "TASK %ld %ld %ld %ld %ld %ld %ld %ld %ld %c",
                   &a[0], &a[1], &a[2], &a[3], &a[4], &a[5], &a[6],
                   &a[7], &a[8], &tail) != 9)
            goto done;
        if (a[0] != i)
            goto done;
        if (a[1] < -1 || a[1] > 1)
            goto done;
        if (a[2] < 0 || a[2] > 1)
            goto done;
        if (a[3] < SHIFT_ORDER_NONE || a[3] > SHIFT_ORDER_DONE)
            goto done;
        if (a[4] < -1 || a[4] > 30000)
            goto done;
        if (a[5] < -1 || a[5] > 30000)
            goto done;
        if (a[6] < 0 || a[6] > 1000)
            goto done;
        if (a[7] < 0 || a[7] > 1 || a[8] < 0 || a[8] > 1)
            goto done;
        ss->log_opt[i] = (int)a[1];
        ss->report_acked[i] = (int)a[2];
        ss->order_state[i] = (int)a[3];
        ss->order_arrive[i] = (int)a[4];
        ss->order_finish[i] = (int)a[5];
        ss->order_price[i] = (int)a[6];
        ss->pro_event_pending[i] = (int)a[7];
        ss->carried[i] = (int)a[8];
    }
    ss->budget_left = budget_left;
    ss->budget_spent = budget_spent;
    ss->spent_total = spent_total;

    if (read_line(f, line, SAVE_LINE_MAX) != 1 ||
        sscanf(line, "HEAT %ld %ld %ld %ld %ld %ld %ld %ld %ld %c",
               &a[0], &a[1], &a[2], &a[3], &a[4], &a[5], &a[6],
               &a[7], &a[8], &tail) != 9)
        goto done;
    if (a[0] < 0 || a[0] > 1 || a[1] < 0 || a[1] > 1 ||
        a[2] < 0 || a[2] > 1 || a[3] < 0 || a[3] > 1)
        goto done;
    if (a[4] < 0 || a[4] > 2 || a[5] < 0 || a[5] > 2)
        goto done;
    if (a[8] < 0 || a[8] > 1)
        goto done;
    if (a[6] < 0 || a[6] > 2 || a[7] < 0 || a[7] > 3)
        goto done;
    hs->pump_stopped = (int)a[0];
    hs->pump_noise_fault = (int)a[1];
    hs->pressure_fault = (int)a[2];
    hs->valve_stuck = (int)a[3];
    hs->supply_sensor_fault = (int)a[4];
    hs->return_sensor_fault = (int)a[5];
    hs->outdoor_sensor_mode = (int)a[6];
    hs->dhw_sensor_mode = (int)a[7];
    hs->radiator_valve_open = (int)a[8];

    if (read_line(f, line, SAVE_LINE_MAX) != 1 ||
        sscanf(line, "WORLD %ld %ld %c", &a[0], &a[1], &tail) != 2)
        goto done;
    if ((a[0] != 0 && a[0] != 1) || (a[1] != 0 && a[1] != 1))
        goto done;
    ws->cart_used = (int)a[0];
    ws->has_thermometer = (int)a[1];

    if (read_line(f, line, SAVE_LINE_MAX) != 1 ||
        sscanf(line, "PLAYER %ld %ld %ld %ld %c",
               &a[0], &a[1], &a[2], &a[3], &tail) != 4)
        goto done;
    if (a[0] < 0 || a[0] >= ROOM_COUNT || a[1] < 0 || a[1] > 32767 ||
        a[2] < 0 || a[2] > 32767 || a[3] < 0 || a[3] > 3)
        goto done;
    room = (int)a[0];
    px = (int)a[1];
    py = (int)a[2];
    dir = (int)a[3];
    if (!player_position_ok(room, px, py, dir))
        goto done;

    if (read_line(f, line, SAVE_LINE_MAX) != 1 ||
        strcmp(line, "END") != 0)
        goto done;
    /* No trailing garbage after END. */
    if (read_line(f, line, SAVE_LINE_MAX) != 0)
        goto done;

    *p_room = room;
    *p_x = px;
    *p_y = py;
    *p_dir = dir;
    ok = 1;

done:
    fclose(f);
    if (!ok) {
        if (report)
            set_error_text(0);
        return 0;
    }
    return 1;
}

int save_load(void)
{
    ShiftState ss;
    HeatingState hs;
    WorldState ws;
    int room, x, y, dir;

    if (!parse_save(&ss, &hs, &ws, &room, &x, &y, &dir, 1))
        return 0;
    if (!shift_set_state(&ss) || !heating_set_state(&hs) ||
        !world_set_state(&ws)) {
        set_error_text(0);
        return 0;
    }
    map_set_room(room);
    player_place(x, y, dir);
    player_forget();
    save_error[0] = 0;
    return 1;
}

int save_valid(void)
{
    ShiftState ss;
    HeatingState hs;
    WorldState ws;
    int room, x, y, dir;

    return parse_save(&ss, &hs, &ws, &room, &x, &y, &dir, 0);
}

int save_night(void)
{
    ShiftState ss;
    HeatingState hs;
    WorldState ws;
    int room, x, y, dir;

    if (!parse_save(&ss, &hs, &ws, &room, &x, &y, &dir, 0))
        return 0;
    return ss.night;
}

void save_clear(void)
{
    remove(save_file);
}
