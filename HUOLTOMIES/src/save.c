#include <stdio.h>
#include <string.h>
#include "save.h"
#include "shift.h"
#include "heating.h"
#include "iv.h"
#include "world.h"
#include "audio.h"
#include "map.h"
#include "player.h"

#define SAVE_LINE_MAX 200

static char base_name[16] = "HUOLTO";
static char custom_name[64] = "";
static int custom_mode = 0;
static int current_slot = 1;
static char save_error[48] = "";

static void set_error_text(int write_error)
{
    if (write_error)
        strcpy(save_error, "TALLENNUS EPAONNISTUI.");
    else
        strcpy(save_error, "TALLENNUS EI KELPAA.");
}

/* Replace the extension of src with ext (including the dot) into dst. */
static void replace_ext(const char *src, const char *ext, char *dst)
{
    int i, dot, slash;

    dot = -1;
    slash = -1;
    for (i = 0; src[i] != 0; ++i) {
        if (src[i] == '\\' || src[i] == '/' || src[i] == ':')
            slash = i;
        else if (src[i] == '.')
            dot = i;
    }
    if (dot > slash) {
        strncpy(dst, src, dot);
        dst[dot] = 0;
        strcat(dst, ext);
    } else {
        strcpy(dst, src);
        strcat(dst, ext);
    }
}

/* File names of a slot: the save, the temporary file and the backup. */
static int slot_files(int slot, char *file, char *tmp, char *bak)
{
    if (slot < 1 || slot > SAVE_SLOTS)
        return 0;
    if (custom_mode) {
        if (slot != 1)
            return 0;
        strcpy(file, custom_name);
    } else {
        strcpy(file, base_name);
        if (slot > 1) {
            int len;
            len = (int)strlen(file);
            file[len] = (char)('0' + (slot - 1));
            file[len + 1] = 0;
        }
        strcat(file, ".SAV");
    }
    replace_ext(file, ".TMP", tmp);
    replace_ext(file, ".BAK", bak);
    return 1;
}

void save_select_slot(int slot)
{
    if (slot < 1 || slot > SAVE_SLOTS)
        return;
    if (custom_mode && slot != 1)
        return;
    current_slot = slot;
}

int save_current_slot(void)
{
    return current_slot;
}

void save_set_file(const char *name)
{
    if (name == 0 || name[0] == 0)
        return;
    strncpy(custom_name, name, sizeof(custom_name) - 1);
    custom_name[sizeof(custom_name) - 1] = 0;
    custom_mode = 1;
    current_slot = 1;
}

void save_set_slot_base(const char *prefix)
{
    if (prefix == 0 || prefix[0] == 0)
        return;
    strncpy(base_name, prefix, sizeof(base_name) - 1);
    base_name[sizeof(base_name) - 1] = 0;
    custom_mode = 0;
    current_slot = 1;
}

const char *save_error_text(void)
{
    return save_error;
}

/* Copy src to dst. Returns 1 on success. Used for the backup file. */
static int copy_file(const char *src, const char *dst)
{
    FILE *in, *out;
    int c, ok;

    in = fopen(src, "rb");
    if (in == 0)
        return 0;
    out = fopen(dst, "wb");
    if (out == 0) {
        fclose(in);
        return 0;
    }
    ok = 1;
    while ((c = fgetc(in)) != EOF) {
        if (fputc(c, out) == EOF) {
            ok = 0;
            break;
        }
    }
    if (ferror(in))
        ok = 0;
    if (fclose(out) != 0)
        ok = 0;
    fclose(in);
    if (!ok)
        remove(dst);
    return ok;
}

int save_game(void)
{
    ShiftState ss;
    HeatingState hs;
    WorldState ws;
    IvState is;
    FILE *f;
    char file[72], tmp[72], bak[72];
    int i, ok;

    if (!slot_files(current_slot, file, tmp, bak)) {
        set_error_text(1);
        return 0;
    }
    shift_get_state(&ss);
    heating_get_state(&hs);
    world_get_state(&ws);
    iv_get_state(&is);

    f = fopen(tmp, "wb");
    if (f == 0) {
        set_error_text(1);
        return 0;
    }
    fprintf(f, "HUOLTO-SAVE %d\n", SAVE_VERSION);
    fprintf(f, "NIGHT %d\n", ss.night);
    fprintf(f, "ELAPSED %d\n", ss.elapsed_min);
    fprintf(f, "PUMP_STOP %d\n", ss.next_pump_stop);
    fprintf(f, "BUDGET_LEFT %ld\n", ss.budget_left);
    fprintf(f, "BUDGET_SPENT %ld\n", ss.budget_spent);
    fprintf(f, "SPENT_TOTAL %ld\n", ss.spent_total);
    fprintf(f, "HANDLED_TOTAL %d\n", ss.handled_total);
    fprintf(f, "BESTNIGHT %d\n", ss.best_night_handled);
    fprintf(f, "DIFFICULTY %d\n", ss.difficulty);
    fprintf(f, "STARTNIGHT %d\n", ss.start_night);
    fprintf(f, "SEED %lu\n", ss.seed);
    fprintf(f, "CHALLENGE %d\n", ss.challenge);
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
    fprintf(f, "WORSE");
    for (i = 0; i < SHIFT_TASK_COUNT; ++i)
        fprintf(f, " %d", ss.worsened[i]);
    fprintf(f, "\n");
    fprintf(f, "REPORT");
    for (i = 0; i < SHIFT_TASK_COUNT; ++i)
        fprintf(f, " %d", ss.report_min[i]);
    fprintf(f, "\n");
    fprintf(f, "CONSEQ");
    for (i = 0; i < SHIFT_TASK_COUNT; ++i)
        fprintf(f, " %d", ss.consequence[i]);
    fprintf(f, "\n");
    fprintf(f, "NREPORTS %d\n", ss.night_report_count);
    for (i = 0; i < ss.night_report_count; ++i)
        fprintf(f, "NREPORT %d %d %d %d %ld %d\n",
                ss.reports[i].night, ss.reports[i].handled,
                ss.reports[i].tasks, ss.reports[i].consequence_count,
                ss.reports[i].spent, ss.reports[i].consequence_fee);
    fprintf(f, "COLLEAGUE %d\n", ss.colleague_used);
    for (i = 0; i < SHIFT_TASK_COUNT; ++i)
        fprintf(f, "COL %d %d %d %d %d\n", i, ss.col_state[i],
                ss.col_finish[i], ss.col_fee[i], ss.col_event[i]);
    fprintf(f, "HEAT %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d\n",
            hs.pump_stopped, hs.pump_noise_fault, hs.pressure_fault,
            hs.valve_stuck, hs.supply_sensor_fault, hs.return_sensor_fault,
            hs.outdoor_sensor_mode, hs.dhw_sensor_mode,
            hs.radiator_valve_open, hs.radiator_leak,
            hs.pressure_sensor_fault, hs.flow_switch_fault,
            hs.supply_wire_fault, hs.motor_tripped,
            hs.strainer_clogged, hs.apt_valve_closed, hs.apartment_leak,
            hs.apt_radiator_air, hs.dhw_pump_stopped);
    fprintf(f, "AUDIO %d %d\n", audio_is_muted(), audio_volume());
    fprintf(f, "WORLD %d %d %d %d %d %d\n", ws.cart_used, ws.has_thermometer,
            ws.has_camera, ws.has_multimeter, ws.stair_lamp_burnt,
            ws.apt_fuse_blown);
    fprintf(f, "IV %d %d %d %d %d\n", is.filter_clogged, is.fuse_blown,
            is.contactor_broken, is.hose_loose,
            is.pressure_sensor_fault);
    fprintf(f, "PLAYER %d %d %d %d\n",
            map_room(), player_x(), player_y(), player_dir());
    fprintf(f, "VISITED %ld\n", (long)map_visited_mask());
    fprintf(f, "END\n");

    ok = (ferror(f) == 0);
    if (fclose(f) != 0)
        ok = 0;
    if (!ok) {
        remove(tmp);
        set_error_text(1);
        return 0;
    }

    /* Keep the previous save as a backup before replacing it. */
    if (copy_file(file, bak) == 0) {
        /* No old save yet: nothing to back up. */
    }
    remove(file);
    if (rename(tmp, file) != 0) {
        remove(tmp);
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

static int parse_save(const char *file,
                      ShiftState *ss, HeatingState *hs, WorldState *ws,
                      IvState *is, int *p_muted, int *p_volume,
                      int *p_room, int *p_x, int *p_y, int *p_dir,
                      unsigned long *p_visited, int report)
{
    FILE *f;
    char line[SAVE_LINE_MAX];
    char tail;
    long v, a[19];
    long budget_left, budget_spent, spent_total, visited;
    int i, j, ok, version, task_rows, def_count, heat_fields;
    int room, px, py, dir;

    *p_visited = 0;

    save_error[0] = 0;
    f = fopen(file, "rb");
    if (f == 0) {
        if (report)
            set_error_text(0);
        return 0;
    }
    ok = 0;

    if (read_line(f, line, SAVE_LINE_MAX) != 1)
        goto done;
    if (strcmp(line, "HUOLTO-SAVE 1") == 0)
        version = 1;
    else if (strcmp(line, "HUOLTO-SAVE 2") == 0)
        version = 2;
    else if (strcmp(line, "HUOLTO-SAVE 3") == 0)
        version = 3;
    else if (strcmp(line, "HUOLTO-SAVE 4") == 0)
        version = 4;
    else if (strcmp(line, "HUOLTO-SAVE 5") == 0)
        version = 5;
    else if (strcmp(line, "HUOLTO-SAVE 6") == 0)
        version = 6;
    else
        goto done;

    memset(ss, 0, sizeof(*ss));
    memset(hs, 0, sizeof(*hs));
    memset(ws, 0, sizeof(*ws));
    memset(is, 0, sizeof(*is));
    *p_muted = 0;
    *p_volume = AUDIO_VOL_NORMAL;
    ss->difficulty = SHIFT_DIFF_NORMAL;
    ss->start_night = 1;
    ss->seed = 0;
    ss->challenge = SHIFT_CH_NONE;
    ss->night_report_count = 0;
    ss->colleague_used = 0;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        ss->defs[i] = -1;
        ss->log_opt[i] = -1;
        ss->order_arrive[i] = -1;
        ss->order_finish[i] = -1;
        ss->report_min[i] = -1;
        ss->col_finish[i] = -1;
    }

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
    ss->budget_left = budget_left;
    ss->budget_spent = budget_spent;
    ss->spent_total = spent_total;

    if (version == 1) {
        if (!read_long(f, "HANDLED_TOTAL", &v) || v < 0 ||
            v > SHIFT_CAMPAIGN_TASKS)
            goto done;
        ss->handled_total = (int)v;
        ss->best_night_handled = 0;
        ss->difficulty = SHIFT_DIFF_NORMAL;
    } else {
        if (!read_long(f, "HANDLED_TOTAL", &v) || v < 0 ||
            v > SHIFT_CAMPAIGN_TASKS)
            goto done;
        ss->handled_total = (int)v;
        if (!read_long(f, "BESTNIGHT", &v) || v < 0 ||
            v > SHIFT_TASK_COUNT)
            goto done;
        ss->best_night_handled = (int)v;
        if (!read_long(f, "DIFFICULTY", &v) || v < 0 ||
            v >= SHIFT_DIFF_COUNT)
            goto done;
        ss->difficulty = (int)v;
    }
    if (version >= 3) {
        if (!read_long(f, "STARTNIGHT", &v) || v < 1 ||
            v > SHIFT_NIGHTS)
            goto done;
        ss->start_night = (int)v;
        if (!read_long(f, "SEED", &v) || v < 0 || v > 1000000L)
            goto done;
        ss->seed = (unsigned long)v;
    }
    if (version >= 5) {
        if (!read_long(f, "CHALLENGE", &v) || v < 0 ||
            v > SHIFT_CH_COUNT)
            goto done;
        ss->challenge = (int)v;
    }

    def_count = (version == 1) ? 6 : SHIFT_TASK_COUNT;
    if (read_line(f, line, SAVE_LINE_MAX) != 1 ||
        strncmp(line, "DEFS ", 5) != 0)
        goto done;
    for (i = 0; i < def_count; ++i)
        a[i] = 0;
    if (def_count == 6) {
        if (sscanf(line, "DEFS %ld %ld %ld %ld %ld %ld %c",
                   &a[0], &a[1], &a[2], &a[3], &a[4], &a[5], &tail) != 6)
            goto done;
    } else {
        if (sscanf(line, "DEFS %ld %ld %ld %ld %ld %ld %ld %c",
                   &a[0], &a[1], &a[2], &a[3], &a[4], &a[5], &a[6],
                   &tail) != 7)
            goto done;
    }
    for (i = 0; i < def_count; ++i) {
        if (a[i] < -1 || a[i] >= SHIFT_DEF_COUNT)
            goto done;
        if (a[i] >= 0) {
            for (j = i + 1; j < def_count; ++j)
                if (a[i] == a[j])
                    goto done;
        }
        ss->defs[i] = (int)a[i];
    }

    task_rows = (version == 1) ? 6 : SHIFT_TASK_COUNT;
    for (i = 0; i < task_rows; ++i) {
        if (read_line(f, line, SAVE_LINE_MAX) != 1 ||
            sscanf(line, "TASK %ld %ld %ld %ld %ld %ld %ld %ld %ld %c",
                   &a[0], &a[1], &a[2], &a[3], &a[4], &a[5], &a[6],
                   &a[7], &a[8], &tail) != 9)
            goto done;
        if (a[0] != i)
            goto done;
        if (a[1] < -1 || a[1] > 1)
            goto done;
        if (a[2] < 0 || a[2] > ((version >= 3) ? 2 : 1))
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

    if (version >= 2) {
        if (read_line(f, line, SAVE_LINE_MAX) != 1 ||
            sscanf(line, "WORSE %ld %ld %ld %ld %ld %ld %ld %c",
                   &a[0], &a[1], &a[2], &a[3], &a[4], &a[5], &a[6],
                   &tail) != 7)
            goto done;
        for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
            if (a[i] < 0 || a[i] > 1)
                goto done;
            ss->worsened[i] = (int)a[i];
        }
    }
    if (version >= 3) {
        if (read_line(f, line, SAVE_LINE_MAX) != 1 ||
            sscanf(line, "REPORT %ld %ld %ld %ld %ld %ld %ld %c",
                   &a[0], &a[1], &a[2], &a[3], &a[4], &a[5], &a[6],
                   &tail) != 7)
            goto done;
        for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
            if (a[i] < -1 || a[i] > SHIFT_ELAPSED_MAX)
                goto done;
            ss->report_min[i] = (int)a[i];
        }
        if (read_line(f, line, SAVE_LINE_MAX) != 1 ||
            sscanf(line, "CONSEQ %ld %ld %ld %ld %ld %ld %ld %c",
                   &a[0], &a[1], &a[2], &a[3], &a[4], &a[5], &a[6],
                   &tail) != 7)
            goto done;
        for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
            if (a[i] < SHIFT_CONS_NONE || a[i] > SHIFT_CONS_APT)
                goto done;
            ss->consequence[i] = (int)a[i];
        }
    }
    if (version >= 5) {
        if (!read_long(f, "NREPORTS", &v) || v < 0 || v > SHIFT_NIGHTS)
            goto done;
        ss->night_report_count = (int)v;
        for (i = 0; i < ss->night_report_count; ++i) {
            if (read_line(f, line, SAVE_LINE_MAX) != 1 ||
                sscanf(line, "NREPORT %ld %ld %ld %ld %ld %ld %c",
                       &a[0], &a[1], &a[2], &a[3], &a[4], &a[5], &tail) != 6)
                goto done;
            if (a[0] < 1 || a[0] > SHIFT_NIGHTS ||
                a[1] < 0 || a[1] > SHIFT_TASK_COUNT ||
                a[2] < 0 || a[2] > SHIFT_TASK_COUNT ||
                a[3] < 0 || a[3] > SHIFT_TASK_COUNT ||
                a[4] < 0 || a[4] > 100000L ||
                a[5] < 0 || a[5] > 100000L)
                goto done;
            ss->reports[i].night = (int)a[0];
            ss->reports[i].handled = (int)a[1];
            ss->reports[i].tasks = (int)a[2];
            ss->reports[i].consequence_count = (int)a[3];
            ss->reports[i].spent = a[4];
            ss->reports[i].consequence_fee = (int)a[5];
        }
    }
    if (version >= 6) {
        if (!read_long(f, "COLLEAGUE", &v) || v < 0 ||
            v > SHIFT_COL_LIMIT_CALM)
            goto done;
        ss->colleague_used = (int)v;
        for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
            if (read_line(f, line, SAVE_LINE_MAX) != 1 ||
                sscanf(line, "COL %ld %ld %ld %ld %ld %c", &a[0], &a[1],
                       &a[2], &a[3], &a[4], &tail) != 5)
                goto done;
            if (a[0] != i || a[1] < SHIFT_COL_NONE ||
                a[1] > SHIFT_COL_DONE ||
                a[2] < -1 || a[2] > 30000 ||
                a[3] < 0 || a[3] > 1000 ||
                a[4] < 0 || a[4] > 1)
                goto done;
            ss->col_state[i] = (int)a[1];
            ss->col_finish[i] = (int)a[2];
            ss->col_fee[i] = (int)a[3];
            ss->col_event[i] = (int)a[4];
        }
    }

    heat_fields = (version == 1) ? 9 : ((version == 2) ? 14 :
                  ((version >= 5) ? 19 : 17));
    if (read_line(f, line, SAVE_LINE_MAX) != 1 ||
        strncmp(line, "HEAT ", 5) != 0)
        goto done;
    for (i = 0; i < 19; ++i)
        a[i] = 0;
    if (heat_fields == 9) {
        if (sscanf(line, "HEAT %ld %ld %ld %ld %ld %ld %ld %ld %ld %c",
                   &a[0], &a[1], &a[2], &a[3], &a[4], &a[5], &a[6],
                   &a[7], &a[8], &tail) != 9)
            goto done;
    } else if (heat_fields == 14) {
        if (sscanf(line, "HEAT %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %c",
                   &a[0], &a[1], &a[2], &a[3], &a[4], &a[5], &a[6],
                   &a[7], &a[8], &a[9], &a[10], &a[11], &a[12], &a[13],
                   &tail) != 14)
            goto done;
    } else if (heat_fields == 17) {
        if (sscanf(line, "HEAT %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %c",
                   &a[0], &a[1], &a[2], &a[3], &a[4], &a[5], &a[6],
                   &a[7], &a[8], &a[9], &a[10], &a[11], &a[12], &a[13],
                   &a[14], &a[15], &a[16], &tail) != 17)
            goto done;
    } else {
        if (sscanf(line, "HEAT %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %c",
                   &a[0], &a[1], &a[2], &a[3], &a[4], &a[5], &a[6],
                   &a[7], &a[8], &a[9], &a[10], &a[11], &a[12], &a[13],
                   &a[14], &a[15], &a[16], &a[17], &a[18], &tail) != 19)
            goto done;
    }
    if (a[0] < 0 || a[0] > 1 || a[1] < 0 || a[1] > 1 ||
        a[2] < 0 || a[2] > 1 || a[3] < 0 || a[3] > 1)
        goto done;
    if (a[4] < 0 || a[4] > 2 || a[5] < 0 || a[5] > 3)
        goto done;
    if (a[8] < 0 || a[8] > 1)
        goto done;
    if (a[6] < 0 || a[6] > 2 || a[7] < 0 || a[7] > 3)
        goto done;
    if (a[9] < 0 || a[9] > 1 || a[10] < 0 || a[10] > 2 ||
        a[11] < 0 || a[11] > 1 || a[12] < 0 || a[12] > 1 ||
        a[13] < 0 || a[13] > 1)
        goto done;
    if (a[14] < 0 || a[14] > 1 || a[15] < 0 || a[15] > 12 ||
        a[16] < 0 || a[16] > 1)
        goto done;
    if (a[17] < 0 || a[17] > 12 || a[18] < 0 || a[18] > 1)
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
    hs->radiator_leak = (int)a[9];
    hs->pressure_sensor_fault = (int)a[10];
    hs->flow_switch_fault = (int)a[11];
    hs->supply_wire_fault = (int)a[12];
    hs->motor_tripped = (int)a[13];
    hs->strainer_clogged = (int)a[14];
    hs->apt_valve_closed = (int)a[15];
    hs->apartment_leak = (int)a[16];
    hs->apt_radiator_air = (int)a[17];
    hs->dhw_pump_stopped = (int)a[18];

    if (version == 2) {
        if (read_line(f, line, SAVE_LINE_MAX) != 1 ||
            sscanf(line, "AUDIO %ld %c", &a[0], &tail) != 1 ||
            (a[0] != 0 && a[0] != 1))
            goto done;
        *p_muted = (int)a[0];
    } else if (version >= 3) {
        if (read_line(f, line, SAVE_LINE_MAX) != 1 ||
            sscanf(line, "AUDIO %ld %ld %c", &a[0], &a[1], &tail) != 2 ||
            (a[0] != 0 && a[0] != 1) || a[1] < 0 || a[1] >= AUDIO_VOL_COUNT)
            goto done;
        *p_muted = (int)a[0];
        *p_volume = (int)a[1];
    }

    if (version == 1) {
        if (read_line(f, line, SAVE_LINE_MAX) != 1 ||
            sscanf(line, "WORLD %ld %ld %c", &a[0], &a[1], &tail) != 2)
            goto done;
        if ((a[0] != 0 && a[0] != 1) || (a[1] != 0 && a[1] != 1))
            goto done;
        ws->cart_used = (int)a[0];
        ws->has_thermometer = (int)a[1];
        ws->has_camera = 0;
        ws->has_multimeter = 0;
    } else if (version < 5) {
        if (read_line(f, line, SAVE_LINE_MAX) != 1 ||
            sscanf(line, "WORLD %ld %ld %ld %ld %c", &a[0], &a[1], &a[2],
                   &a[3], &tail) != 4)
            goto done;
        for (i = 0; i < 4; ++i)
            if (a[i] != 0 && a[i] != 1)
                goto done;
        ws->cart_used = (int)a[0];
        ws->has_thermometer = (int)a[1];
        ws->has_camera = (int)a[2];
        ws->has_multimeter = (int)a[3];
        if (version == 2) {
            if (read_line(f, line, SAVE_LINE_MAX) != 1 ||
                sscanf(line, "IV %ld %c", &a[0], &tail) != 1 ||
                (a[0] != 0 && a[0] != 1))
                goto done;
            is->filter_clogged = (int)a[0];
        } else if (version == 3) {
            if (read_line(f, line, SAVE_LINE_MAX) != 1 ||
                sscanf(line, "IV %ld %ld %ld %ld %c", &a[0], &a[1], &a[2],
                       &a[3], &tail) != 4)
                goto done;
            for (i = 0; i < 4; ++i)
                if (a[i] != 0 && a[i] != 1)
                    goto done;
            is->filter_clogged = (int)a[0];
            is->fuse_blown = (int)a[1];
            is->contactor_broken = (int)a[2];
            is->hose_loose = (int)a[3];
        } else {
            if (read_line(f, line, SAVE_LINE_MAX) != 1 ||
                sscanf(line, "IV %ld %ld %ld %ld %ld %c", &a[0], &a[1],
                       &a[2], &a[3], &a[4], &tail) != 5)
                goto done;
            for (i = 0; i < 5; ++i)
                if (a[i] != 0 && a[i] != 1)
                    goto done;
            is->filter_clogged = (int)a[0];
            is->fuse_blown = (int)a[1];
            is->contactor_broken = (int)a[2];
            is->hose_loose = (int)a[3];
            is->pressure_sensor_fault = (int)a[4];
        }
    } else {
        if (read_line(f, line, SAVE_LINE_MAX) != 1 ||
            sscanf(line, "WORLD %ld %ld %ld %ld %ld %ld %c", &a[0], &a[1],
                   &a[2], &a[3], &a[4], &a[5], &tail) != 6)
            goto done;
        for (i = 0; i < 6; ++i)
            if (a[i] != 0 && a[i] != 1)
                goto done;
        ws->cart_used = (int)a[0];
        ws->has_thermometer = (int)a[1];
        ws->has_camera = (int)a[2];
        ws->has_multimeter = (int)a[3];
        ws->stair_lamp_burnt = (int)a[4];
        ws->apt_fuse_blown = (int)a[5];
        if (read_line(f, line, SAVE_LINE_MAX) != 1 ||
            sscanf(line, "IV %ld %ld %ld %ld %ld %c", &a[0], &a[1],
                   &a[2], &a[3], &a[4], &tail) != 5)
            goto done;
        for (i = 0; i < 5; ++i)
            if (a[i] != 0 && a[i] != 1)
                goto done;
        is->filter_clogged = (int)a[0];
        is->fuse_blown = (int)a[1];
        is->contactor_broken = (int)a[2];
        is->hose_loose = (int)a[3];
        is->pressure_sensor_fault = (int)a[4];
    }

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

    if (version >= 4) {
        if (read_line(f, line, SAVE_LINE_MAX) != 1 ||
            sscanf(line, "VISITED %ld %c", &visited, &tail) != 1 ||
            visited < 0 || visited > 0xFFFFFFL)
            goto done;
        *p_visited = (unsigned long)visited;
    }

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
    IvState is;
    char file[72], tmp[72], bak[72];
    int loud, volume, room, x, y, dir;
    unsigned long visited;

    if (!slot_files(current_slot, file, tmp, bak)) {
        set_error_text(0);
        return 0;
    }
    if (!parse_save(file, &ss, &hs, &ws, &is, &loud, &volume, &room, &x, &y,
                    &dir, &visited, 1))
        return 0;
    if (!shift_set_state(&ss) || !heating_set_state(&hs) ||
        !world_set_state(&ws) || !iv_set_state(&is)) {
        set_error_text(0);
        return 0;
    }
    audio_set_muted(loud);
    audio_set_volume(volume);
    map_set_visited_mask(visited);
    map_set_room(room);
    map_visit_room(room);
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
    IvState is;
    char file[72], tmp[72], bak[72];
    int loud, volume, room, x, y, dir;
    unsigned long visited;

    if (!slot_files(current_slot, file, tmp, bak))
        return 0;
    return parse_save(file, &ss, &hs, &ws, &is, &loud, &volume, &room, &x, &y,
                      &dir, &visited, 0);
}

int save_night(void)
{
    ShiftState ss;
    HeatingState hs;
    WorldState ws;
    IvState is;
    char file[72], tmp[72], bak[72];
    int loud, volume, room, x, y, dir;
    unsigned long visited;

    if (!slot_files(current_slot, file, tmp, bak))
        return 0;
    if (!parse_save(file, &ss, &hs, &ws, &is, &loud, &volume, &room, &x, &y,
                    &dir, &visited, 0))
        return 0;
    return ss.night;
}

int save_slot_valid(int slot)
{
    ShiftState ss;
    HeatingState hs;
    WorldState ws;
    IvState is;
    char file[72], tmp[72], bak[72];
    int loud, volume, room, x, y, dir;
    unsigned long visited;

    if (!slot_files(slot, file, tmp, bak))
        return 0;
    return parse_save(file, &ss, &hs, &ws, &is, &loud, &volume, &room, &x,
                      &y, &dir, &visited, 0);
}

int save_slot_night(int slot)
{
    ShiftState ss;
    HeatingState hs;
    WorldState ws;
    IvState is;
    char file[72], tmp[72], bak[72];
    int loud, volume, room, x, y, dir;
    unsigned long visited;

    if (!slot_files(slot, file, tmp, bak))
        return 0;
    if (!parse_save(file, &ss, &hs, &ws, &is, &loud, &volume, &room, &x, &y,
                    &dir, &visited, 0))
        return 0;
    return ss.night;
}

int save_slot_info(int slot, SaveSlotInfo *info)
{
    ShiftState ss;
    HeatingState hs;
    WorldState ws;
    IvState is;
    char file[72], tmp[72], bak[72];
    int loud, volume, room, x, y, dir;
    unsigned long visited;

    if (info == 0)
        return 0;
    info->valid = 0;
    info->night = 0;
    info->difficulty = SHIFT_DIFF_NORMAL;
    info->elapsed_min = 0;
    info->start_night = 1;
    info->challenge = SHIFT_CH_NONE;
    info->budget_left = 0;
    if (!slot_files(slot, file, tmp, bak))
        return 0;
    if (!parse_save(file, &ss, &hs, &ws, &is, &loud, &volume, &room, &x, &y,
                    &dir, &visited, 0))
        return 0;
    info->valid = 1;
    info->night = ss.night;
    info->difficulty = ss.difficulty;
    info->elapsed_min = ss.elapsed_min;
    info->start_night = ss.start_night;
    info->challenge = ss.challenge;
    info->budget_left = ss.budget_left;
    return 1;
}

void save_slot_clear(int slot)
{
    char file[72], tmp[72], bak[72];

    if (!slot_files(slot, file, tmp, bak))
        return;
    remove(file);
    remove(bak);
    remove(tmp);
}

void save_clear(void)
{
    save_slot_clear(current_slot);
}
