#include "world.h"

typedef struct {
    int col;
    int row;
    const char *name;
    const char *line0;
    const char *line1;
    const char *item;
    int used;
} WorldObject;

static WorldObject objects[WORLD_OBJECT_COUNT] = {
    { 17, 1, "LAMMONJAKOPUMPPU",
      "KAYNNISSA. PAINE 1.3 BAR.",
      "MENOVESI 24 C. PALUUVESI 22 C.", 0, 0 },
    { 17, 2, "SAATOAUTOMATIIKKA",
      "MENOVESI 24 C. PALUUVESI 22 C.",
      "LAMPOTILAT SAAVUTTANEET TAVOITTEEN.", 0, 0 },
    { 2, 10, "TYOKALUVAUNU",
      "VAUNUSSA ON LAMPOTILAMITTARI.",
      "OTA SE KAYTTOON PAINAMALLA ENTER.", "LAMPOTILAMITTARI", 0 }
};

static const char *tasks[WORLD_TASK_COUNT] = {
    "1. PATTERI EI LAMPENE (ASUNTO 12)",
    "2. LAMMITYKSEN PAINE ON LASKENUT",
    "3. PUMPPU PITAA POIKKEAVAA AANTA"
};

static const char *inventory[WORLD_MAX_ITEMS];
static int inventory_count = 0;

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

const char *world_object_line(int index, int line)
{
    if (index < 0 || index >= WORLD_OBJECT_COUNT)
        return "";
    if (line == 0)
        return objects[index].line0;
    if (line == 1) {
        if (objects[index].used && objects[index].item != 0)
            return "VAUNU ON JO TYHJENNETTY.";
        return objects[index].line1;
    }
    return "";
}

int world_use_object(int index)
{
    if (index < 0 || index >= WORLD_OBJECT_COUNT)
        return 0;
    if (objects[index].used || objects[index].item == 0)
        return 0;
    objects[index].used = 1;
    if (inventory_count < WORLD_MAX_ITEMS) {
        inventory[inventory_count] = objects[index].item;
        ++inventory_count;
    }
    return 1;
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
    return tasks[index];
}
