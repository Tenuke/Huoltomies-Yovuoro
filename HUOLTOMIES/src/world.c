#include <stdio.h>
#include <string.h>
#include "world.h"
#include "heating.h"
#include "shift.h"
#include "iv.h"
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
#define OBJ_STRAINER 12
#define OBJ_APT_LEAK 13
#define OBJ_DHW_PUMP 14
#define OBJ_LAMP     15
#define OBJ_APT_FUSE 16

#define LAMP_PART_COST 12   /* EUR, spare bulb from the maintenance budget */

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
    { ROOM_STORAGE, 3, 2, OBJ_STORAGE, "VARASTON HYLLYT", 0 },
    { ROOM_HEAT, 16, 1, OBJ_STRAINER, "LAMMITYKSEN SIHTI", 0 },
    { ROOM_APT4, 18, 1, OBJ_APT_LEAK, "ASUNNON PAANEVENTTIILI", 0 },
    { ROOM_HEAT, 16, 2, OBJ_DHW_PUMP, "KAYTTOVESIKIERON PUMPPU", 0 },
    { ROOM_STAIR_B1, 16, 1, OBJ_LAMP, "PORRASHUONEEN VALAISIN", 0 },
    { ROOM_ELECTRIC, 12, 2, OBJ_APT_FUSE, "ASUNTOJEN SULAKEKESKUS", 0 }
};

static int stair_lamp_burnt;
static int apt_fuse_blown;

static const char *inventory[WORLD_MAX_ITEMS];
static int inventory_count = 0;

static const char *action_result = "";
static char measure_result[32];
static char pipe_result[64];
static char buy_result[64];

static int has_item(const char *name)
{
    int i;

    for (i = 0; i < inventory_count; ++i)
        if (strcmp(inventory[i], name) == 0)
            return 1;
    return 0;
}

static void add_item(const char *name)
{
    if (has_item(name) || inventory_count >= WORLD_MAX_ITEMS)
        return;
    inventory[inventory_count] = name;
    ++inventory_count;
}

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

/* Apartment number (1-12) of the room, or 0 for other rooms. */
static int apartment_of_room(int room)
{
    if (room >= ROOM_APT1 && room <= ROOM_APT12)
        return room - ROOM_APT1 + 1;
    return 0;
}

static const char *build_line(int index, int line)
{
    int temp, apt;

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
        if (heating_radiator_leak()) {
            if (line == 0)
                return "PATTERI ON LAMMIN. VENTTIILI VUOTAA.";
            return "LATTIALLA ON VETTA. SULJE VENTTIILI.";
        }
        if (line == 0)
            return heating_radiator_heats() ? "PATTERI ON LAMMIN."
                                            : "PATTERI ON KYLMA.";
        if (heating_radiator_valve_open())
            return "PATTERIVENTTIILI ON AUKI.";
        return "PATTERIVENTTIILI ON KIINNI. VESI EI KIERRA.";
    case OBJ_RADIATOR_OTHER:
        apt = apartment_of_room(objects[index].room);
        if (apt != 0 && heating_apt_valve_closed() == apt) {
            if (line == 0)
                return "PATTERI ON KYLMAA.";
            return "PATTERIVENTTIILI ON KIINNI.";
        }
        if (apt != 0 && heating_apt_radiator_air() == apt) {
            if (line == 0)
                return "PATTERI ON YLHAALTA KYLMAA.";
            return "PATTERISSA ON ILMAA. ILMAA PATTERI.";
        }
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
        if (iv_fuse_blown()) {
            if (line == 0)
                return "KONE SEISOO. EI AANIA.";
            return "SULAKE F1 ON PALANUT.";
        }
        if (iv_contactor_broken()) {
            if (line == 0)
                return "KONE SEISOO. EI AANIA.";
            return "SULAKE EHJA. KONTAKTORI EI VEDA.";
        }
        if (iv_filter_clogged()) {
            if (line == 0)
                return "KONE KAYNNISSA. SUODATIN ON TUKOSSA.";
            return "PAINE-ERO 240 PA. TULOILMA +16 C.";
        }
        if (iv_hose_loose()) {
            if (line == 0)
                return "KONE KAYNNISSA. AUTOMAATIO HALYTTAA.";
            return "PAINE-ERO 240 PA. SUODATIN NAYTTAA PUHTAALTA.";
        }
        if (iv_pressure_sensor_fault()) {
            if (line == 0)
                return "KONE KAYNNISSA. AUTOMAATIO HALYTTAA.";
            return "PAINE-ERO 240 PA. SUODATIN PUHDAS, LETKU KIINNI.";
        }
        if (line == 0)
            return "KONE KAYNNISSA. PUHALTAA TASAISESTI.";
        if (line == 1)
            return "TULOILMA +18 C. POISTOILMA +22 C.";
        return "";
    case OBJ_ELECTRIC:
        if (heating_motor_tripped()) {
            if (line == 0)
                return "PAASYOTTEET PAALLA. JANNITE 230 V.";
            return "MOOTTORINSUOJA ON LAUENNUT.";
        }
        if (line == 0)
            return "PAASYOTTEET PAALLA. JANNITE 230 V.";
        if (line == 1)
            return "EI HAVAINTOJA. EI TOIMENPITEITA.";
        return "";
    case OBJ_CART:
        if (line == 0) {
            if (objects[index].used)
                return "LAMPOMITTARI ON OTETTU.";
            return "LAMPOMITTARI JA ERIKOISTYOKALUT.";
        }
        return "";
    case OBJ_STORAGE:
        if (line == 0)
            return "HYLLYT OVAT JARJESTYKSESSA.";
        if (line == 1)
            return "EI HAVAINTOJA. EI TOIMENPITEITA.";
        return "";
    case OBJ_STRAINER:
        if (line == 0) {
            if (heating_strainer_clogged())
                return "SIHTI ON TUKOSSA. VIRTAUS ON HEIKENTYNYT.";
            return "SIHTI ON PUHDAS.";
        }
        if (heating_strainer_clogged())
            return "PUHDISTA SIHTI.";
        return "EI TOIMENPITEITA.";
    case OBJ_APT_LEAK:
        if (line == 0) {
            if (heating_apartment_leak())
                return "KYLPYHUONEESSA ON VETTA LATTIALLA.";
            return "EI VUOTOA.";
        }
        if (heating_apartment_leak())
            return "PAANEVENTTIILI VUOTAA.";
        return "EI TOIMENPITEITA.";
    case OBJ_DHW_PUMP:
        if (line == 0) {
            if (heating_dhw_pump_stopped())
                return "PUMPPU SEISOO. LAMMIN VESI JAHTYY.";
            return "KAYNNISSA. LAMMIN VESI KIERTAA.";
        }
        if (heating_dhw_pump_stopped())
            return "KAYNNISTA PUMPPU.";
        return "EI TOIMENPITEITA.";
    case OBJ_LAMP:
        if (line == 0) {
            if (stair_lamp_burnt)
                return "VALAISIN ON PIMEA. LAMPPU ON PALANUT.";
            return "VALAISIN PALAA.";
        }
        if (stair_lamp_burnt)
            return "VAIHDA LAMPPU. VARAOSA 12 EUR.";
        return "EI TOIMENPITEITA.";
    case OBJ_APT_FUSE:
        if (line == 0) {
            if (apt_fuse_blown)
                return "ASUNNON 9 SULAKE ON PALANUT.";
            return "SULAKKEET OVAT EHJAT.";
        }
        if (apt_fuse_blown)
            return "PALAUTA SULAKE.";
        return "EI TOIMENPITEITA.";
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
    if (line == 1)
        return build_line(index, 1);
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
    add_item("LAMPOMITTARI");
    return 1;
}

int world_object_tool_shop(int index)
{
    if (index < 0 || index >= WORLD_OBJECT_COUNT)
        return 0;
    return objects[index].kind == OBJ_CART;
}

int world_tool_price(int tool)
{
    if (tool == WORLD_TOOL_CAMERA)
        return 300;
    if (tool == WORLD_TOOL_MULTIMETER)
        return 200;
    return 0;
}

int world_tool_owned(int tool)
{
    if (tool == WORLD_TOOL_CAMERA)
        return has_item("LAMPOKAMERA");
    if (tool == WORLD_TOOL_MULTIMETER)
        return has_item("YLEISMITTARI");
    return 0;
}

int world_has_camera(void)
{
    return world_tool_owned(WORLD_TOOL_CAMERA);
}

int world_has_multimeter(void)
{
    return world_tool_owned(WORLD_TOOL_MULTIMETER);
}

const char *world_buy_tool(int tool)
{
    const char *name;
    int price;

    buy_result[0] = 0;
    if (tool != WORLD_TOOL_CAMERA && tool != WORLD_TOOL_MULTIMETER)
        return buy_result;
    name = (tool == WORLD_TOOL_CAMERA) ? "LAMPOKAMERAN" : "YLEISMITTARIN";
    if (world_tool_owned(tool)) {
        strcpy(buy_result, "OMISTAT JO TAMAN TYOKALUN.");
        return buy_result;
    }
    price = world_tool_price(tool);
    if (!shift_spend_tools(price)) {
        strcpy(buy_result, "BUDJETTI EI RIITA.");
        return buy_result;
    }
    add_item((tool == WORLD_TOOL_CAMERA) ? "LAMPOKAMERA" : "YLEISMITTARI");
    sprintf(buy_result, "OSTIT %s. BUDJETTIA JALJELLA %ld EUR.",
            name, shift_budget_left());
    return buy_result;
}

const char *world_multimeter_test(void)
{
    if (!world_has_multimeter())
        return "";
    if (map_room() == ROOM_VENT) {
        if (iv_fuse_blown())
            return "YLEISMITTARI: IV-KONEEN SULAKE F1 PALANUT.";
        if (iv_contactor_broken())
            return "YLEISMITTARI: IV-KONEEN KONTAKTORI RIKKI.";
        if (iv_pressure_sensor_fault())
            return "YLEISMITTARI: PAINE-EROANTURI VIALLINEN.";
        return "YLEISMITTARI: IV-KONEEN SYOTTO EHJA.";
    }
    if (heating_supply_wire_fault())
        return "YLEISMITTARI: MENOANTURIN PIIRI AUKI. JOHDINVIKA.";
    if (heating_return_wire_fault())
        return "YLEISMITTARI: PALUUANTURIN PIIRI AUKI. JOHDINVIKA.";
    if (heating_pressure_sensor_fault())
        return "YLEISMITTARI: PAINEANTURI VIALLINEN.";
    return "YLEISMITTARI: MENOANTURIN PIIRI EHJA.";
}

const char *world_object_action_label(int index)
{
    if (index < 0 || index >= WORLD_OBJECT_COUNT)
        return 0;
    if (objects[index].kind == OBJ_RADIATOR) {
        if (heating_radiator_leak())
            return "SULJE PATTERIVENTTIILI";
        if (!heating_radiator_valve_open())
            return "AVAA PATTERIVENTTIILI";
        return 0;
    }
    if (objects[index].kind == OBJ_RADIATOR_OTHER) {
        if (apartment_of_room(objects[index].room) != 0 &&
            heating_apt_valve_closed() ==
                apartment_of_room(objects[index].room))
            return "AVAA PATTERIVENTTIILI";
        if (apartment_of_room(objects[index].room) != 0 &&
            heating_apt_radiator_air() ==
                apartment_of_room(objects[index].room))
            return "ILMAA PATTERI";
        return 0;
    }
    if (objects[index].kind == OBJ_PUMP && !heating_pump_running())
        return "KAYNNISTA PUMPPU";
    if (objects[index].kind == OBJ_IV) {
        if (iv_fuse_blown())
            return "VAIHDA SULAKE";
        if (iv_contactor_broken())
            return 0;
        if (iv_hose_loose())
            return "KIINNITA ANTURIN LETKU";
        if (iv_filter_clogged())
            return "VAIHDA SUODATIN";
        return 0;
    }
    if (objects[index].kind == OBJ_ELECTRIC && heating_motor_tripped())
        return "PALAUTA MOOTTORINSUOJA";
    if (objects[index].kind == OBJ_STRAINER && heating_strainer_clogged())
        return "PUHDISTA SIHTI";
    if (objects[index].kind == OBJ_APT_LEAK && heating_apartment_leak())
        return "SULJE PAANEVENTTIILI";
    if (objects[index].kind == OBJ_DHW_PUMP && heating_dhw_pump_stopped())
        return "KAYNNISTA KAYTTOVESIPUMPPU";
    if (objects[index].kind == OBJ_LAMP && stair_lamp_burnt)
        return "VAIHDA LAMPPU";
    if (objects[index].kind == OBJ_APT_FUSE && apt_fuse_blown)
        return "PALAUTA SULAKE";
    return 0;
}

const char *world_do_action(int index)
{
    action_result = "";
    if (world_object_action_label(index) == 0)
        return action_result;
    if (objects[index].kind == OBJ_RADIATOR) {
        if (heating_radiator_leak()) {
            if (heating_close_leaking_valve()) {
                shift_advance_minutes(5);
                action_result = "VENTTIILI SULJETTU. VUOTO LAKKASI.";
            }
        } else if (heating_open_radiator_valve()) {
            shift_advance_minutes(5);
            action_result = "VENTTIILI AVATTU. PATTERI ALKAA LAMMETA.";
        }
    } else if (objects[index].kind == OBJ_PUMP) {
        if (heating_motor_tripped()) {
            action_result = "PUMPPU EI KAYNNISTY. TARKISTA SAHKOPAAKESKUS.";
        } else if (heating_restart_pump()) {
            shift_advance_minutes(5);
            shift_notify_pump_restarted();
            action_result = "PUMPPU KAYNNISTYI UUDELLEEN.";
        }
    } else if (objects[index].kind == OBJ_RADIATOR_OTHER) {
        if (apartment_of_room(objects[index].room) != 0 &&
            heating_apt_valve_closed() ==
                apartment_of_room(objects[index].room)) {
            heating_set_apt_valve_closed(0);
            shift_advance_minutes(5);
            action_result = "VENTTIILI AVATTU. PATTERI ALKAA LAMMETA.";
        } else if (apartment_of_room(objects[index].room) != 0 &&
                   heating_bleed_radiator(
                       apartment_of_room(objects[index].room))) {
            shift_advance_minutes(4);
            action_result = "PATTERI ILMATTU. PATTERI LAMPENEE.";
        }
    } else if (objects[index].kind == OBJ_IV) {
        if (iv_fuse_blown()) {
            iv_set_fuse_blown(0);
            shift_advance_minutes(5);
            action_result = "SULAKE VAIHDETTU. ILMAVAIHTO KAYNNISTYI.";
        } else if (iv_hose_loose()) {
            iv_set_hose_loose(0);
            shift_advance_minutes(5);
            action_result = "LETKU KIINNITETTY. PAINE-ERO 80 PA.";
        } else if (iv_filter_clogged()) {
            iv_set_filter_clogged(0);
            shift_advance_minutes(10);
            action_result = "SUODATIN VAIHDETTU. ILMAVAIHTO TOIMII.";
        }
    } else if (objects[index].kind == OBJ_ELECTRIC) {
        if (heating_motor_tripped()) {
            heating_set_motor_tripped(0);
            if (!heating_pump_running())
                heating_set_pump_stopped(0);
            shift_notify_pump_restarted();
            shift_advance_minutes(5);
            action_result = "MOOTTORINSUOJA PALAUTETTU. PUMPPU KAYNNISTYI.";
        }
    } else if (objects[index].kind == OBJ_STRAINER) {
        if (heating_strainer_clogged()) {
            heating_set_strainer_clogged(0);
            shift_advance_minutes(10);
            action_result = "SIHTI PUHDISTETTU. VIRTAUS PALAUTUI.";
        }
    } else if (objects[index].kind == OBJ_APT_LEAK) {
        if (heating_close_apartment_valve()) {
            shift_advance_minutes(5);
            action_result = "PAANEVENTTIILI SULJETTU. VUOTO LAKKASI.";
        }
    } else if (objects[index].kind == OBJ_DHW_PUMP) {
        if (heating_restart_dhw_pump()) {
            shift_advance_minutes(5);
            action_result = "KAYTTOVESIKIERON PUMPPU KAYNNISTYI.";
        }
    } else if (objects[index].kind == OBJ_LAMP) {
        if (stair_lamp_burnt) {
            if (shift_spend_fee(LAMP_PART_COST)) {
                stair_lamp_burnt = 0;
                shift_advance_minutes(5);
                action_result = "LAMPPU VAIHDETTU. VALO SYTTYI.";
            } else {
                action_result = "BUDJETTI EI RIITA VARAOSAAN.";
            }
        }
    } else if (objects[index].kind == OBJ_APT_FUSE) {
        if (apt_fuse_blown) {
            apt_fuse_blown = 0;
            shift_advance_minutes(5);
            action_result = "SULAKE PALAUTETTU. SAHKOT TOIMIVAT.";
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
    return has_item("LAMPOMITTARI");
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
    if (!(world_has_thermometer() || world_has_camera()) ||
        !world_object_can_measure(index))
        return measure_result;
    if (objects[index].kind == OBJ_RADIATOR)
        sprintf(measure_result, "PATTERIN PINTA: %d C",
                heating_radiator_temp());
    else if (objects[index].kind == OBJ_RADIATOR_OTHER) {
        int apt;

        apt = apartment_of_room(objects[index].room);
        sprintf(measure_result, "PATTERIN PINTA: %d C",
                apt ? heating_apartment_radiator_temp(apt)
                    : heating_network_radiator_temp());
    }
    else if (objects[index].kind == OBJ_PUMP)
        sprintf(measure_result, "PUMPUN RUNKO: %d C",
                heating_pump_temp());
    return measure_result;
}

const char *world_measure_pipes(void)
{
    pipe_result[0] = 0;
    if (!(world_has_thermometer() || world_has_camera()))
        return pipe_result;
    sprintf(pipe_result, "MITTAUS: MENOVESI %d C PALUUVESI %d C",
            heating_supply_temp(), heating_return_temp());
    return pipe_result;
}

int world_stair_lamp_burnt(void)
{
    return stair_lamp_burnt;
}

void world_set_stair_lamp_burnt(int on)
{
    stair_lamp_burnt = on ? 1 : 0;
}

int world_apt_fuse_blown(void)
{
    return apt_fuse_blown;
}

void world_set_apt_fuse_blown(int on)
{
    apt_fuse_blown = on ? 1 : 0;
}

void world_reset(void)
{
    int i;

    for (i = 0; i < WORLD_OBJECT_COUNT; ++i)
        objects[i].used = 0;
    inventory_count = 0;
    stair_lamp_burnt = 0;
    apt_fuse_blown = 0;
    action_result = "";
    measure_result[0] = 0;
    pipe_result[0] = 0;
    buy_result[0] = 0;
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
    state->has_camera = world_has_camera();
    state->has_multimeter = world_has_multimeter();
    state->stair_lamp_burnt = stair_lamp_burnt;
    state->apt_fuse_blown = apt_fuse_blown;
}

int world_set_state(const WorldState *state)
{
    int i;

    if (state == 0)
        return 0;
    if ((state->cart_used != 0 && state->cart_used != 1) ||
        (state->has_thermometer != 0 && state->has_thermometer != 1) ||
        (state->has_camera != 0 && state->has_camera != 1) ||
        (state->has_multimeter != 0 && state->has_multimeter != 1) ||
        (state->stair_lamp_burnt != 0 && state->stair_lamp_burnt != 1) ||
        (state->apt_fuse_blown != 0 && state->apt_fuse_blown != 1))
        return 0;
    for (i = 0; i < WORLD_OBJECT_COUNT; ++i)
        objects[i].used = 0;
    for (i = 0; i < WORLD_OBJECT_COUNT; ++i)
        if (objects[i].kind == OBJ_CART)
            objects[i].used = state->cart_used ? 1 : 0;
    inventory_count = 0;
    if (state->has_thermometer)
        add_item("LAMPOMITTARI");
    if (state->has_camera)
        add_item("LAMPOKAMERA");
    if (state->has_multimeter)
        add_item("YLEISMITTARI");
    stair_lamp_burnt = state->stair_lamp_burnt ? 1 : 0;
    apt_fuse_blown = state->apt_fuse_blown ? 1 : 0;
    action_result = "";
    measure_result[0] = 0;
    pipe_result[0] = 0;
    return 1;
}
