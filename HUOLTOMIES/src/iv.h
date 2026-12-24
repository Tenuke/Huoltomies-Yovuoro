#ifndef IV_H
#define IV_H

/* Ventilation unit (ilmanvaihtokone) state, 0.20.0, electrical and
   sensor faults 0.21.0. Kept separate from graphics like the heating
   model. */

#define IV_PRESSURE_OK_PA      80
#define IV_PRESSURE_CLOGGED_PA 240

void iv_init(void);

/* 1 when the supply filter is clogged. */
int iv_filter_clogged(void);
void iv_set_filter_clogged(int on);

/* True pressure difference over the filter in Pa. */
int iv_pressure_diff_pa(void);

/* Electrical faults of the ventilation unit: a blown fuse and a
   broken contactor stop the fan. The hose of the pressure difference
   sensor can be loose: the automation then shows 240 Pa although the
   filter is clean. */
int iv_fuse_blown(void);
void iv_set_fuse_blown(int on);
int iv_contactor_broken(void);
void iv_set_contactor_broken(int on);
int iv_hose_loose(void);
void iv_set_hose_loose(int on);
int iv_fan_running(void);                  /* 0 when fuse/contactor fault */

/* Pressure difference shown by the automation (240 Pa when the sensor
   hose is loose, even if the filter is clean). */
int iv_auto_pressure_diff_pa(void);

typedef struct {
    int filter_clogged;
    int fuse_blown;
    int contactor_broken;
    int hose_loose;
} IvState;

void iv_get_state(IvState *state);
int iv_set_state(const IvState *state);

#endif
