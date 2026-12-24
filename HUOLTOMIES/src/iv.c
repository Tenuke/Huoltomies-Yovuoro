#include "iv.h"

/* Ventilation unit: a clogged supply filter raises the pressure
   difference over the filter. A blown fuse or a broken contactor stops
   the fan. A loose pressure sensor hose makes the automation report a
   clogged filter although the filter is clean. The player can change
   the filter, replace the fuse and attach the hose in the ventilation
   machine room. */

static int filter_clogged;
static int fuse_blown;
static int contactor_broken;
static int hose_loose;
static int pressure_sensor_fault;

void iv_init(void)
{
    filter_clogged = 0;
    fuse_blown = 0;
    contactor_broken = 0;
    hose_loose = 0;
    pressure_sensor_fault = 0;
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

int iv_fuse_blown(void)
{
    return fuse_blown;
}

void iv_set_fuse_blown(int on)
{
    fuse_blown = on ? 1 : 0;
}

int iv_contactor_broken(void)
{
    return contactor_broken;
}

void iv_set_contactor_broken(int on)
{
    contactor_broken = on ? 1 : 0;
}

int iv_hose_loose(void)
{
    return hose_loose;
}

void iv_set_hose_loose(int on)
{
    hose_loose = on ? 1 : 0;
}

int iv_pressure_sensor_fault(void)
{
    return pressure_sensor_fault;
}

void iv_set_pressure_sensor_fault(int on)
{
    pressure_sensor_fault = on ? 1 : 0;
}

int iv_fan_running(void)
{
    if (fuse_blown || contactor_broken)
        return 0;
    return 1;
}

int iv_auto_pressure_diff_pa(void)
{
    if (hose_loose || pressure_sensor_fault)
        return IV_PRESSURE_CLOGGED_PA;
    return iv_pressure_diff_pa();
}

void iv_get_state(IvState *state)
{
    if (state == 0)
        return;
    state->filter_clogged = filter_clogged;
    state->fuse_blown = fuse_blown;
    state->contactor_broken = contactor_broken;
    state->hose_loose = hose_loose;
    state->pressure_sensor_fault = pressure_sensor_fault;
}

int iv_set_state(const IvState *state)
{
    if (state == 0)
        return 0;
    if ((state->filter_clogged != 0 && state->filter_clogged != 1) ||
        (state->fuse_blown != 0 && state->fuse_blown != 1) ||
        (state->contactor_broken != 0 && state->contactor_broken != 1) ||
        (state->hose_loose != 0 && state->hose_loose != 1) ||
        (state->pressure_sensor_fault != 0 &&
         state->pressure_sensor_fault != 1))
        return 0;
    filter_clogged = state->filter_clogged ? 1 : 0;
    fuse_blown = state->fuse_blown ? 1 : 0;
    contactor_broken = state->contactor_broken ? 1 : 0;
    hose_loose = state->hose_loose ? 1 : 0;
    pressure_sensor_fault = state->pressure_sensor_fault ? 1 : 0;
    return 1;
}
