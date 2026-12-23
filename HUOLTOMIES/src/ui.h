#ifndef UI_H
#define UI_H

#include "input.h"

#define UI_BG     1
#define UI_BORDER 15
#define UI_TITLE  14
#define UI_TEXT   15
#define UI_HINT   7

/* Draw a window with a title. */
void ui_panel(int x, int y, int w, int h, const char *title);

/* Draw the bottom info bar: clock on the left, hint text after it. */
void ui_draw_hud(const char *clock, const char *text);

/* Redraw only the clock digits that changed (no whole-bar clear). */
void ui_draw_hud_clock(const char *old_clock, const char *clock);

/* Centered text inside a panel area. */
void ui_text(int x, int y, const char *text, unsigned char color);

/* Wait for one key press (polls the keyboard once per frame). */
int ui_wait_key(void);

#endif
