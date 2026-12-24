#ifndef AUDIO_H
#define AUDIO_H

/* AdLib / OPL2 sound effects and pump hum. The chip is driven through
   the AdLib ports 0x388 and 0x389; no interrupts or DMA are used. */

/* Set up the OPL2 chip and silence all channels. Safe to call even if
   no AdLib card is present (the writes are then ignored). */
void audio_init(void);

/* Silence all channels and stop sound handling (end of shift / exit). */
void audio_shutdown(void);

/* Update the sounds from the game state. Call once per frame from the
   game loop and from the waiting loops of the panels. */
void audio_refresh(void);

/* Footstep while walking (rate-limited inside). */
void audio_footstep(void);

/* Door opens: short thump and latch click. */
void audio_door(void);

/* Phone report: two-tone alert (high tone, then low tone). */
void audio_alarm(void);

/* Short chime when an ordered professional has finished. */
void audio_chime(void);

/* Soft pen-and-paper sound when a log entry is written. */
void audio_paper(void);

/* Confirmation tone when a professional is ordered. */
void audio_order(void);

/* Sound mute setting (Esc menu). Kept across audio_init() so the
   setting survives a night change. */
void audio_set_muted(int on);
int audio_is_muted(void);

/* Sound volume (0.21.0, Esc menu): 0 = quiet, 1 = normal, 2 = loud.
   Also kept across audio_init() and saved with the game. */
#define AUDIO_VOL_QUIET  0
#define AUDIO_VOL_NORMAL 1
#define AUDIO_VOL_LOUD   2
#define AUDIO_VOL_COUNT  3
void audio_set_volume(int level);
int audio_volume(void);
const char *audio_volume_text(int level);

#endif
