#ifndef HEATING_H
#define HEATING_H

/* Heating substation simulation (district heating). Kept separate from
   graphics.

   Three layers are kept apart:
   - true state of the system (what really happens),
   - automation sensor readings (what the control system shows),
   - player observations (read from separate meters). */

/* Building-specific pressure limits (heating network, 0.1 bar units). */
#define HEATING_PRESSURE_MIN_DBAR 10
#define HEATING_PRESSURE_MAX_DBAR 18

void heating_init(void);

/* True state: heating network (secondary side). */
int heating_pump_running(void);
int heating_pump_noise(void);        /* 0 = normal sound */
int heating_supply_temp(void);       /* C, menovesi */
int heating_return_temp(void);       /* C, paluuvesi */
int heating_pressure_dbar(void);     /* 0.1 bar, e.g. 14 = 1.4 bar */
int heating_radiator_heats(void);
int heating_radiator_valve_open(void);

/* Player observations with a contact thermometer, read from the true
   state (not from the automation sensor layer). */
int heating_radiator_temp(void);     /* C, radiator surface */
int heating_network_radiator_temp(void); /* C, other radiators */
int heating_pump_temp(void);         /* C, pump body */

/* Supply temperature sensor fault (automation sensor layer). Modes:
   0 = ok, 1 = stuck at 45 C, 2 = stuck at 60 C. The automation acts
   on the faulty value. */
int heating_supply_sensor_fault(void);
int heating_supply_sensor_mode(void);
int heating_valve_stuck(void);

/* Outdoor temperature sensor fault (automation sensor layer). When on,
   the sensor is stuck at +10 C and the automation lowers the heating
   curve target. */
int heating_outdoor_sensor_fault(void);

/* Pressure sensor fault (automation sensor layer, 0.20.0, modes 0.22.0).
   Mode 1: the automation reads 0.7 bar and alarms while the true
   pressure is normal (1.4 bar); the automation closes the valve.
   Mode 2: the true pressure is low (0.7 bar) but the automation reads
   1.4 bar and shows no alarm, so the network runs weak. */
int heating_pressure_sensor_fault(void);
int heating_pressure_sensor_mode(void);

/* Pump flow switch fault (automation sensor layer): the pump runs but
   the automation reads "pump stopped". The true state is normal. */
int heating_flow_switch_fault(void);

/* Supply sensor wiring fault: the automation reads 0 C and closes the
   valve, so the true network cools to 22 C. */
int heating_supply_wire_fault(void);

/* Return sensor wiring fault (0.22.0, return sensor mode 3): the
   automation reads 0 C and raises the supply target to the maximum,
   so the true network overheats. */
int heating_return_wire_fault(void);

/* Leaking radiator valve in apartment 12: the radiator heats and
   leaks until the valve is closed. */
int heating_radiator_leak(void);

/* Motor protection relay tripped in the electrical room: the pump
   stops and cannot be restarted from the pump panel. */
int heating_motor_tripped(void);

/* Clogged strainer in the heating network (0.21.0): the flow and the
   heat transfer drop to half. The player can clean the strainer. */
int heating_strainer_clogged(void);

/* A resident's own radiator valve is closed (0.21.0): only that
   apartment's radiator stays cold. Value is the apartment number
   (1-12) or 0 when no resident valve is closed. */
int heating_apt_valve_closed(void);
int heating_apartment_radiator_temp(int apt);

/* Water leak in apartment 4 (0.21.0): the apartment main valve leaks
   until the player closes it. */
int heating_apartment_leak(void);

/* Radiator air lock (0.23.0): value is the apartment number (1-12)
   whose radiator has air, or 0. The radiator is cold on top and warm
   below until the player bleeds it. */
int heating_apt_radiator_air(void);
void heating_set_apt_radiator_air(int apt);
int heating_bleed_radiator(int apt);     /* 1 if air was let out */

/* Domestic hot water circulation pump (0.23.0): when stopped the hot
   water cools in the pipes and residents wait for warm water. */
int heating_dhw_pump_stopped(void);
void heating_set_dhw_pump_stopped(int on);
int heating_restart_dhw_pump(void);      /* 1 if it was stopped */

/* 1 if any fault or warning on the heating side is active. Used for
   the alarm light of the automation panel (0.23.0). */
int heating_has_alarm(void);

/* Domestic hot water temperature sensor fault (automation sensor
   layer). Modes: 0 = ok, 1 = shows target 58 C (real water 22 C),
   2 = shows 22 C (real water 75 C), 3 = shows 45 C (real water
   75 C). */
int heating_dhw_sensor_fault(void);

/* True state: district heating (primary side). */
int heating_primary_supply_temp(void);      /* C, kaukolammon tulo */
int heating_primary_return_temp(void);      /* C, kaukolammon paluu */
int heating_primary_pressure_diff_dbar(void); /* 0.1 bar */
int heating_energy_power_kw(void);          /* kW */
int heating_energy_total_kwh(void);         /* kWh */
int heating_primary_flow_dl_h(void);        /* 0.1 m3/h */

/* True state: other measurements and controls. */
int heating_outdoor_temp(void);      /* C */
/* Weather change during the night (0.21.0): the outdoor temperature
   drops as the clock advances (shift.c calls this). */
void heating_set_outdoor_temp(int temp);
int heating_valve_position(void);    /* %, saatoventtiili */
int heating_dhw_temp(void);          /* C, lammas kayttovesi */
int heating_dhw_target_temp(void);   /* C, tavoitearvo */

/* Values shown by the automation display (sensor layer). */
int heating_auto_supply_temp(void);
int heating_auto_return_temp(void);
int heating_auto_pressure_dbar(void);
int heating_auto_outdoor_temp(void);
int heating_auto_supply_target(void);  /* C, saatokayran tavoite */
int heating_auto_dhw_temp(void);       /* C, kayttoveden anturilukema */
int heating_outdoor_sensor_mode(void);  /* 0 ok, 1 +10 C, 2 -25 C */
int heating_dhw_sensor_mode(void);      /* 0 ok, 1 58 C, 2 22 C, 3 45 C */
int heating_auto_valve_position(void); /* % */
int heating_auto_pump_running(void);   /* pumpun kayntitieto */
int heating_auto_pressure_alarm(void); /* 1 = painehalytys */

/* Player actions. Return 1 if the state changed. */
int heating_open_radiator_valve(void);

/* Restart a stopped pump. Returns 1 if the pump was stopped and the
   motor protection is not tripped. */
int heating_restart_pump(void);

/* Close the leaking radiator valve. Returns 1 if it was leaking. */
int heating_close_leaking_valve(void);

/* Close the apartment main valve in apartment 4. Returns 1 if there
   was a leak. */
int heating_close_apartment_valve(void);

/* Fault settings for tests and timed faults (shift.c). */
void heating_set_pump_stopped(int on);
void heating_set_pump_noise(int on);
void heating_set_pressure_fault(int on);
void heating_set_valve_stuck(int on);
void heating_set_supply_sensor_fault(int on);
void heating_set_supply_sensor_mode(int mode); /* 0 ok, 1 45 C, 2 60 C */
void heating_set_return_sensor_fault(int on);
void heating_set_return_sensor_mode(int mode); /* 0 ok, 1 45 C, 2 25 C, 3 wiring fault (0 C) */
int heating_return_sensor_fault(void);
int heating_return_sensor_mode(void);
void heating_set_outdoor_sensor_fault(int on);
void heating_set_dhw_sensor_fault(int on);
void heating_set_outdoor_sensor_mode(int mode);   /* 0 ok, 1 stuck +10, 2 cold -25 */
void heating_set_dhw_sensor_mode(int mode);       /* 0 ok, 1 stuck at target, 2 overheated 75 C, 3 shows 45 C */
void heating_set_radiator_valve_open(int open);
void heating_set_pressure_sensor_fault(int on);
void heating_set_pressure_sensor_mode(int mode); /* 0 ok, 1 false low, 2 low pressure masked */
void heating_set_flow_switch_fault(int on);
void heating_set_supply_wire_fault(int on);
void heating_set_radiator_leak(int on);
void heating_set_motor_tripped(int on);
void heating_set_strainer_clogged(int on);
void heating_set_apt_valve_closed(int apt);  /* 0 or apartment 1-12 */
void heating_set_apartment_leak(int on);

/* Raw state for saving and loading. The fields supply_sensor_fault,
   return_sensor_fault, dhw_sensor_mode and pressure_sensor_fault hold
   the sensor mode (0..2, 0..3, 0..3 and 0..2). */
typedef struct {
    int pump_stopped;
    int pump_noise_fault;
    int pressure_fault;
    int valve_stuck;
    int supply_sensor_fault;
    int return_sensor_fault;
    int outdoor_sensor_mode;
    int dhw_sensor_mode;
    int radiator_valve_open;
    int radiator_leak;
    int pressure_sensor_fault;
    int flow_switch_fault;
    int supply_wire_fault;
    int motor_tripped;
    int strainer_clogged;
    int apt_valve_closed;
    int apartment_leak;
    int apt_radiator_air;
    int dhw_pump_stopped;
} HeatingState;

void heating_get_state(HeatingState *state);
int heating_set_state(const HeatingState *state);

#endif
