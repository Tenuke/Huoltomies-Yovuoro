#include <stdio.h>
#include <string.h>
#include "world.h"
#include "heating.h"
#include "shift.h"
#include "map.h"

#define OBJ_PUMP     0
#define OBJ_AUTO     1
#define OBJ_CART     2
#define OBJ_SUPPLY   3
#define OBJ_RETURN   4
#define OBJ_PRESSURE 5
#define OBJ_RADIATOR 6
#define OBJ_BOARD    7
#define OBJ_RADIATOR_OTHER 8
#define OBJ_IV       9
#define OBJ_ELECTRIC 10
#define OBJ_STORAGE  11

typedef struct {
    int room;
    int col;
    int row;
    int kind;
    const char *name;
    int used;
} WorldObject;

static WorldObject objects[WORLD_OBJECT_COUNT] = {
    { ROOM_HEAT, 17, 1, OBJ_PUMP,     "KIERTOVESIPUMPPU", 0 },
    { ROOM_HEAT, 17, 2, OBJ_AUTO,     "RAKENNUSAUTOMATIO", 0 },
    { ROOM_HEAT, 4, 10, OBJ_CART,     "TYOKALUKARRY", 0 },
    { ROOM_HEAT, 17, 3, OBJ_SUPPLY,   "MENOVEDEN LAMPOMITTARI", 0 },
    { ROOM_HEAT, 17, 4, OBJ_RETURN,   "PALUUVEDEN LAMPOMITTARI", 0 },
    { ROOM_HEAT, 17, 5, OBJ_PRESSURE, "PAINEMITTARI", 0 },
    { ROOM_APT12, 2, 1, OBJ_RADIATOR, "PATTERI (ASUNTO 12)", 0 },
    { ROOM_HEAT, 17, 6, OBJ_BOARD,    "MITTARITAULU", 0 },
    { ROOM_APT1, 2, 1, OBJ_RADIATOR_OTHER, "PATTERI (ASUNTO 1)", 0 },
    { ROOM_APT2, 17, 1, OBJ_RADIATOR_OTHER, "PATTERI (ASUNTO 2)", 0 },
    { ROOM_APT3, 1, 7, OBJ_RADIATOR_OTHER, "PATTERI (ASUNTO 3)", 0 },
    { ROOM_APT4, 18, 7, OBJ_RADIATOR_OTHER, "PATTERI (ASUNTO 4)", 0 },
    { ROOM_APT5, 2, 1, OBJ_RADIATOR_OTHER, "PATTERI (ASUNTO 5)", 0 },
    { ROOM_APT6, 17, 1, OBJ_RADIATOR_OTHER, "PATTERI (ASUNTO 6)", 0 },
    { ROOM_APT7, 17, 1, OBJ_RADIATOR_OTHER, "PATTERI (ASUNTO 7)", 0 },
    { ROOM_APT8, 1, 7, OBJ_RADIATOR_OTHER, "PATTERI (ASUNTO 8)", 0 },
    { ROOM_APT9, 2, 1, OBJ_RADIATOR_OTHER, "PATTERI (ASUNTO 9)", 0 },
    { ROOM_APT10, 2, 1, OBJ_RADIATOR_OTHER, "PATTERI (ASUNTO 10)", 0 },
    { ROOM_APT11, 18, 7, OBJ_RADIATOR_OTHER, "PATTERI (ASUNTO 11)", 0 },
    { ROOM_VENT, 8, 3, OBJ_IV, "ILMANVAIHTOKONE", 0 },
    { ROOM_ELECTRIC, 5, 2, OBJ_ELECTRIC, "SAHKOPAAKESKUS", 0 },
    { ROOM_STORAGE, 3, 2, OBJ_STORAGE, "VARASTON HYLLYT", 0 }
};

static const char *inventory[WORLD_MAX_ITEMS];
static int inventory_count = 0;

static const char *action_result = "";
static char measure_result[32];
static char pipe_result[64];

int world_object_at(int col, int row)
{
    int i, room;

    room = map_room();
    for (i = 0; i < WORLD_OBJECT_COUNT; ++i)
        if (objects[i].room == room &&
            objects[i].col == col && objects[i].row == row)
            return i;
    /* Every identical unit in a technical room or storage is part of
       the same system, so all of them open the same object panel. */
    if (room == ROOM_VENT && map_tile(col, row) == TILE_MACHINE)
        return 19;
    if (room == ROOM_ELECTRIC && map_tile(col, row) == TILE_MACHINE)
        return 20;
    if (room == ROOM_STORAGE && map_tile(col, row) == TILE_SHELF)
        return 21;
    return -1;
}

const char *world_object_name(int index)
{
    if (index < 0 || index >= WORLD_OBJECT_COUNT)
        return "";
    return objects[index].name;
}

int world_object_opens_meter_view(int index)
{
    int kind;

    if (index < 0 || index >= WORLD_OBJECT_COUNT)
        return 0;
    kind = objects[index].kind;
    return kind == OBJ_AUTO || kind == OBJ_SUPPLY || kind == OBJ_RETURN ||
           kind == OBJ_PRESSURE || kind == OBJ_BOARD;
}

static const char *build_line(int index, int line)
{
    int temp;

    switch (objects[index].kind) {
    case OBJ_PUMP:
        if (line == 0) {
            if (!heating_pump_running())
                return "SEISOO.";
            if (heating_pump_noise())
                return "KAYNNISSA. KUULUU KOLINA.";
            return "KAYNNISSA. TASAINEN KAYNTIAANI.";
        }
        return "";
    case OBJ_RADIATOR:
        if (line == 0)
            return heating_radiator_heats() ? "PATTERI ON LAMMIN."
                                            : "PATTERI ON KYLMA.";
        if (heating_radiator_valve_open())
            return "PATTERIVENTTIILI ON AUKI.";
        return "PATTERIVENTTIILI ON KIINNI. VESI EI KIERRA.";
    case OBJ_RADIATOR_OTHER:
        temp = heating_network_radiator_temp();
        if (line == 0) {
            if (temp >= 35)
                return "PATTERI ON LAMMIN.";
            if (temp >= 27)
                return "PATTERI ON HAALEA.";
            return "PATTERI ON KYLMAA.";
        }
        if (line == 1) {
            if (temp >= 35)
                return "EI TOIMENPITEITA.";
            return "TARKISTA LAMMITYSVERKKO.";
        }
        return "";
    case OBJ_IV:
        if (line == 0)
            return "KONE KAYNNISSA. PUHALTAA TASAISESTI.";
        if (line == 1)
            return "TULOILMA +18 C. POISTOILMA +22 C.";
        return "";
    case OBJ_ELECTRIC:
        if (line == 0)
            return "PAASYOTTEET PAALLA. JANNITE 230 V.";
        if (line == 1)
            return "EI HAVAINTOJA. EI TOIMENPITEITA.";
        return "";
    case OBJ_STORAGE:
        if (line == 0)
            return "HYLLYT OVAT JARJESTYKSESSA.";
        if (line == 1)
            return "EI HAVAINTOJA. EI TOIMENPITEITA.";
        return "";
    default:
        return "";
    }
}

const char *world_object_line(int index, int line)
{
    if (index < 0 || index >= WORLD_OBJECT_COUNT)
        return "";
    if (line == 0)
        return build_line(index, 0);
    if (line == 1) {
        if (objects[index].used && objects[index].kind == OBJ_CART)
            return "KARRY ON JO TYHJENNETTY.";
        return build_line(index, 1);
    }
    return "";
}

int world_use_object(int index)
{
    if (index < 0 || index >= WORLD_OBJECT_COUNT)
        return 0;
    if (objects[index].kind != OBJ_CART)
        return 0;
    if (objects[index].used)
        return 0;
    objects[index].used = 1;
    if (inventory_count < WORLD_MAX_ITEMS) {
        inventory[inventory_count] = "LAMPOMITTARI";
        ++inventory_count;
    }
    return 1;
}

const char *world_object_action_label(int index)
{
    if (index < 0 || index >= WORLD_OBJECT_COUNT)
        return 0;
    if (objects[index].kind == OBJ_RADIATOR &&
        !heating_radiator_valve_open())
        return "AVAA PATTERIVENTTIILI";
    if (objects[index].kind == OBJ_PUMP && !heating_pump_running())
        return "KAYNNISTA PUMPPU";
    return 0;
}

const char *world_do_action(int index)
{
    action_result = "";
    if (world_object_action_label(index) == 0)
        return action_result;
    if (objects[index].kind == OBJ_RADIATOR) {
        if (heating_open_radiator_valve()) {
            shift_advance_minutes(5);
            action_result = "VENTTIILI AVATTU. PATTERI ALKAA LAMMETA.";
        }
    } else if (objects[index].kind == OBJ_PUMP) {
        if (heating_restart_pump()) {
            shift_advance_minutes(5);
            shift_notify_pump_restarted();
            action_result = "PUMPPU KAYNNISTYI UUDELLEEN.";
        }
    }
    return action_result;
}

int world_inventory_count(void)
{
    return inventory_count;
}

const char *world_inventory_item(int index)
{
    if (index < 0 || index >= inventory_count)
        return "";
    return inventory[index];
}

int world_has_thermometer(void)
{
    int i;

    for (i = 0; i < inventory_count; ++i)
        if (strcmp(inventory[i], "LAMPOMITTARI") == 0)
            return 1;
    return 0;
}

int world_object_can_measure(int index)
{
    if (index < 0 || index >= WORLD_OBJECT_COUNT)
        return 0;
    return objects[index].kind == OBJ_RADIATOR ||
           objects[index].kind == OBJ_RADIATOR_OTHER ||
           objects[index].kind == OBJ_PUMP;
}

const char *world_measure_object(int index)
{
    measure_result[0] = 0;
    if (!world_has_thermometer() || !world_object_can_measure(index))
        return measure_result;
    if (objects[index].kind == OBJ_RADIATOR)
        sprintf(measure_result, "PATTERIN PINTA: %d C",
                heating_radiator_temp());
    else if (objects[index].kind == OBJ_RADIATOR_OTHER)
        sprintf(measure_result, "PATTERIN PINTA: %d C",
                heating_network_radiator_temp());
    else if (objects[index].kind == OBJ_PUMP)
        sprintf(measure_result, "PUMPUN RUNKO: %d C",
                heating_pump_temp());
    return measure_result;
}

const char *world_measure_pipes(void)
{
    pipe_result[0] = 0;
    if (!world_has_thermometer())
        return pipe_result;
    sprintf(pipe_result, "MITTAUS: MENOVESI %d C PALUUVESI %d C",
            heating_supply_temp(), heating_return_temp());
    return pipe_result;
}

void world_reset(void)
{
    int i;

    for (i = 0; i < WORLD_OBJECT_COUNT; ++i)
        objects[i].used = 0;
    inventory_count = 0;
    action_result = "";
    measure_result[0] = 0;
    pipe_result[0] = 0;
}

void world_get_state(WorldState *state)
{
    int i;

    if (state == 0)
        return;
    state->cart_used = 0;
    for (i = 0; i < WORLD_OBJECT_COUNT; ++i)
        if (objects[i].kind == OBJ_CART && objects[i].used)
            state->cart_used = 1;
    state->has_thermometer = world_has_thermometer();
}

int world_set_state(const WorldState *state)
{
    int i;

    if (state == 0)
        return 0;
    if ((state->cart_used != 0 && state->cart_used != 1) ||
        (state->has_thermometer != 0 && state->has_thermometer != 1))
        return 0;
    for (i = 0; i < WORLD_OBJECT_COUNT; ++i)
        objects[i].used = 0;
    for (i = 0; i < WORLD_OBJECT_COUNT; ++i)
        if (objects[i].kind == OBJ_CART)
            objects[i].used = state->cart_used ? 1 : 0;
    inventory_count = 0;
    if (state->has_thermometer) {
        inventory[0] = "LAMPOMITTARI";
        inventory_count = 1;
    }
    action_result = "";
    measure_result[0] = 0;
    pipe_result[0] = 0;
    return 1;
}
