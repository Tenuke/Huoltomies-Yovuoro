#include "iv.h"

/* Ventilation unit: a clogged supply filter raises the pressure
   difference over the filter. The player can change the filter in the
   ventilation machine room. */

static int filter_clogged;

void iv_init(void)
{
    filter_clogged = 0;
}

int iv_filter_clogged(void)
{
    return filter_clogged;
}

void iv_set_filter_clogged(int on)
{
    filter_clogged = on ? 1 : 0;
}

int iv_pressure_diff_pa(void)
{
    return filter_clogged ? IV_PRESSURE_CLOGGED_PA : IV_PRESSURE_OK_PA;
}

void iv_get_state(IvState *state)
{
    if (state == 0)
        return;
    state->filter_clogged = filter_clogged;
}

int iv_set_state(const IvState *state)
{
    if (state == 0)
        return 0;
    if (state->filter_clogged != 0 && state->filter_clogged != 1)
        return 0;
    filter_clogged = state->filter_clogged;
    return 1;
}
