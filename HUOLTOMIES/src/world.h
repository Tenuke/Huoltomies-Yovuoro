#ifndef WORLD_H
#define WORLD_H

#define WORLD_OBJECT_COUNT 8
#define WORLD_MAX_ITEMS    8

/* Object in the current room at (col, row), or -1. */
int world_object_at(int col, int row);
const char *world_object_name(int index);
const char *world_object_line(int index, int line);

/* Does Enter open the shared meter view instead of an object panel? */
int world_object_opens_meter_view(int index);

/* Mark an object as used. Returns 1 if it gave a new item. */
int world_use_object(int index);

/* Does the object have a fixing action? Label is 0 if not. */
const char *world_object_action_label(int index);

/* Do the fixing action. Returns a result text ("" if nothing happened). */
const char *world_do_action(int index);

int world_inventory_count(void);
const char *world_inventory_item(int index);

#endif
