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

/* Supply temperature sensor fault (automation sensor layer). When on,
   the sensor is stuck at 45 C and the automation acts on that value. */
int heating_supply_sensor_fault(void);

/* Outdoor temperature sensor fault (automation sensor layer). When on,
   the sensor is stuck at +10 C and the automation lowers the heating
   curve target. */
int heating_outdoor_sensor_fault(void);

/* Domestic hot water temperature sensor fault (automation sensor
   layer). When on, the sensor shows the target 58 C while the real
   water is 22 C. */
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
int heating_auto_valve_position(void); /* % */
int heating_auto_pump_running(void);   /* pumpun kayntitieto */
int heating_auto_pressure_alarm(void); /* 1 = painehalytys */

/* Player actions. Return 1 if the state changed. */
int heating_open_radiator_valve(void);

/* Restart a stopped pump. Returns 1 if the pump was stopped. */
int heating_restart_pump(void);

/* Fault settings for tests and timed faults (shift.c). */
void heating_set_pump_stopped(int on);
void heating_set_pump_noise(int on);
void heating_set_pressure_fault(int on);
void heating_set_valve_stuck(int on);
void heating_set_supply_sensor_fault(int on);
void heating_set_return_sensor_fault(int on);
int heating_return_sensor_fault(void);
void heating_set_outdoor_sensor_fault(int on);
void heating_set_dhw_sensor_fault(int on);
void heating_set_outdoor_sensor_mode(int mode);   /* 0 ok, 1 stuck +10, 2 cold -25 */
void heating_set_dhw_sensor_mode(int mode);       /* 0 ok, 1 stuck at target, 2 overheated 75 C */
void heating_set_radiator_valve_open(int open);

/* Raw state for saving and loading (0.16.0). */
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
} HeatingState;

void heating_get_state(HeatingState *state);
int heating_set_state(const HeatingState *state);

#endif
