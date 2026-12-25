#ifndef WORLD_H
#define WORLD_H

#define WORLD_OBJECT_COUNT 27
#define WORLD_MAX_ITEMS    8

/* Special tools bought from the maintenance budget at the tool cart. */
#define WORLD_TOOL_CAMERA     0   /* thermal camera, 300 EUR */
#define WORLD_TOOL_MULTIMETER 1   /* multimeter, 200 EUR */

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

/* Contact thermometer (LAMPOMITTARI) in the inventory. */
int world_has_thermometer(void);

/* Special tools (0.20.0). */
int world_has_camera(void);
int world_has_multimeter(void);
int world_object_tool_shop(int index);       /* 1 for the tool cart */
int world_tool_owned(int tool);              /* 0/1 */
int world_tool_price(int tool);              /* EUR */
const char *world_buy_tool(int tool);        /* result text */
/* Multimeter test. In the heating room it tests the supply sensor
   circuit; in the ventilation room it tests the IV unit fuse and
   contactor (true state). */
const char *world_multimeter_test(void);

/* Can the object be measured with the contact thermometer (or the
   thermal camera, which works without touching the object)? */
int world_object_can_measure(int index);

/* Measure the surface temperature of the object. Returns the result
   text, or "" if the object cannot be measured or no measuring tool
   is in the inventory. */
const char *world_measure_object(int index);

/* Measure the supply and return pipes of the heating network (true
   state). Returns "" without the thermometer or the thermal camera. */
const char *world_measure_pipes(void);

/* Building fixtures that can fail (0.23.0): the stairwell lamp of
   stairwell B and the apartment fuse panel in the electrical room.
   Both are simple self-fix jobs (spare part 12 EUR for the lamp). */
int world_stair_lamp_burnt(void);
void world_set_stair_lamp_burnt(int on);
int world_apt_fuse_blown(void);
void world_set_apt_fuse_blown(int on);

/* Per-night world state used by saving and loading (0.16.0, tools
   0.20.0, fixtures 0.23.0). */
typedef struct {
    int cart_used;
    int has_thermometer;
    int has_camera;
    int has_multimeter;
    int stair_lamp_burnt;
    int apt_fuse_blown;
} WorldState;

void world_get_state(WorldState *state);
int world_set_state(const WorldState *state);
void world_reset(void);

#endif
