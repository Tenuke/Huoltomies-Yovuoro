#include <i86.h>
#include <conio.h>
#include <stdio.h>
#include <string.h>
#include "video.h"

#define VGA ((unsigned char __far *)MK_FP(0xA000, 0))

unsigned char __far *video_mem(void)
{
    return VGA;
}

void video_set_mode(unsigned char mode)
{
    union REGS r;

    r.h.ah = 0x00;
    r.h.al = mode;
    int86(0x10, &r, &r);
}

void video_clear(unsigned char color)
{
    _fmemset(VGA, color, VGA_WIDTH * VGA_HEIGHT);
}

/* Clip the rectangle once, then fill rows with fast memory writes. */
void video_fill_rect(int x, int y, int w, int h, unsigned char color)
{
    int row;
    unsigned char __far *p;

    if (w <= 0 || h <= 0)
        return;
    if (x < 0) {
        w += x;
        x = 0;
    }
    if (y < 0) {
        h += y;
        y = 0;
    }
    if (x + w > VGA_WIDTH)
        w = VGA_WIDTH - x;
    if (y + h > VGA_HEIGHT)
        h = VGA_HEIGHT - y;
    if (w <= 0 || h <= 0)
        return;
    p = VGA + y * VGA_WIDTH + x;
    for (row = 0; row < h; ++row) {
        _fmemset(p, color, w);
        p += VGA_WIDTH;
    }
}

void video_draw_sprite(int x, int y, const unsigned char *sprite,
                       int w, int h, unsigned char transparent)
{
    int sx, sy, sx0, sx1, py;
    unsigned char color;
    unsigned char __far *p;

    if (w <= 0 || h <= 0)
        return;
    sx0 = 0;
    sx1 = w;
    if (x < 0)
        sx0 = -x;
    if (x + w > VGA_WIDTH)
        sx1 = VGA_WIDTH - x;
    if (sx0 >= sx1)
        return;
    for (sy = 0; sy < h; ++sy) {
        py = y + sy;
        if (py < 0 || py >= VGA_HEIGHT)
            continue;
        p = VGA + py * VGA_WIDTH + x;
        for (sx = sx0; sx < sx1; ++sx) {
            color = sprite[sy * w + sx];
            if (color != transparent)
                p[sx] = color;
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
