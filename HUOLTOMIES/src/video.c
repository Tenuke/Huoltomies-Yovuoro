#include <i86.h>
#include "video.h"

#define VGA ((unsigned char __far *)MK_FP(0xA000, 0))

void video_set_mode(unsigned char mode)
{
    union REGS r;

    r.h.ah = 0x00;
    r.h.al = mode;
    int86(0x10, &r, &r);
}

/* Waits for a key press, or about 3 seconds. */
void video_wait_key(void)
{
    union REGS r;
    unsigned long start, now;
    volatile unsigned long __far *ticks =
        (volatile unsigned long __far *)MK_FP(0x40, 0x6C);
    volatile unsigned short __far *head =
        (volatile unsigned short __far *)MK_FP(0x40, 0x1A);
    volatile unsigned short __far *tail =
        (volatile unsigned short __far *)MK_FP(0x40, 0x1C);

    start = *ticks;
    for (;;) {
        if (*head != *tail) {       /* Key in BIOS keyboard buffer */
            r.h.ah = 0x00;
            r.x.ax = 0x0000;
            int86(0x16, &r, &r);
            return;
        }
        now = *ticks;
        if (now - start >= 55)      /* 55 ticks = about 3 seconds */
            return;
    }
}

void video_draw_test(void)
{
    int x, y;

    /* Background */
    for (y = 0; y < VGA_HEIGHT; ++y)
        for (x = 0; x < VGA_WIDTH; ++x)
            VGA[y * VGA_WIDTH + x] = 1;

    /* 16 color bars (standard VGA palette) */
    for (y = 0; y < 90; ++y)
        for (x = 0; x < VGA_WIDTH; ++x)
            VGA[y * VGA_WIDTH + x] = (unsigned char)(x / 20);

    /* Checkerboard */
    for (y = 90; y < 130; ++y)
        for (x = 0; x < VGA_WIDTH; ++x)
            VGA[y * VGA_WIDTH + x] =
                (unsigned char)(((x / 8) + (y / 8)) & 1 ? 15 : 0);

    /* Color stripes */
    for (y = 130; y < 150; ++y)
        for (x = 0; x < VGA_WIDTH; ++x)
            VGA[y * VGA_WIDTH + x] = (unsigned char)(16 + (x / 40) * 9);

    /* White border */
    for (x = 0; x < VGA_WIDTH; ++x) {
        VGA[x] = 15;
        VGA[(VGA_HEIGHT - 1) * VGA_WIDTH + x] = 15;
    }
    for (y = 0; y < VGA_HEIGHT; ++y) {
        VGA[y * VGA_WIDTH] = 15;
        VGA[y * VGA_WIDTH + VGA_WIDTH - 1] = 15;
    }

    /* Diagonal line */
    for (y = 150; y < 195; ++y) {
        x = (y - 150) * 4;
        if (x < VGA_WIDTH)
            VGA[y * VGA_WIDTH + x] = 14;
    }
}
