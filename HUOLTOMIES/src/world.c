#include <stdio.h>
#include "world.h"
#include "heating.h"

#define OBJ_PUMP     0
#define OBJ_AUTO     1
#define OBJ_CART     2
#define OBJ_SUPPLY   3
#define OBJ_RETURN   4
#define OBJ_PRESSURE 5
#define OBJ_RADIATOR 6
#define OBJ_BOARD    7

typedef struct {
    int col;
    int row;
    int kind;
    const char *name;
    int used;
} WorldObject;

static WorldObject objects[WORLD_OBJECT_COUNT] = {
    { 17, 1, OBJ_PUMP,     "KIERTOVESIPUMPPU", 0 },
    { 17, 2, OBJ_AUTO,     "RAKENNUSAUTOMATIO", 0 },
    { 2, 10, OBJ_CART,     "TYOKALUKARRY", 0 },
    { 17, 3, OBJ_SUPPLY,   "MENOVEDEN LAMPOMITTARI", 0 },
    { 17, 4, OBJ_RETURN,   "PALUUVEDEN LAMPOMITTARI", 0 },
    { 17, 5, OBJ_PRESSURE, "PAINEMITTARI", 0 },
    { 2, 1,  OBJ_RADIATOR, "PATTERI (ASUNTO 12)", 0 },
    { 17, 6, OBJ_BOARD,    "MITTARITAULU", 0 }
};

static const char *tasks[WORLD_TASK_COUNT] = {
    "1. PATTERI EI LAMPENE (ASUNTO 12)",
    "2. LAMMITYSVERKON PAINE ON LASKENUT",
    "3. KIERTOVESIPUMPPU PITAA POIKKEAVAA AANTA"
};

static const char *inventory[WORLD_MAX_ITEMS];
static int inventory_count = 0;

static char task_buf[64];
static const char *action_result = "";

int world_object_at(int col, int row)
{
    int i;

    for (i = 0; i < WORLD_OBJECT_COUNT; ++i)
        if (objects[i].col == col && objects[i].row == row)
            return i;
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
    return 0;
}

const char *world_do_action(int index)
{
    action_result = "";
    if (world_object_action_label(index) == 0)
        return action_result;
    if (objects[index].kind == OBJ_RADIATOR) {
        if (heating_open_radiator_valve())
            action_result = "VENTTIILI AVATTU. PATTERI ALKAA LAMMETA.";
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

int world_task_count(void)
{
    return WORLD_TASK_COUNT;
}

const char *world_task_text(int index)
{
    if (index < 0 || index >= WORLD_TASK_COUNT)
        return "";
    if (index == 0 && heating_radiator_heats()) {
        sprintf(task_buf, "%s - VALMIS", tasks[0]);
        return task_buf;
    }
    return tasks[index];
}
