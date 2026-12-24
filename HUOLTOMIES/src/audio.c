#include <conio.h>
#include "audio.h"
#include "map.h"
#include "heating.h"
#include "iv.h"

/* AdLib (YM3812 / OPL2) register access. Port 0x388 is the address
   port, 0x389 is the data port and reading 0x388 returns status. */
#define OPL_ADDR 0x388
#define OPL_DATA 0x389
#define CHANNELS 9

/* OPL2 channels used by the game. */
#define CH_STEP    0
#define CH_DOOR_LO 1
#define CH_DOOR_HI 2
#define CH_ALARM_A 3
#define CH_ALARM_B 4
#define CH_PUMP    5
#define CH_KNOCK   6
#define CH_CHIME   7
#define CH_PUMP_HI 8

#define STEP_PERIOD  15   /* frames between footsteps (~0.25 s) */
#define ALARM_DELAY  14   /* frames between the two alert tones */
#define KNOCK_PERIOD 66   /* frames between pump knocks (~1.1 s) */

static int audio_ready = 0;
static int audio_muted = 0;
static int audio_level = AUDIO_VOL_NORMAL;

/* Background sound: 0 = none, 1 = IV unit hum, 2 = wind in the yard.
   The background uses the knock channel when the noisy pump is not
   heard (the pump knock and the background never play together). */
#define AMBIENT_NONE 0
#define AMBIENT_VENT 1
#define AMBIENT_WIND 2
static int ambient_mode = AMBIENT_NONE;

/* Carrier total levels (TL) are kept low so that the sounds are clearly
   audible: TL 0 is the loudest, 63 is silent and each step is 0.75 dB. */

/* Last value written to register 0xB0+ch, so key-off keeps the pitch. */
static unsigned char ch_b0[CHANNELS];

static int step_wait = 0;
static int step_flip = 0;
static int alarm_wait = 0;
static int knock_wait = 0;
static int knock_flip = 0;
static int pump_on = 0;
static int pump_noisy = 0;

/* AdLib needs a short delay between address and data writes and between
   register writes. Reading the status port is a simple delay loop. */
static void opl_write(unsigned char reg, unsigned char value)
{
    int i;

    outp(OPL_ADDR, reg);
    for (i = 0; i < 6; ++i)
        inp(OPL_ADDR);
    outp(OPL_DATA, value);
    for (i = 0; i < 35; ++i)
        inp(OPL_ADDR);
}

/* Register offset of an operator. The 18 operators use offsets
   0x00-0x05, 0x08-0x0D and 0x10-0x15, in groups of three channels. */
static int op_offset(int ch, int carrier)
{
    return (ch / 3) * 8 + (ch % 3) + (carrier ? 3 : 0);
}

static void key_off(int ch)
{
    ch_b0[ch] &= (unsigned char)~0x20;
    opl_write(0xB0 + ch, ch_b0[ch]);
}

/* Set the pitch and key on/off for a channel. The OPL2 clock is
   3.579545 MHz / 72 = 49716 Hz: fnum = freq * 2^(20 - block) / 49716. */
static void set_freq(int ch, int freq_hz, int key_on)
{
    unsigned long fnum = 0;
    int block;
    int found = 0;

    for (block = 0; block <= 7; ++block) {
        fnum = ((unsigned long)freq_hz << (20 - block)) + 24858UL;
        fnum = fnum / 49716UL;
        if (fnum <= 1023UL) {
            found = 1;
            break;
        }
    }
    if (!found) {
        block = 7;
        fnum = 1023UL;
    }
    ch_b0[ch] = (unsigned char)(((block & 0x07) << 2) |
                                ((fnum >> 8) & 0x03));
    if (key_on)
        ch_b0[ch] |= 0x20;
    opl_write(0xA0 + ch, (unsigned char)(fnum & 0xFF));
    opl_write(0xB0 + ch, ch_b0[ch]);
}

/* Apply the volume setting to a carrier total level. Silent operators
   (TL 63) stay silent. Quiet adds 8 steps (about 6 dB), loud removes
   4 steps. */
static int adjust_tl(int tl)
{
    tl &= 0x3F;
    if (tl >= 0x3F)
        return 0x3F;
    if (audio_level == AUDIO_VOL_QUIET)
        tl += 8;
    else if (audio_level == AUDIO_VOL_LOUD)
        tl -= 4;
    if (tl < 0)
        tl = 0;
    if (tl > 0x3F)
        tl = 0x3F;
    return tl;
}

/* Program one operator: frequency multiplier, envelope type (sustain at
   SL or percussive), total level, attack/decay, sustain/release and
   waveform. TL 0 is loudest and 63 is silent; SL 0 is loudest and 15
   is 93 dB down. */
static void set_op(int ch, int carrier, int mult, int sustain,
                   int tl, int ar, int dr, int sl, int rr, int wave)
{
    int slot = op_offset(ch, carrier);
    unsigned char r20;

    r20 = (unsigned char)(mult & 0x0F);
    if (sustain)
        r20 |= 0x20;
    opl_write(0x20 + slot, r20);
    opl_write(0x40 + slot, (unsigned char)adjust_tl(tl));
    opl_write(0x60 + slot,
              (unsigned char)(((ar & 0x0F) << 4) | (dr & 0x0F)));
    opl_write(0x80 + slot,
              (unsigned char)(((sl & 0x0F) << 4) | (rr & 0x0F)));
    opl_write(0xE0 + slot, (unsigned char)(wave & 0x03));
}

/* Start a short percussive tone. The modulator is silent, so the
   carrier gives a clean tone that decays to silence by itself. */
static void one_shot(int ch, int freq, int wave, int tl, int dr)
{
    key_off(ch);
    set_op(ch, 0, 1, 0, 0x3F, 15, 0, 15, 15, 0);
    set_op(ch, 1, 1, 0, tl, 15, dr, 15, 15, wave);
    opl_write(0xC0 + ch, 0x00);
    set_freq(ch, freq, 1);
}

/* Knock of the noisy pump: a low carrier with a loud harmonic
   modulator and feedback, like a metallic clank. */
static void play_knock(int high)
{
    int ch = CH_KNOCK;

    key_off(ch);
    set_op(ch, 0, 3, 0, 0x0A, 15, 12, 15, 15, 0);
    set_op(ch, 1, 1, 0, high ? 0x0A : 0x08, 15, 11, 15, 15, 0);
    opl_write(0xC0 + ch, (unsigned char)(5 << 1));
    set_freq(ch, high ? 86 : 68, 1);
}

static void pump_hum(int on)
{
    if (on) {
        key_off(CH_PUMP);
        key_off(CH_PUMP_HI);
        /* Continuous soft hum: 64 Hz and a quiet 128 Hz harmonic. */
        set_op(CH_PUMP, 0, 1, 1, 0x3F, 15, 0, 0, 15, 0);
        set_op(CH_PUMP, 1, 1, 1, 0x0E, 6, 0, 0, 8, 0);
        opl_write(0xC0 + CH_PUMP, 0x00);
        set_freq(CH_PUMP, 64, 1);
        set_op(CH_PUMP_HI, 0, 1, 1, 0x3F, 15, 0, 0, 15, 0);
        set_op(CH_PUMP_HI, 1, 1, 1, 0x1C, 6, 0, 0, 8, 0);
        opl_write(0xC0 + CH_PUMP_HI, 0x00);
        set_freq(CH_PUMP_HI, 128, 1);
    } else {
        key_off(CH_PUMP);
        key_off(CH_PUMP_HI);
    }
}

static void set_ambient(int mode)
{
    if (mode == ambient_mode)
        return;
    ambient_mode = mode;
    key_off(CH_KNOCK);
    if (mode == AMBIENT_VENT) {
        /* Continuous low hum of the ventilation unit, 55 Hz. */
        set_op(CH_KNOCK, 0, 1, 1, 0x3F, 15, 0, 0, 15, 0);
        set_op(CH_KNOCK, 1, 1, 1, 0x24, 5, 0, 0, 8, 0);
        opl_write(0xC0 + CH_KNOCK, 0x00);
        set_freq(CH_KNOCK, 55, 1);
    } else if (mode == AMBIENT_WIND) {
        /* Soft low wind in the yard, 38 Hz. */
        set_op(CH_KNOCK, 0, 1, 1, 0x3F, 15, 0, 0, 15, 0);
        set_op(CH_KNOCK, 1, 1, 1, 0x2A, 4, 0, 0, 7, 1);
        opl_write(0xC0 + CH_KNOCK, 0x00);
        set_freq(CH_KNOCK, 38, 1);
    }
}

static void set_pump(int on, int noisy)
{
    on = on ? 1 : 0;
    noisy = (on && noisy) ? 1 : 0;
    if (on != pump_on) {
        pump_on = on;
        pump_hum(on);
    }
    if (noisy && !pump_noisy)
        knock_wait = 0;
    if (!noisy)
        knock_wait = 0;
    pump_noisy = noisy;
}

static void audio_update(void)
{
    if (step_wait > 0)
        --step_wait;
    if (alarm_wait > 0) {
        --alarm_wait;
        if (alarm_wait == 0)
            one_shot(CH_ALARM_B, 659, 0, 0x00, 9);
    }
    if (pump_on && pump_noisy && ambient_mode == AMBIENT_NONE) {
        if (knock_wait <= 0) {
            knock_flip = !knock_flip;
            play_knock(knock_flip);
            knock_wait = KNOCK_PERIOD;
        } else {
            --knock_wait;
        }
    }
}

void audio_init(void)
{
    int ch, op, slot, i;

    /* Timer and IRQ reset, as in the usual AdLib initialization. */
    opl_write(0x04, 0x60);
    opl_write(0x04, 0x80);
    opl_write(0x02, 0xFF);
    opl_write(0x03, 0xFF);
    opl_write(0x04, 0x60);
    opl_write(0x04, 0x80);
    for (i = 0; i < 6; ++i)
        (void)inp(OPL_ADDR);

    /* Enable waveform select, disable note-select and rhythm mode. */
    opl_write(0x01, 0x20);
    opl_write(0x08, 0x00);
    opl_write(0xBD, 0x00);

    /* Silence every channel and operator. */
    for (ch = 0; ch < CHANNELS; ++ch) {
        ch_b0[ch] = 0;
        opl_write(0xB0 + ch, 0x00);
    }
    for (ch = 0; ch < CHANNELS; ++ch) {
        for (op = 0; op < 2; ++op) {
            slot = op_offset(ch, op);
            opl_write(0x20 + slot, 0x00);
            opl_write(0x40 + slot, 0x3F);
            opl_write(0x60 + slot, 0xF0);
            opl_write(0x80 + slot, 0x0F);
            opl_write(0xE0 + slot, 0x00);
        }
    }

    step_wait = 0;
    step_flip = 0;
    alarm_wait = 0;
    knock_wait = 0;
    knock_flip = 0;
    pump_on = 0;
    pump_noisy = 0;
    ambient_mode = AMBIENT_NONE;
    audio_ready = 1;
}

void audio_shutdown(void)
{
    int ch;

    if (!audio_ready)
        return;
    for (ch = 0; ch < CHANNELS; ++ch) {
        key_off(ch);
        opl_write(0x40 + op_offset(ch, 0), 0x3F);
        opl_write(0x40 + op_offset(ch, 1), 0x3F);
    }
    audio_ready = 0;
    pump_on = 0;
    pump_noisy = 0;
    ambient_mode = AMBIENT_NONE;
    alarm_wait = 0;
    knock_wait = 0;
}

/* Read the pump and room state from the game: the hum and the knocking
   are heard only in the heat distribution room while the pump is
   running. In the ventilation room the unit hums (when the fan runs)
   and in the yard the wind blows softly (0.21.0). */
void audio_refresh(void)
{
    int in_heat, in_vent, running, noisy, amb;

    if (!audio_ready)
        return;
    if (audio_muted) {
        set_pump(0, 0);
        set_ambient(AMBIENT_NONE);
        alarm_wait = 0;
        knock_wait = 0;
        return;
    }
    in_heat = (map_room() == ROOM_HEAT);
    in_vent = (map_room() == ROOM_VENT);
    running = heating_pump_running();
    noisy = heating_pump_noise();
    set_pump(in_heat && running, in_heat && running && noisy);
    amb = AMBIENT_NONE;
    if (in_heat && running && noisy)
        amb = AMBIENT_NONE;
    else if (in_vent && iv_fan_running())
        amb = AMBIENT_VENT;
    else if (map_room() == ROOM_PIHA)
        amb = AMBIENT_WIND;
    set_ambient(amb);
    audio_update();
}

void audio_set_muted(int on)
{
    audio_muted = on ? 1 : 0;
    if (audio_muted && audio_ready) {
        set_pump(0, 0);
        set_ambient(AMBIENT_NONE);
        alarm_wait = 0;
        knock_wait = 0;
    }
}

void audio_set_volume(int level)
{
    int old_amb;

    if (level < 0 || level >= AUDIO_VOL_COUNT)
        return;
    audio_level = level;
    if (audio_ready) {
        /* Restart the continuous sounds with the new level. */
        old_amb = ambient_mode;
        ambient_mode = AMBIENT_NONE;
        set_ambient(old_amb);
        set_pump(0, 0);
    }
}

int audio_volume(void)
{
    return audio_level;
}

const char *audio_volume_text(int level)
{
    if (level == AUDIO_VOL_QUIET)
        return "HILJAINEN";
    if (level == AUDIO_VOL_LOUD)
        return "KOVA";
    return "NORMAALI";
}

int audio_is_muted(void)
{
    return audio_muted;
}

void audio_footstep(void)
{
    if (!audio_ready || audio_muted || step_wait > 0)
        return;
    step_flip = !step_flip;
    one_shot(CH_STEP, step_flip ? 96 : 78, 0, 0x0A, 12);
    step_wait = STEP_PERIOD;
}

void audio_door(void)
{
    if (!audio_ready || audio_muted)
        return;
    one_shot(CH_DOOR_LO, 62, 0, 0x04, 11);
    one_shot(CH_DOOR_HI, 480, 0, 0x0A, 14);
}

void audio_alarm(void)
{
    if (!audio_ready || audio_muted)
        return;
    one_shot(CH_ALARM_A, 880, 0, 0x00, 9);
    alarm_wait = ALARM_DELAY;
}

void audio_chime(void)
{
    if (!audio_ready || audio_muted)
        return;
    one_shot(CH_CHIME, 1047, 0, 0x02, 9);
}

void audio_paper(void)
{
    if (!audio_ready || audio_muted)
        return;
    one_shot(CH_CHIME, 196, 0, 0x12, 14);
}

void audio_order(void)
{
    if (!audio_ready || audio_muted)
        return;
    one_shot(CH_CHIME, 660, 0, 0x04, 10);
}
