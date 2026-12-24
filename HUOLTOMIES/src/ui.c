#include "ui.h"
#include "video.h"
#include "font.h"
#include "audio.h"
#include "script.h"

#define UI_HEADER_H 34

void ui_panel(int x, int y, int w, int h, const char *title)
{
    video_fill_rect(x, y, w, h, UI_BG);
    video_fill_rect(x, y, w, 2, UI_BORDER);
    video_fill_rect(x, y + h - 2, w, 2, UI_BORDER);
    video_fill_rect(x, y, 2, h, UI_BORDER);
    video_fill_rect(x + w - 2, y, 2, h, UI_BORDER);

    font_draw_text(x + 12, y + 8, title, UI_TITLE, 2);
    video_fill_rect(x + 8, y + UI_HEADER_H, w - 16, 1, 8);
}

void ui_draw_hud(const char *clock, const char *text)
{
    int y = VGA_HEIGHT - 96;

    video_fill_rect(0, y, VGA_WIDTH, 96, 1);
    video_fill_rect(0, y, VGA_WIDTH, 2, 15);
    font_draw_text(8, y + (96 - 14) / 2, clock, 14, 2);
    font_draw_text(76, y + (96 - 14) / 2, text, 15, 2);
}

void ui_draw_hud_clock(const char *old_clock, const char *clock)
{
    int y = VGA_HEIGHT - 96 + (96 - 14) / 2;
    int i, x;

    for (i = 0; clock[i] != 0 || old_clock[i] != 0; ++i) {
        if (clock[i] == old_clock[i])
            continue;
        x = 8 + i * 12;
        video_fill_rect(x, y, 12, 14, 1);
        if (clock[i] != 0)
            font_draw_char(x, y, clock[i], 14, 2);
    }
}

void ui_text(int x, int y, const char *text, unsigned char color)
{
    font_draw_text(x, y, text, color, 2);
}

int ui_wait_key(void)
{
    int key;

    for (;;) {
        video_wait_vsync();
        audio_refresh();
        if (script_active() && script_finished())
            return KEY_ESC;
        key = input_read_key();
        if (key != 0)
            return key;
    }
}
