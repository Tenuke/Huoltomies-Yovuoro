#ifndef HEATING_H
#define HEATING_H

/* Heating system simulation. Kept separate from graphics.

   Three layers are kept apart:
   - true state of the system (what really happens),
   - automation sensor readings (what the control system shows),
   - player observations (read from separate meters). */

void heating_init(void);

/* True state of the system. */
int heating_pump_running(void);
int heating_pump_noise(void);        /* 0 = normal sound */
int heating_supply_temp(void);       /* C, menovesi */
int heating_return_temp(void);       /* C, paluuvesi */
int heating_pressure_dbar(void);     /* 0.1 bar, e.g. 14 = 1.4 bar */
int heating_radiator_heats(void);
int heating_radiator_valve_open(void);

/* Values shown by the automation display (sensor layer). */
int heating_auto_supply_temp(void);
int heating_auto_return_temp(void);
int heating_auto_pressure_dbar(void);

/* Player actions. Return 1 if the state changed. */
int heating_open_radiator_valve(void);

#endif
