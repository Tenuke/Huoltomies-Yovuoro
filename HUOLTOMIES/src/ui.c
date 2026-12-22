#include "ui.h"
#include "video.h"
#include "font.h"

void ui_panel(int x, int y, int w, int h, const char *title)
{
    video_fill_rect(x, y, w, h, UI_BG);
    video_fill_rect(x, y, w, 1, UI_BORDER);
    video_fill_rect(x, y + h - 1, w, 1, UI_BORDER);
    video_fill_rect(x, y, 1, h, UI_BORDER);
    video_fill_rect(x + w - 1, y, 1, h, UI_BORDER);

    font_draw_text(x + 6, y + 4, title, UI_TITLE, 1);
    video_fill_rect(x + 4, y + 14, w - 8, 1, 8);
}

void ui_draw_hud(const char *text)
{
    int y = 192;

    video_fill_rect(0, y, 320, 200 - y, 1);
    video_fill_rect(0, y, 320, 1, 15);
    font_draw_text(4, y + 1, text, 15, 1);
}

void ui_text(int x, int y, const char *text, unsigned char color)
{
    font_draw_text(x, y, text, color, 1);
}

int ui_wait_key(void)
{
    int key;

    for (;;) {
        video_wait_vsync();
        key = input_read_key();
        if (key != 0)
            return key;
    }
}
