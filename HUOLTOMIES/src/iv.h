#ifndef IV_H
#define IV_H

/* Ventilation unit (ilmanvaihtokone) state, 0.20.0. Kept separate from
   graphics like the heating model. */

#define IV_PRESSURE_OK_PA      80
#define IV_PRESSURE_CLOGGED_PA 240

void iv_init(void);

/* 1 when the supply filter is clogged. */
int iv_filter_clogged(void);
void iv_set_filter_clogged(int on);

/* Pressure difference over the filter in Pa. */
int iv_pressure_diff_pa(void);

typedef struct {
    int filter_clogged;
} IvState;

void iv_get_state(IvState *state);
int iv_set_state(const IvState *state);

#endif
