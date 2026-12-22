#include "heating.h"

/* True state of the heating system. */
static int pump_running;
static int pump_noise;
static int supply_temp;
static int return_temp;
static int pressure_dbar;
static int radiator_valve_open;

/* Sensor layer: values the automation reads and shows.
   Kept separate so sensor faults can be added later. */
static int auto_supply_temp;
static int auto_return_temp;
static int auto_pressure_dbar;

void heating_init(void)
{
    /* Healthy system, except the radiator valve in apartment 12 is closed. */
    pump_running = 1;
    pump_noise = 0;
    supply_temp = 42;
    return_temp = 38;
    pressure_dbar = 14;
    radiator_valve_open = 0;

    auto_supply_temp = supply_temp;
    auto_return_temp = return_temp;
    auto_pressure_dbar = pressure_dbar;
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

int heating_open_radiator_valve(void)
{
    if (radiator_valve_open)
        return 0;
    radiator_valve_open = 1;
    return 1;
}
