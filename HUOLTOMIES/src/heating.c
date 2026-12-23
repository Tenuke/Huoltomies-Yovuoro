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

/* Sensor layer: values the automation reads and shows.
   Kept separate so sensor faults can be added later. */
static int auto_supply_temp;
static int auto_return_temp;
static int auto_pressure_dbar;
static int auto_outdoor_temp;
static int auto_supply_target;
static int auto_valve_position;
static int auto_pump_running;
static int auto_pressure_alarm;

#define ROOM_TEMP          22
#define PRIMARY_RETURN_OK  45
#define PRIMARY_APPROACH   5

/* Recompute all derived values from the true state. Integer math only.
   The system is modelled as one heat transfer chain:
     outdoor temp -> heating curve -> supply target -> valve position
     -> heat transfer -> temperatures, power and flow. */
static void heating_update(void)
{
    int heat_demand;
    int delta;
    int nominal_return;
    int valve_desired;
    int transfer;
    int denom;

    pump_running = pump_stopped ? 0 : 1;
    pump_noise = pump_noise_fault ? 1 : 0;

    /* Heating curve: supply target from outdoor temperature.
       Example: -5 C -> 42 C. */
    supply_target = ROOM_TEMP + ((20 - outdoor_temp) * 4) / 5;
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

    /* Heat transfer 0..100 %. No circulation or a stuck valve stops it.
       Low pressure weakens the flow and the heat transfer. */
    transfer = 100;
    if (!pump_running || valve_stuck)
        transfer = 0;
    else if (pressure_dbar < HEATING_PRESSURE_MIN_DBAR)
        transfer = 60;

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

    /* Automation reads the sensors (true values for now). */
    auto_supply_temp = supply_temp;
    auto_return_temp = return_temp;
    auto_pressure_dbar = pressure_dbar;
    auto_outdoor_temp = outdoor_temp;
    auto_supply_target = supply_target;
    auto_valve_position = valve_position;
    auto_pump_running = pump_running;
    auto_pressure_alarm =
        (auto_pressure_dbar < HEATING_PRESSURE_MIN_DBAR) ? 1 : 0;
}

void heating_init(void)
{
    /* Healthy system, except the radiator valve in apartment 12 is closed. */
    pump_stopped = 0;
    pump_noise_fault = 0;
    pressure_fault = 0;
    valve_stuck = 0;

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

int heating_pump_temp(void)
{
    return return_temp;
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
