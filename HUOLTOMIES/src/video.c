#include <i86.h>
#include <conio.h>
#include <stdio.h>
#include "video.h"

#define VGA ((unsigned char __far *)MK_FP(0xA000, 0))

void video_set_mode(unsigned char mode)
{
    union REGS r;

    r.h.ah = 0x00;
    r.h.al = mode;
    int86(0x10, &r, &r);
}

void video_clear(unsigned char color)
{
    int i;

    for (i = 0; i < VGA_WIDTH * VGA_HEIGHT; ++i)
        VGA[i] = color;
}

void video_fill_rect(int x, int y, int w, int h, unsigned char color)
{
    int tx, ty, px, py;

    for (ty = 0; ty < h; ++ty) {
        py = y + ty;
        if (py < 0 || py >= VGA_HEIGHT)
            continue;
        for (tx = 0; tx < w; ++tx) {
            px = x + tx;
            if (px < 0 || px >= VGA_WIDTH)
                continue;
            VGA[py * VGA_WIDTH + px] = color;
        }
    }
}

void video_draw_sprite(int x, int y, const unsigned char *sprite,
                       int w, int h, unsigned char transparent)
{
    int sx, sy, px, py;
    unsigned char color;

    for (sy = 0; sy < h; ++sy) {
        py = y + sy;
        if (py < 0 || py >= VGA_HEIGHT)
            continue;
        for (sx = 0; sx < w; ++sx) {
            color = sprite[sy * w + sx];
            if (color == transparent)
                continue;
            px = x + sx;
            if (px < 0 || px >= VGA_WIDTH)
                continue;
            VGA[py * VGA_WIDTH + px] = color;
        }
    }
}

/* Wait for the start of a vertical retrace. */
void video_wait_vsync(void)
{
    while (inp(0x3DA) & 0x08)
        ;
    while (!(inp(0x3DA) & 0x08))
        ;
}

/* Test helper: save the 320x200 framebuffer as raw bytes. */
void video_save_raw(const char *name)
{
    FILE *f;
    unsigned char row[VGA_WIDTH];
    int x, y;

    f = fopen(name, "wb");
    if (f == 0)
        return;
    for (y = 0; y < VGA_HEIGHT; ++y) {
        for (x = 0; x < VGA_WIDTH; ++x)
            row[x] = VGA[y * VGA_WIDTH + x];
        fwrite(row, 1, VGA_WIDTH, f);
    }
    fclose(f);
}
