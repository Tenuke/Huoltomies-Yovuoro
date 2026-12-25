#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "script.h"
#include "input.h"
#include "video.h"
#include "map.h"
#include "player.h"
#include "heating.h"
#include "iv.h"
#include "world.h"
#include "audio.h"
#include "shift.h"
#include "save.h"

#define SCRIPT_LINE_MAX 160

static FILE *script_fp;
static FILE *log_fp;
static int active;
static int finished;
static int passed;
static int shift_down;
static int wait_frames;
static int hold_key;
static int hold_count;
static int check_count;
static int fail_count;

static void upper_str(char *s)
{
    int i;

    for (i = 0; s[i] != 0; ++i)
        if (s[i] >= 'a' && s[i] <= 'z')
            s[i] = (char)(s[i] - 'a' + 'A');
}

/* Remove leading and trailing whitespace and line endings. */
static void trim_line(char *s)
{
    int len, start, end;

    len = (int)strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r' ||
                       s[len - 1] == ' ' || s[len - 1] == '\t'))
        --len;
    s[len] = 0;
    start = 0;
    while (s[start] == ' ' || s[start] == '\t')
        ++start;
    if (start > 0) {
        end = 0;
        while (s[start + end] != 0) {
            s[end] = s[start + end];
            ++end;
        }
        s[end] = 0;
    }
}

static void finish_script(void)
{
    if (finished)
        return;
    finished = 1;
    if (log_fp != 0) {
        fprintf(log_fp, "CHECKS %d FAILED %d\n", check_count, fail_count);
        fprintf(log_fp, "RESULT %s\n", passed ? "OK" : "FAIL");
        fflush(log_fp);
        if (script_fp != 0) {
            fclose(script_fp);
            script_fp = 0;
        }
        fclose(log_fp);
        log_fp = 0;
    }
}

int script_start(const char *path)
{
    if (path == 0 || path[0] == 0)
        return 0;
    script_fp = fopen(path, "rb");
    if (script_fp == 0)
        return 0;
    log_fp = fopen("PLAY.LOG", "wb");
    if (log_fp == 0) {
        fclose(script_fp);
        script_fp = 0;
        return 0;
    }
    active = 1;
    finished = 0;
    passed = 1;
    shift_down = 0;
    wait_frames = 0;
    hold_key = 0;
    hold_count = 0;
    check_count = 0;
    fail_count = 0;
    fprintf(log_fp, "PLAYTEST %s\n", path);
    fflush(log_fp);
    return 1;
}

void script_stop(void)
{
    if (!active)
        return;
    finish_script();
    active = 0;
}

int script_active(void)
{
    return active;
}

int script_finished(void)
{
    return finished;
}

int script_passed(void)
{
    return passed;
}

int script_shift_down(void)
{
    return shift_down;
}

static int parse_key(const char *name, int *out)
{
    char up[16];
    int i;

    for (i = 0; name[i] != 0 && i < 15; ++i)
        up[i] = name[i];
    up[i] = 0;
    upper_str(up);
    if (strcmp(up, "ENTER") == 0)
        *out = KEY_ENTER;
    else if (strcmp(up, "ESC") == 0)
        *out = KEY_ESC;
    else if (strcmp(up, "UP") == 0)
        *out = KEY_UP;
    else if (strcmp(up, "DOWN") == 0)
        *out = KEY_DOWN;
    else if (strcmp(up, "LEFT") == 0)
        *out = KEY_LEFT;
    else if (strcmp(up, "RIGHT") == 0)
        *out = KEY_RIGHT;
    else if (up[0] != 0 && up[1] == 0)
        *out = (unsigned char)up[0];
    else
        return 0;
    return 1;
}

static int state_field(const char *field, int *out)
{
    char up[24];
    int i, task;

    for (i = 0; field[i] != 0 && i < 23; ++i)
        up[i] = field[i];
    up[i] = 0;
    upper_str(up);
    if (strcmp(up, "NIGHT") == 0)
        *out = shift_night();
    else if (strcmp(up, "ELAPSED") == 0)
        *out = shift_minutes_elapsed();
    else if (strcmp(up, "ROOM") == 0)
        *out = map_room();
    else if (strcmp(up, "PLAYER_X") == 0)
        *out = player_x();
    else if (strcmp(up, "PLAYER_Y") == 0)
        *out = player_y();
    else if (strcmp(up, "HANDLED_TOTAL") == 0 ||
             strcmp(up, "HANDLED") == 0)
        *out = shift_handled_total();
    else if (strcmp(up, "BUDGET_LEFT") == 0)
        *out = (int)shift_budget_left();
    else if (strcmp(up, "BUDGET_SPENT") == 0)
        *out = (int)shift_budget_spent();
    else if (strcmp(up, "BUDGET_AVAILABLE") == 0)
        *out = (int)shift_budget_available();
    else if (strcmp(up, "SPENT_TOTAL") == 0)
        *out = (int)shift_spent_total();
    else if (strcmp(up, "SAVE_VALID") == 0)
        *out = save_valid();
    else if (strcmp(up, "SAVE_NIGHT") == 0)
        *out = save_night();
    else if (strcmp(up, "PUMP_RUNNING") == 0)
        *out = heating_pump_running();
    else if (strcmp(up, "PUMP_NOISE") == 0)
        *out = heating_pump_noise();
    else if (strcmp(up, "RADIATOR_OPEN") == 0)
        *out = heating_radiator_valve_open();
    else if (strcmp(up, "VALVE_STUCK") == 0)
        *out = heating_valve_stuck();
    else if (strcmp(up, "SUPPLY_SENSOR_FAULT") == 0)
        *out = heating_supply_sensor_fault();
    else if (strcmp(up, "SUPPLY_MODE") == 0)
        *out = heating_supply_sensor_mode();
    else if (strcmp(up, "RETURN_SENSOR_FAULT") == 0)
        *out = heating_return_sensor_fault();
    else if (strcmp(up, "RETURN_MODE") == 0)
        *out = heating_return_sensor_mode();
    else if (strcmp(up, "RETURN_WIRE") == 0)
        *out = heating_return_wire_fault();
    else if (strcmp(up, "PRESSURE_SENSOR_MODE") == 0)
        *out = heating_pressure_sensor_mode();
    else if (strcmp(up, "IV_PRESSURE_SENSOR") == 0)
        *out = iv_pressure_sensor_fault();
    else if (strcmp(up, "VISITED") == 0)
        *out = map_visited_count();
    else if (strcmp(up, "OUTDOOR_SENSOR_FAULT") == 0)
        *out = heating_outdoor_sensor_fault();
    else if (strcmp(up, "DHW_SENSOR_FAULT") == 0)
        *out = heating_dhw_sensor_fault();
    else if (strcmp(up, "OUTDOOR_MODE") == 0)
        *out = heating_outdoor_sensor_mode();
    else if (strcmp(up, "DHW_MODE") == 0)
        *out = heating_dhw_sensor_mode();
    else if (strcmp(up, "DHW_TEMP") == 0)
        *out = heating_dhw_temp();
    else if (strcmp(up, "AUTO_DHW_TEMP") == 0)
        *out = heating_auto_dhw_temp();
    else if (strcmp(up, "ACTIVE") == 0)
        *out = shift_active_count();
    else if (strcmp(up, "DIFFICULTY") == 0)
        *out = shift_difficulty();
    else if (strcmp(up, "BEST_NIGHT") == 0)
        *out = shift_best_night_handled();
    else if (strcmp(up, "MUTED") == 0)
        *out = audio_is_muted();
    else if (strcmp(up, "VOLUME") == 0)
        *out = audio_volume();
    else if (strcmp(up, "SEED") == 0)
        *out = (int)shift_seed();
    else if (strcmp(up, "START_NIGHT") == 0)
        *out = shift_start_night();
    else if (strcmp(up, "CAMPAIGN_TASKS") == 0)
        *out = shift_campaign_tasks();
    else if (strcmp(up, "OUTDOOR") == 0)
        *out = heating_outdoor_temp();
    else if (strcmp(up, "AUTO_OUTDOOR") == 0)
        *out = heating_auto_outdoor_temp();
    else if (strcmp(up, "AUTO_TARGET") == 0)
        *out = heating_auto_supply_target();
    else if (strcmp(up, "IV_FAN") == 0)
        *out = iv_fan_running();
    else if (strcmp(up, "IV_FUSE") == 0)
        *out = iv_fuse_blown();
    else if (strcmp(up, "IV_CONTACTOR") == 0)
        *out = iv_contactor_broken();
    else if (strcmp(up, "IV_HOSE") == 0)
        *out = iv_hose_loose();
    else if (strcmp(up, "IV_AUTO_PRESSURE") == 0)
        *out = iv_auto_pressure_diff_pa();
    else if (strcmp(up, "STRAINER") == 0)
        *out = heating_strainer_clogged();
    else if (strcmp(up, "APT_VALVE") == 0)
        *out = heating_apt_valve_closed();
    else if (strcmp(up, "APT_LEAK") == 0)
        *out = heating_apartment_leak();
    else if (strcmp(up, "APT_AIR") == 0)
        *out = heating_apt_radiator_air();
    else if (strcmp(up, "DHW_PUMP_STOPPED") == 0)
        *out = heating_dhw_pump_stopped();
    else if (strcmp(up, "STAIR_LAMP") == 0)
        *out = world_stair_lamp_burnt();
    else if (strcmp(up, "APT_FUSE") == 0)
        *out = world_apt_fuse_blown();
    else if (strcmp(up, "CHALLENGE") == 0)
        *out = shift_challenge();
    else if (strcmp(up, "CH_PASSED") == 0)
        *out = shift_challenge_passed();
    else if (strcmp(up, "REPORTS") == 0)
        *out = shift_report_count();
    else if (strcmp(up, "COLLEAGUE") == 0)
        *out = shift_colleague_used();
    else if (strncmp(up, "COL", 3) == 0 && up[3] >= '0' && up[3] <= '6' &&
             up[4] == 0) {
        task = up[3] - '0';
        *out = shift_colleague_state(task);
    } else if (strcmp(up, "CAMERA") == 0)
        *out = world_has_camera();
    else if (strcmp(up, "MULTIMETER") == 0)
        *out = world_has_multimeter();
    else if (strcmp(up, "THERMOMETER") == 0)
        *out = world_has_thermometer();
    else if (strcmp(up, "RADIATOR_LEAK") == 0 || strcmp(up, "LEAK") == 0)
        *out = heating_radiator_leak();
    else if (strcmp(up, "PRESSURE_SENSOR_FAULT") == 0)
        *out = heating_pressure_sensor_fault();
    else if (strcmp(up, "FLOW_SWITCH_FAULT") == 0)
        *out = heating_flow_switch_fault();
    else if (strcmp(up, "SUPPLY_WIRE_FAULT") == 0)
        *out = heating_supply_wire_fault();
    else if (strcmp(up, "MOTOR_TRIPPED") == 0)
        *out = heating_motor_tripped();
    else if (strcmp(up, "IV_FILTER") == 0)
        *out = iv_filter_clogged();
    else if (strcmp(up, "AUTO_PRESSURE") == 0)
        *out = heating_auto_pressure_dbar();
    else if (strcmp(up, "AUTO_PUMP") == 0)
        *out = heating_auto_pump_running();
    else if (strcmp(up, "AUTO_SUPPLY") == 0)
        *out = heating_auto_supply_temp();
    else if (strncmp(up, "TASK", 4) == 0 && up[4] >= '0' && up[4] <= '6' &&
             up[5] == 0) {
        task = up[4] - '0';
        *out = shift_task_status(task);
    } else if (strncmp(up, "TASKROOM", 8) == 0 && up[8] >= '0' &&
               up[8] <= '6' && up[9] == 0) {
        task = up[8] - '0';
        *out = shift_task_room(task);
    } else if (strncmp(up, "CARRIED", 7) == 0 && up[7] >= '0' &&
               up[7] <= '6' && up[8] == 0) {
        task = up[7] - '0';
        *out = shift_task_carried(task);
    }     else if (strncmp(up, "WORSE", 5) == 0 && up[5] >= '0' &&
               up[5] <= '6' && up[6] == 0) {
        task = up[5] - '0';
        *out = shift_task_worsened(task);
    } else if (strncmp(up, "REPORT", 6) == 0 && up[6] >= '0' &&
               up[6] <= '6' && up[7] == 0) {
        task = up[6] - '0';
        *out = shift_report_minute(task);
    } else if (strncmp(up, "CONSEQ", 6) == 0 && up[6] >= '0' &&
               up[6] <= '6' && up[7] == 0) {
        task = up[6] - '0';
        *out = shift_task_consequence(task);
    } else if (strncmp(up, "SEVERE", 6) == 0 && up[6] >= '0' &&
               up[6] <= '6' && up[7] == 0) {
        task = up[6] - '0';
        *out = shift_task_severe(task);
    } else
        return 0;
    return 1;
}

static int write_dump(const char *name)
{
    FILE *f;
    char clk[8];
    int i;

    f = fopen(name, "wb");
    if (f == 0)
        return 0;
    shift_clock_text(clk);
    fprintf(f, "HUOLTO PLAYTEST STATE\n");
    fprintf(f, "NIGHT %d\n", shift_night());
    fprintf(f, "TIME %s\n", clk);
    fprintf(f, "ELAPSED %d\n", shift_minutes_elapsed());
    fprintf(f, "ROOM %d\n", map_room());
    fprintf(f, "ROOM_NAME %s\n", map_room_name(map_room()));
    fprintf(f, "PLAYER %d %d %d\n", player_x(), player_y(),
            player_dir());
    fprintf(f, "HANDLED_TOTAL %d\n", shift_handled_total());
    fprintf(f, "BEST_NIGHT %d\n", shift_best_night_handled());
    fprintf(f, "DIFFICULTY %d\n", shift_difficulty());
    fprintf(f, "START_NIGHT %d\n", shift_start_night());
    fprintf(f, "SEED %lu\n", shift_seed());
    fprintf(f, "OUTDOOR %d\n", heating_outdoor_temp());
    fprintf(f, "MUTED %d\n", audio_is_muted());
    fprintf(f, "VOLUME %d\n", audio_volume());
    fprintf(f, "BUDGET_LEFT %ld\n", shift_budget_left());
    fprintf(f, "BUDGET_SPENT %ld\n", shift_budget_spent());
    fprintf(f, "BUDGET_AVAILABLE %ld\n", shift_budget_available());
    fprintf(f, "SPENT_TOTAL %ld\n", shift_spent_total());
    fprintf(f, "SAVE_VALID %d\n", save_valid());
    fprintf(f, "SAVE_NIGHT %d\n", save_night());
    for (i = 0; i < SHIFT_TASK_COUNT; ++i)
        fprintf(f, "TASK %d %d %d %d %d %d %d %d %d\n", i,
                shift_task_status(i), shift_task_logged(i),
                shift_task_carried(i), shift_order_state(i),
                shift_task_worsened(i), shift_report_minute(i),
                shift_task_severe(i), shift_task_consequence(i));
    fprintf(f, "HEAT PUMP %d NOISE %d RADIATOR %d VALVE_STUCK %d\n",
            heating_pump_running(), heating_pump_noise(),
            heating_radiator_valve_open(), heating_valve_stuck());
    fprintf(f, "HEAT SENSORS SUPPLY %d/%d RETURN %d/%d OUTDOOR %d DHW %d\n",
            heating_supply_sensor_fault(), heating_supply_sensor_mode(),
            heating_return_sensor_fault(), heating_return_sensor_mode(),
            heating_outdoor_sensor_mode(), heating_dhw_sensor_mode());
    fprintf(f, "DHW %d AUTO_DHW %d\n", heating_dhw_temp(),
            heating_auto_dhw_temp());
    fprintf(f, "TOOLS CAMERA %d MULTIMETER %d THERMOMETER %d\n",
            world_has_camera(), world_has_multimeter(),
            world_has_thermometer());
    fprintf(f, "FAULTS LEAK %d PRESSURE_SENSOR %d FLOW_SWITCH %d WIRE %d MOTOR %d IV_FILTER %d\n",
            heating_radiator_leak(), heating_pressure_sensor_fault(),
            heating_flow_switch_fault(), heating_supply_wire_fault(),
            heating_motor_tripped(), iv_filter_clogged());
    fprintf(f, "FAULTS2 STRAINER %d APT_VALVE %d APT_LEAK %d\n",
            heating_strainer_clogged(), heating_apt_valve_closed(),
            heating_apartment_leak());
    fprintf(f, "IV FUSE %d CONTACTOR %d HOSE %d FAN %d\n",
            iv_fuse_blown(), iv_contactor_broken(), iv_hose_loose(),
            iv_fan_running());
    fprintf(f, "HEAT SENSORS2 RETURN_WIRE %d PRESSURE_SENSOR_MODE %d\n",
            heating_return_wire_fault(), heating_pressure_sensor_mode());
    fprintf(f, "IV PRESSURE_SENSOR %d\n", iv_pressure_sensor_fault());
    fprintf(f, "MAP VISITED %d MASK %ld ROOM_VISITED %d\n",
            map_visited_count(), (long)map_visited_mask(),
            map_room_visited(map_room()));
    fprintf(f, "SMALL FAULTS AIR %d STAIR_LAMP %d DHW_PUMP %d APT_FUSE %d\n",
            heating_apt_radiator_air(), world_stair_lamp_burnt(),
            heating_dhw_pump_stopped(), world_apt_fuse_blown());
    fprintf(f, "GAME CHALLENGE %d CH_PASSED %d REPORTS %d COLLEAGUE %d\n",
            shift_challenge(), shift_challenge_passed(),
            shift_report_count(), shift_colleague_used());
    fflush(f);
    fclose(f);
    return 1;
}

int script_read_key(void)
{
    char line[SCRIPT_LINE_MAX];
    char cmd[16];
    char arg[80];
    char up[16];
    int n, key, value, actual, ok;

    if (!active || finished)
        return 0;
    for (;;) {
        if (wait_frames > 0) {
            --wait_frames;
            return 0;
        }
        if (hold_count > 0) {
            --hold_count;
            return hold_key;
        }
        if (script_fp == 0 || fgets(line, SCRIPT_LINE_MAX, script_fp) == 0) {
            finish_script();
            return 0;
        }
        trim_line(line);
        if (line[0] == 0 || line[0] == '#' || line[0] == ';')
            continue;
        arg[0] = 0;
        value = 0;
        n = sscanf(line, "%15s %79s %d", cmd, arg, &value);
        if (n < 1)
            continue;
        upper_str(cmd);

        if (strcmp(cmd, "WAIT") == 0) {
            if (n >= 2) {
                wait_frames = atoi(arg);
                if (wait_frames < 0)
                    wait_frames = 0;
            }
            continue;
        }
        if (strcmp(cmd, "KEY") == 0) {
            if (n >= 2 && parse_key(arg, &key))
                return key;
            passed = 0;
            ++fail_count;
            fprintf(log_fp, "ERROR bad KEY line\n");
            fflush(log_fp);
            continue;
        }
        if (strcmp(cmd, "HOLD") == 0) {
            if (n >= 3 && parse_key(arg, &key) && value > 0) {
                hold_key = key;
                hold_count = value;
                continue;
            }
            passed = 0;
            ++fail_count;
            fprintf(log_fp, "ERROR bad HOLD line\n");
            fflush(log_fp);
            continue;
        }
        if (strcmp(cmd, "ADVANCE") == 0) {
            value = atoi(arg);
            if (n >= 2 && value >= 0) {
                shift_advance_minutes(value);
                fprintf(log_fp, "ADVANCE %d\n", value);
            } else {
                passed = 0;
                ++fail_count;
                fprintf(log_fp, "ERROR bad ADVANCE line\n");
            }
            fflush(log_fp);
            continue;
        }
        if (strcmp(cmd, "SHIFT") == 0) {
            for (up[0] = 0, n = 0; arg[n] != 0 && n < 15; ++n)
                up[n] = arg[n];
            up[n] = 0;
            upper_str(up);
            shift_down = (strcmp(up, "ON") == 0) ? 1 : 0;
            fprintf(log_fp, "SHIFT %s\n", shift_down ? "ON" : "OFF");
            fflush(log_fp);
            continue;
        }
        if (strcmp(cmd, "DIFF") == 0) {
            value = atoi(arg);
            if (n >= 2 && value >= 0 && value < SHIFT_DIFF_COUNT) {
                shift_set_difficulty(value);
                fprintf(log_fp, "DIFF %d\n", value);
            } else {
                passed = 0;
                ++fail_count;
                fprintf(log_fp, "ERROR bad DIFF line\n");
            }
            fflush(log_fp);
            continue;
        }
        if (strcmp(cmd, "MUTE") == 0) {
            value = atoi(arg);
            if (n >= 2 && (value == 0 || value == 1)) {
                audio_set_muted(value);
                fprintf(log_fp, "MUTE %d\n", value);
            } else {
                passed = 0;
                ++fail_count;
                fprintf(log_fp, "ERROR bad MUTE line\n");
            }
            fflush(log_fp);
            continue;
        }
        if (strcmp(cmd, "VOLUME") == 0) {
            value = atoi(arg);
            if (n >= 2 && value >= 0 && value < AUDIO_VOL_COUNT) {
                audio_set_volume(value);
                fprintf(log_fp, "VOLUME %d\n", value);
            } else {
                passed = 0;
                ++fail_count;
                fprintf(log_fp, "ERROR bad VOLUME line\n");
            }
            fflush(log_fp);
            continue;
        }
        if (strcmp(cmd, "SEED") == 0) {
            value = atoi(arg);
            if (n >= 2 && value >= 0) {
                shift_set_seed((unsigned long)value);
                fprintf(log_fp, "SEED %d\n", value);
            } else {
                passed = 0;
                ++fail_count;
                fprintf(log_fp, "ERROR bad SEED line\n");
            }
            fflush(log_fp);
            continue;
        }
        if (strcmp(cmd, "SHOT") == 0) {
            if (n < 2) {
                passed = 0;
                ++fail_count;
                fprintf(log_fp, "ERROR SHOT without file\n");
            } else {
                video_save_raw(arg);
                fprintf(log_fp, "SHOT %s\n", arg);
            }
            fflush(log_fp);
            continue;
        }
        if (strcmp(cmd, "DUMP") == 0) {
            if (n < 2 || !write_dump(arg)) {
                passed = 0;
                ++fail_count;
                fprintf(log_fp, "ERROR DUMP %s\n", arg);
            } else
                fprintf(log_fp, "DUMP %s\n", arg);
            fflush(log_fp);
            continue;
        }
        if (strcmp(cmd, "CHECK") == 0) {
            ++check_count;
            ok = 0;
            actual = 0;
            if (n >= 3 && state_field(arg, &actual)) {
                ok = (actual == value);
                fprintf(log_fp, "CHECK %s %d %s (actual %d)\n",
                        arg, value, ok ? "PASS" : "FAIL", actual);
            } else {
                fprintf(log_fp, "CHECK %s %d UNKNOWN FIELD\n", arg, value);
            }
            if (!ok) {
                passed = 0;
                ++fail_count;
            }
            fflush(log_fp);
            continue;
        }
        if (strcmp(cmd, "QUIT") == 0) {
            fprintf(log_fp, "QUIT\n");
            fflush(log_fp);
            finish_script();
            return 0;
        }
        passed = 0;
        ++fail_count;
        fprintf(log_fp, "ERROR unknown command %s\n", cmd);
        fflush(log_fp);
    }
}
