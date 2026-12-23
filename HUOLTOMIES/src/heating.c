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
static int supply_sensor_fault;
static int outdoor_sensor_fault;
static int dhw_sensor_fault;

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
#define SUPPLY_SENSOR_STUCK 45  /* C shown by the faulty supply sensor */
#define OUTDOOR_SENSOR_STUCK 10 /* C shown by the faulty outdoor sensor */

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
static void update_sensors(void)
{
    auto_supply_temp = supply_sensor_fault ? SUPPLY_SENSOR_STUCK
                                           : supply_temp;
    auto_return_temp = return_temp;
    auto_pressure_dbar = pressure_dbar;
    auto_outdoor_temp = outdoor_sensor_fault ? OUTDOOR_SENSOR_STUCK
                                             : outdoor_temp;
    auto_supply_target = supply_target;
    auto_valve_position = valve_position;
    auto_pump_running = pump_running;
    auto_pressure_alarm =
        (auto_pressure_dbar < HEATING_PRESSURE_MIN_DBAR) ? 1 : 0;
    auto_dhw_temp = dhw_sensor_fault ? dhw_target_temp : dhw_temp;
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

    pump_running = pump_stopped ? 0 : 1;
    pump_noise = pump_noise_fault ? 1 : 0;

    /* True domestic hot water. With a faulty sensor the automation sees
       the target and keeps the hot water valve closed, so the real water
       cools to room temperature. */
    dhw_temp = dhw_sensor_fault ? ROOM_TEMP : dhw_target_temp;

    /* Heating curve: supply target from the outdoor temperature the
       automation measures. Example: -5 C -> 42 C; a faulty sensor stuck
       at +10 C lowers the target to 30 C. */
    auto_outdoor_temp = outdoor_sensor_fault ? OUTDOOR_SENSOR_STUCK
                                             : outdoor_temp;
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
        error = supply_target - auto_supply_temp;
        valve_desired = VALVE_BASE + VALVE_GAIN * error;
        if (valve_desired < 0)
            valve_desired = 0;
        if (valve_desired > 100)
            valve_desired = 100;
        valve_position = valve_desired;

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
    supply_sensor_fault = 0;
    outdoor_sensor_fault = 0;
    dhw_sensor_fault = 0;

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
    return supply_sensor_fault;
}

int heating_outdoor_sensor_fault(void)
{
    return outdoor_sensor_fault;
}

int heating_dhw_sensor_fault(void)
{
    return dhw_sensor_fault;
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
    if (!pump_stopped)
        return 0;
    pump_stopped = 0;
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
    pressure_dbar = pressure_fault ? 7 : 14;
    heating_update();
}

void heating_set_valve_stuck(int on)
{
    valve_stuck = on ? 1 : 0;
    heating_update();
}

void heating_set_supply_sensor_fault(int on)
{
    supply_sensor_fault = on ? 1 : 0;
    heating_update();
}

void heating_set_outdoor_sensor_fault(int on)
{
    outdoor_sensor_fault = on ? 1 : 0;
    heating_update();
}

void heating_set_dhw_sensor_fault(int on)
{
    dhw_sensor_fault = on ? 1 : 0;
    heating_update();
}
