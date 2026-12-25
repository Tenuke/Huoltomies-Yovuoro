#include "heating.h"

/* True state: heating network (secondary side). */
static int pump_running;
static int pump_noise;
static int supply_temp;
static int return_temp;
static int pressure_dbar;
static int radiator_valve_open;

/* True state: district heating (primary side) and controls. */
static int outdoor_temp;
static int primary_supply_temp;
static int primary_return_temp;
static int primary_diff_dbar;
static int energy_total_kwh;
static int valve_position;
static int dhw_temp;
static int dhw_target_temp;

/* Values derived from the state by heating_update(). */
static int energy_power_kw;
static int flow_dl_h;
static int supply_target;

/* Fault switches. */
static int pump_stopped;
static int pump_noise_fault;
static int pressure_fault;
static int valve_stuck;
static int supply_sensor_mode;    /* 0 ok, 1 stuck at 45 C, 2 stuck at 60 C */
static int return_sensor_mode;    /* 0 ok, 1 stuck at 45 C, 2 stuck at 25 C, 3 wiring fault (0 C) */
static int outdoor_sensor_mode;   /* 0 ok, 1 stuck at +10, 2 cold at -25 */
static int dhw_sensor_mode;       /* 0 ok, 1 stuck at target, 2 shows 22 C, 3 shows 45 C */
static int pressure_sensor_mode;  /* 0 ok, 1 false low alarm, 2 low pressure masked */
static int flow_switch_fault;     /* automation reads pump stopped */
static int supply_wire_fault;     /* automation reads 0 C, valve closed */
static int radiator_leak;         /* leaking radiator valve (apartment 12) */
static int motor_tripped;         /* motor protection relay tripped */
static int strainer_clogged;      /* clogged heating network strainer */
static int apt_valve_closed;      /* resident valve closed, apartment 1-12 or 0 */
static int apartment_leak;        /* water leak in apartment 4 */
static int apt_radiator_air;      /* air lock in a radiator, apartment 1-12 or 0 */
static int dhw_pump_stopped;      /* domestic hot water circulation pump stopped */

/* Sensor layer: values the automation reads and shows.
   Kept separate so sensor faults can be added later. */
static int auto_supply_temp;
static int auto_return_temp;
static int auto_pressure_dbar;
static int auto_outdoor_temp;
static int auto_supply_target;
static int auto_dhw_temp;
static int auto_valve_position;
static int auto_pump_running;
static int auto_pressure_alarm;

#define ROOM_TEMP           22
#define PRIMARY_RETURN_OK   45
#define PRIMARY_APPROACH    5
#define VALVE_BASE          9   /* % opening that gives full flow */
#define VALVE_GAIN          3   /* % per 1 C control error */
#define SUPPLY_SENSOR_STUCK 45  /* C shown by faulty supply sensor, mode 1 */
#define SUPPLY_SENSOR_HIGH 60   /* C shown by faulty supply sensor, mode 2 */
#define OUTDOOR_SENSOR_STUCK 10 /* C shown by the faulty outdoor sensor */
#define OUTDOOR_SENSOR_COLD (-25) /* C shown by the outdoor sensor in hard frost */
#define RETURN_SENSOR_STUCK 45  /* C shown by faulty return sensor, mode 1 */
#define RETURN_SENSOR_LOW 25    /* C shown by faulty return sensor, mode 2 */
#define DHW_SENSOR_OVERHEAT 75  /* C, real water with faulty hot water sensor */
#define DHW_SENSOR_MID 45       /* C shown by faulty hot water sensor, mode 3 */

/* True secondary-side temperatures and energy values for the current
   valve position and limits. Integer math only. */
static void update_true_state(void)
{
    int delta;
    int transfer;
    int capacity;
    int heat_demand;

    /* Temperature drop over the heating network. Example: -5 C -> 4 C. */
    delta = 2 + (20 - outdoor_temp) / 10;
    if (delta < 2)
        delta = 2;

    /* Heat transfer 0..100 %. No circulation or a stuck valve stops it.
       Low pressure weakens the flow and the heat transfer. The valve
       must be open enough: VALVE_BASE % gives full flow. */
    transfer = 100;
    if (!pump_running || valve_stuck)
        transfer = 0;
    else if (pressure_dbar < HEATING_PRESSURE_MIN_DBAR)
        transfer = 60;
    capacity = valve_position * 100 / VALVE_BASE;
    if (capacity > 100)
        capacity = 100;
    if (capacity < 0)
        capacity = 0;
    transfer = transfer * capacity / 100;
    if (strainer_clogged)
        transfer = transfer * 50 / 100;

    heat_demand = (20 - outdoor_temp) * 2;
    if (heat_demand < 0)
        heat_demand = 0;

    if (transfer == 0) {
        supply_temp = ROOM_TEMP;
        return_temp = ROOM_TEMP;
        primary_return_temp = primary_supply_temp;
        energy_power_kw = 0;
        flow_dl_h = 0;
    } else {
        supply_temp = ROOM_TEMP +
                      (supply_target - ROOM_TEMP) * transfer / 100;
        return_temp = supply_temp - delta * transfer / 100;
        primary_return_temp = primary_supply_temp -
            (primary_supply_temp - PRIMARY_RETURN_OK) * transfer / 100;
        energy_power_kw = heat_demand * transfer / 100;
        flow_dl_h = 11 * transfer / 100;
    }

    /* Example consumption counter: 1 kWh per 600 s at 50 kW would need a
       clock, so the counter is kept as a state value until phase 5. */
}

/* Read the automation sensor layer. A faulty supply sensor is stuck
   at SUPPLY_SENSOR_STUCK and a faulty outdoor sensor at
   OUTDOOR_SENSOR_STUCK. A faulty hot water sensor shows the target
   temperature while the real water is cold. */
static int outdoor_sensor_reading(void)
{
    if (outdoor_sensor_mode == 1)
        return OUTDOOR_SENSOR_STUCK;
    if (outdoor_sensor_mode == 2)
        return OUTDOOR_SENSOR_COLD;
    return outdoor_temp;
}

static void update_sensors(void)
{
    if (supply_wire_fault)
        auto_supply_temp = 0;
    else if (supply_sensor_mode == 1)
        auto_supply_temp = SUPPLY_SENSOR_STUCK;
    else if (supply_sensor_mode == 2)
        auto_supply_temp = SUPPLY_SENSOR_HIGH;
    else
        auto_supply_temp = supply_temp;
    if (return_sensor_mode == 1)
        auto_return_temp = RETURN_SENSOR_STUCK;
    else if (return_sensor_mode == 2)
        auto_return_temp = RETURN_SENSOR_LOW;
    else if (return_sensor_mode == 3)
        auto_return_temp = 0;   /* broken sensor circuit */
    else
        auto_return_temp = return_temp;
    if (pressure_sensor_mode == 1)
        auto_pressure_dbar = 7;     /* false low reading */
    else if (pressure_sensor_mode == 2)
        auto_pressure_dbar = 14;    /* low pressure masked */
    else
        auto_pressure_dbar = pressure_dbar;
    auto_outdoor_temp = outdoor_sensor_reading();
    auto_supply_target = supply_target;
    auto_valve_position = valve_position;
    auto_pump_running = (pump_running && !flow_switch_fault) ? 1 : 0;
    auto_pressure_alarm =
        (auto_pressure_dbar < HEATING_PRESSURE_MIN_DBAR) ? 1 : 0;
    if (dhw_sensor_mode == 1)
        auto_dhw_temp = dhw_target_temp;
    else if (dhw_sensor_mode == 2)
        auto_dhw_temp = ROOM_TEMP;
    else if (dhw_sensor_mode == 3)
        auto_dhw_temp = DHW_SENSOR_MID;
    else
        auto_dhw_temp = dhw_temp;
}

/* Recompute all derived values from the true state. Integer math only.
   The system is modelled as one heat transfer chain:
     outdoor temp -> heating curve -> supply target -> valve position
     -> heat transfer -> temperatures, power and flow.
   The automation controls the valve from the measured supply temperature
   (sensor layer), so a sensor fault makes the control act on wrong data. */
static void heating_update(void)
{
    int delta;
    int nominal_return;
    int valve_desired;
    int denom;
    int error;
    int excess;

    pump_running = (pump_stopped || motor_tripped) ? 0 : 1;
    pump_noise = pump_noise_fault ? 1 : 0;
    /* True network pressure. A masked pressure sensor fault (mode 2)
       means the real pressure has dropped while the automation still
       reads 1.4 bar. */
    pressure_dbar = (pressure_fault || pressure_sensor_mode == 2) ? 7 : 14;

    /* True domestic hot water. With a faulty sensor the automation sees
       the target and keeps the hot water valve closed, so the real water
       cools to room temperature. An overheated sensor (mode 2) makes
       the automation keep the hot water valve open: real water 75 C. */
    if (dhw_sensor_mode == 1)
        dhw_temp = ROOM_TEMP;
    else if (dhw_sensor_mode == 2 || dhw_sensor_mode == 3)
        dhw_temp = DHW_SENSOR_OVERHEAT;
    else
        dhw_temp = dhw_target_temp;

    /* Heating curve: supply target from the outdoor temperature the
       automation measures. Example: -5 C -> 42 C; a faulty sensor stuck
       at +10 C lowers the target to 30 C, and a sensor showing -25 C
       raises the target to 58 C. */
    auto_outdoor_temp = outdoor_sensor_reading();
    supply_target = ROOM_TEMP + ((20 - auto_outdoor_temp) * 4) / 5;
    if (supply_target < ROOM_TEMP)
        supply_target = ROOM_TEMP;
    if (supply_target > 80)
        supply_target = 80;

    /* Temperature drop over the heating network. Example: -5 C -> 4 C. */
    delta = 2 + (20 - outdoor_temp) / 10;
    if (delta < 2)
        delta = 2;
    nominal_return = supply_target - delta;

    /* A return sensor stuck at 45 C (mode 1) makes the automation
       believe the network is losing too much heat. It lowers the supply
       target until the assumed return (target - delta) matches 45 C.
       A sensor stuck at 25 C (mode 2) makes it believe the network is
       losing too little heat: it raises the target instead. */
    if (return_sensor_mode == 1) {
        excess = RETURN_SENSOR_STUCK - nominal_return;
        if (excess > 0) {
            supply_target -= excess;
            if (supply_target < ROOM_TEMP)
                supply_target = ROOM_TEMP;
        }
        nominal_return = supply_target - delta;
    } else if (return_sensor_mode == 2) {
        excess = nominal_return - RETURN_SENSOR_LOW;
        if (excess > 0) {
            supply_target += excess;
            if (supply_target > 80)
                supply_target = 80;
        }
        nominal_return = supply_target - delta;
    } else if (return_sensor_mode == 3) {
        /* Broken sensor circuit: the automation reads 0 C and thinks
           the network is losing far too much heat. It raises the
           supply target to the maximum. */
        excess = nominal_return - 0;
        if (excess > 0) {
            supply_target += excess;
            if (supply_target > 80)
                supply_target = 80;
        }
        nominal_return = supply_target - delta;
    }

    /* Valve opening the automation needs to reach the target. */
    denom = primary_supply_temp - PRIMARY_APPROACH - nominal_return;
    if (denom <= 0) {
        valve_desired = 0;
    } else {
        valve_desired = (supply_target - nominal_return) * 100 / denom;
        if (valve_desired < 0)
            valve_desired = 0;
        if (valve_desired > 100)
            valve_desired = 100;
    }
    valve_position = valve_stuck ? 0 : valve_desired;

    /* First pass: true state with the base valve position, then read
       the sensors the automation uses. */
    update_true_state();
    update_sensors();

    /* Feedback control: the automation corrects the valve position from
       the measured supply temperature and the target. */
    if (!valve_stuck) {
        if (supply_wire_fault || pressure_sensor_mode == 1) {
            /* A broken sensor circuit or a false pressure alarm puts
               the automation in a safe state: the valve is closed. */
            valve_position = 0;
        } else {
            error = supply_target - auto_supply_temp;
            valve_desired = VALVE_BASE + VALVE_GAIN * error;
            if (valve_desired < 0)
                valve_desired = 0;
            if (valve_desired > 100)
                valve_desired = 100;
            valve_position = valve_desired;
        }

        /* Second pass: true state and sensors with the final valve. */
        update_true_state();
        update_sensors();
    }
}

void heating_init(void)
{
    /* Healthy system, except the radiator valve in apartment 12 is closed. */
    pump_stopped = 0;
    pump_noise_fault = 0;
    pressure_fault = 0;
    valve_stuck = 0;
    supply_sensor_mode = 0;
    return_sensor_mode = 0;
    outdoor_sensor_mode = 0;
    dhw_sensor_mode = 0;
    pressure_sensor_mode = 0;
    flow_switch_fault = 0;
    supply_wire_fault = 0;
    radiator_leak = 0;
    motor_tripped = 0;
    strainer_clogged = 0;
    apt_valve_closed = 0;
    apartment_leak = 0;
    apt_radiator_air = 0;
    dhw_pump_stopped = 0;

    pump_noise = 0;
    supply_temp = 42;
    return_temp = 38;
    pressure_dbar = 14;
    radiator_valve_open = 0;

    outdoor_temp = -5;
    primary_supply_temp = 85;
    primary_return_temp = 45;
    primary_diff_dbar = 8;
    energy_total_kwh = 12450;
    dhw_temp = 58;
    dhw_target_temp = 58;

    heating_update();
}

int heating_pump_running(void)
{
    return pump_running;
}

int heating_pump_noise(void)
{
    return pump_noise;
}

int heating_supply_temp(void)
{
    return supply_temp;
}

int heating_return_temp(void)
{
    return return_temp;
}

int heating_pressure_dbar(void)
{
    return pressure_dbar;
}

int heating_radiator_heats(void)
{
    return radiator_valve_open;
}

int heating_radiator_valve_open(void)
{
    return radiator_valve_open;
}

/* Contact thermometer: the radiator surface follows the mean water
   temperature when the valve is open. A closed valve leaves the
   radiator at room temperature. The pump body follows the return
   water; when the pump is stopped the water is not circulating and
   the body is at room temperature too. */
int heating_radiator_temp(void)
{
    if (!radiator_valve_open)
        return ROOM_TEMP;
    return (supply_temp + return_temp) / 2;
}

/* Other radiators in the building follow the mean water temperature of
   the heating network when the network circulates. A stopped pump or a
   closed control valve leaves the water at room temperature. */
int heating_network_radiator_temp(void)
{
    return (supply_temp + return_temp) / 2;
}

int heating_pump_temp(void)
{
    return return_temp;
}

int heating_supply_sensor_fault(void)
{
    return supply_sensor_mode != 0;
}

int heating_valve_stuck(void)
{
    return valve_stuck;
}

int heating_outdoor_sensor_mode(void)
{
    return outdoor_sensor_mode;
}

int heating_dhw_sensor_mode(void)
{
    return dhw_sensor_mode;
}

int heating_outdoor_sensor_fault(void)
{
    return outdoor_sensor_mode != 0;
}

int heating_dhw_sensor_fault(void)
{
    return dhw_sensor_mode != 0;
}

int heating_return_sensor_fault(void)
{
    return return_sensor_mode != 0;
}

int heating_pressure_sensor_fault(void)
{
    return pressure_sensor_mode != 0;
}

int heating_pressure_sensor_mode(void)
{
    return pressure_sensor_mode;
}

int heating_flow_switch_fault(void)
{
    return flow_switch_fault;
}

int heating_supply_wire_fault(void)
{
    return supply_wire_fault;
}

int heating_return_wire_fault(void)
{
    return return_sensor_mode == 3;
}

int heating_radiator_leak(void)
{
    return radiator_leak;
}

int heating_motor_tripped(void)
{
    return motor_tripped;
}

int heating_strainer_clogged(void)
{
    return strainer_clogged;
}

int heating_apt_valve_closed(void)
{
    return apt_valve_closed;
}

/* The radiator in an apartment follows the network temperature unless
   the resident's own valve is closed. A radiator with an air lock is
   cold on top and only half warm on the surface. */
int heating_apartment_radiator_temp(int apt)
{
    int mean;

    if (apt_valve_closed != 0 && apt_valve_closed == apt)
        return ROOM_TEMP;
    mean = heating_network_radiator_temp();
    if (apt_radiator_air != 0 && apt_radiator_air == apt)
        return ROOM_TEMP + (mean - ROOM_TEMP) / 2;
    return mean;
}

int heating_apt_radiator_air(void)
{
    return apt_radiator_air;
}

void heating_set_apt_radiator_air(int apt)
{
    if (apt < 0 || apt > 12)
        apt = 0;
    apt_radiator_air = apt;
    heating_update();
}

int heating_bleed_radiator(int apt)
{
    if (apt_radiator_air == 0 || apt_radiator_air != apt)
        return 0;
    apt_radiator_air = 0;
    heating_update();
    return 1;
}

int heating_dhw_pump_stopped(void)
{
    return dhw_pump_stopped;
}

void heating_set_dhw_pump_stopped(int on)
{
    dhw_pump_stopped = on ? 1 : 0;
    heating_update();
}

int heating_restart_dhw_pump(void)
{
    if (!dhw_pump_stopped)
        return 0;
    dhw_pump_stopped = 0;
    heating_update();
    return 1;
}

int heating_has_alarm(void)
{
    if (pump_stopped || pump_noise_fault || pressure_fault || valve_stuck ||
        supply_sensor_mode != 0 || return_sensor_mode != 0 ||
        outdoor_sensor_mode != 0 || dhw_sensor_mode != 0 ||
        pressure_sensor_mode != 0 || flow_switch_fault ||
        supply_wire_fault || radiator_leak || motor_tripped ||
        strainer_clogged || apt_valve_closed != 0 || apartment_leak ||
        apt_radiator_air != 0 || dhw_pump_stopped)
        return 1;
    return 0;
}

int heating_apartment_leak(void)
{
    return apartment_leak;
}

void heating_set_outdoor_temp(int temp)
{
    if (temp < -40)
        temp = -40;
    if (temp > 30)
        temp = 30;
    outdoor_temp = temp;
    heating_update();
}

int heating_primary_supply_temp(void)
{
    return primary_supply_temp;
}

int heating_primary_return_temp(void)
{
    return primary_return_temp;
}

int heating_primary_pressure_diff_dbar(void)
{
    return primary_diff_dbar;
}

int heating_energy_power_kw(void)
{
    return energy_power_kw;
}

int heating_energy_total_kwh(void)
{
    return energy_total_kwh;
}

int heating_primary_flow_dl_h(void)
{
    return flow_dl_h;
}

int heating_outdoor_temp(void)
{
    return outdoor_temp;
}

int heating_valve_position(void)
{
    return valve_position;
}

int heating_dhw_temp(void)
{
    return dhw_temp;
}

int heating_dhw_target_temp(void)
{
    return dhw_target_temp;
}

int heating_auto_supply_temp(void)
{
    return auto_supply_temp;
}

int heating_auto_return_temp(void)
{
    return auto_return_temp;
}

int heating_auto_pressure_dbar(void)
{
    return auto_pressure_dbar;
}

int heating_auto_outdoor_temp(void)
{
    return auto_outdoor_temp;
}

int heating_auto_supply_target(void)
{
    return auto_supply_target;
}

int heating_auto_dhw_temp(void)
{
    return auto_dhw_temp;
}

int heating_auto_valve_position(void)
{
    return auto_valve_position;
}

int heating_auto_pump_running(void)
{
    return auto_pump_running;
}

int heating_auto_pressure_alarm(void)
{
    return auto_pressure_alarm;
}

int heating_open_radiator_valve(void)
{
    if (radiator_valve_open)
        return 0;
    radiator_valve_open = 1;
    return 1;
}

int heating_restart_pump(void)
{
    if (!pump_stopped || motor_tripped)
        return 0;
    pump_stopped = 0;
    heating_update();
    return 1;
}

int heating_close_leaking_valve(void)
{
    if (!radiator_leak)
        return 0;
    radiator_leak = 0;
    radiator_valve_open = 0;
    heating_update();
    return 1;
}

int heating_close_apartment_valve(void)
{
    if (!apartment_leak)
        return 0;
    apartment_leak = 0;
    heating_update();
    return 1;
}

void heating_set_pump_stopped(int on)
{
    pump_stopped = on ? 1 : 0;
    heating_update();
}

void heating_set_pump_noise(int on)
{
    pump_noise_fault = on ? 1 : 0;
    heating_update();
}

void heating_set_pressure_fault(int on)
{
    pressure_fault = on ? 1 : 0;
    heating_update();
}

void heating_set_valve_stuck(int on)
{
    valve_stuck = on ? 1 : 0;
    heating_update();
}

void heating_set_supply_sensor_fault(int on)
{
    heating_set_supply_sensor_mode(on ? 1 : 0);
}

void heating_set_supply_sensor_mode(int mode)
{
    if (mode < 0 || mode > 2)
        mode = 0;
    supply_sensor_mode = mode;
    heating_update();
}

int heating_supply_sensor_mode(void)
{
    return supply_sensor_mode;
}

void heating_set_outdoor_sensor_mode(int mode)
{
    if (mode < 0 || mode > 2)
        mode = 0;
    outdoor_sensor_mode = mode;
    heating_update();
}

void heating_set_dhw_sensor_mode(int mode)
{
    if (mode < 0 || mode > 3)
        mode = 0;
    dhw_sensor_mode = mode;
    heating_update();
}

void heating_set_outdoor_sensor_fault(int on)
{
    heating_set_outdoor_sensor_mode(on ? 1 : 0);
}

void heating_set_dhw_sensor_fault(int on)
{
    heating_set_dhw_sensor_mode(on ? 1 : 0);
}

void heating_set_return_sensor_fault(int on)
{
    heating_set_return_sensor_mode(on ? 1 : 0);
}

void heating_set_return_sensor_mode(int mode)
{
    if (mode < 0 || mode > 3)
        mode = 0;
    return_sensor_mode = mode;
    heating_update();
}

int heating_return_sensor_mode(void)
{
    return return_sensor_mode;
}

void heating_set_radiator_valve_open(int open)
{
    radiator_valve_open = open ? 1 : 0;
}

void heating_set_pressure_sensor_fault(int on)
{
    heating_set_pressure_sensor_mode(on ? 1 : 0);
}

void heating_set_pressure_sensor_mode(int mode)
{
    if (mode < 0 || mode > 2)
        mode = 0;
    pressure_sensor_mode = mode;
    heating_update();
}

void heating_set_flow_switch_fault(int on)
{
    flow_switch_fault = on ? 1 : 0;
    heating_update();
}

void heating_set_supply_wire_fault(int on)
{
    supply_wire_fault = on ? 1 : 0;
    heating_update();
}

void heating_set_radiator_leak(int on)
{
    radiator_leak = on ? 1 : 0;
    heating_update();
}

void heating_set_motor_tripped(int on)
{
    motor_tripped = on ? 1 : 0;
    heating_update();
}

void heating_set_strainer_clogged(int on)
{
    strainer_clogged = on ? 1 : 0;
    heating_update();
}

void heating_set_apt_valve_closed(int apt)
{
    if (apt < 0 || apt > 12)
        apt = 0;
    apt_valve_closed = apt;
    heating_update();
}

void heating_set_apartment_leak(int on)
{
    apartment_leak = on ? 1 : 0;
    heating_update();
}

void heating_get_state(HeatingState *state)
{
    if (state == 0)
        return;
    state->pump_stopped = pump_stopped;
    state->pump_noise_fault = pump_noise_fault;
    state->pressure_fault = pressure_fault;
    state->valve_stuck = valve_stuck;
    state->supply_sensor_fault = supply_sensor_mode;
    state->return_sensor_fault = return_sensor_mode;
    state->outdoor_sensor_mode = outdoor_sensor_mode;
    state->dhw_sensor_mode = dhw_sensor_mode;
    state->radiator_valve_open = radiator_valve_open;
    state->radiator_leak = radiator_leak;
    state->pressure_sensor_fault = pressure_sensor_mode;
    state->flow_switch_fault = flow_switch_fault;
    state->supply_wire_fault = supply_wire_fault;
    state->motor_tripped = motor_tripped;
    state->strainer_clogged = strainer_clogged;
    state->apt_valve_closed = apt_valve_closed;
    state->apartment_leak = apartment_leak;
    state->apt_radiator_air = apt_radiator_air;
    state->dhw_pump_stopped = dhw_pump_stopped;
}

int heating_set_state(const HeatingState *state)
{
    if (state == 0)
        return 0;
    if (state->pump_stopped < 0 || state->pump_stopped > 1 ||
        state->pump_noise_fault < 0 || state->pump_noise_fault > 1 ||
        state->pressure_fault < 0 || state->pressure_fault > 1 ||
        state->valve_stuck < 0 || state->valve_stuck > 1 ||
        state->supply_sensor_fault < 0 || state->supply_sensor_fault > 2 ||
        state->return_sensor_fault < 0 || state->return_sensor_fault > 3 ||
        state->outdoor_sensor_mode < 0 || state->outdoor_sensor_mode > 2 ||
        state->dhw_sensor_mode < 0 || state->dhw_sensor_mode > 3 ||
        state->radiator_valve_open < 0 || state->radiator_valve_open > 1 ||
        state->radiator_leak < 0 || state->radiator_leak > 1 ||
        state->pressure_sensor_fault < 0 || state->pressure_sensor_fault > 2 ||
        state->flow_switch_fault < 0 || state->flow_switch_fault > 1 ||
        state->supply_wire_fault < 0 || state->supply_wire_fault > 1 ||
        state->motor_tripped < 0 || state->motor_tripped > 1 ||
        state->strainer_clogged < 0 || state->strainer_clogged > 1 ||
        state->apt_valve_closed < 0 || state->apt_valve_closed > 12 ||
        state->apartment_leak < 0 || state->apartment_leak > 1 ||
        state->apt_radiator_air < 0 || state->apt_radiator_air > 12 ||
        state->dhw_pump_stopped < 0 || state->dhw_pump_stopped > 1)
        return 0;
    pump_stopped = state->pump_stopped;
    pump_noise_fault = state->pump_noise_fault;
    pressure_fault = state->pressure_fault;
    valve_stuck = state->valve_stuck;
    supply_sensor_mode = state->supply_sensor_fault;
    return_sensor_mode = state->return_sensor_fault;
    outdoor_sensor_mode = state->outdoor_sensor_mode;
    dhw_sensor_mode = state->dhw_sensor_mode;
    radiator_valve_open = state->radiator_valve_open;
    radiator_leak = state->radiator_leak;
    pressure_sensor_mode = state->pressure_sensor_fault;
    flow_switch_fault = state->flow_switch_fault;
    supply_wire_fault = state->supply_wire_fault;
    motor_tripped = state->motor_tripped;
    strainer_clogged = state->strainer_clogged;
    apt_valve_closed = state->apt_valve_closed;
    apartment_leak = state->apartment_leak;
    apt_radiator_air = state->apt_radiator_air;
    dhw_pump_stopped = state->dhw_pump_stopped;
    heating_update();
    return 1;
}
