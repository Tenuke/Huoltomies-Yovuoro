#include <i86.h>
#include <conio.h>
#include <stdio.h>
#include <string.h>
#include "video.h"

/* VGA Mode 12h: 640 x 480, 16 colors, 4 bit planes.
   Memory is planar: 80 bytes per row per plane. */

#define VGA ((unsigned char __far *)MK_FP(0xA000, 0))
#define VGA_STRIDE (VGA_WIDTH / 8)

#define GC_INDEX 0x3CE
#define GC_DATA  0x3CF
#define SC_INDEX 0x3C4
#define SC_DATA  0x3C5

/* Shadow copies of the VGA registers. Port I/O is slow in emulators and
   on real hardware, so a register is written only when its value changes. */
static int gc_shadow[16];
static int sc_shadow[8];

static void gc_write(int index, int value)
{
    if (gc_shadow[index] == value)
        return;
    outp(GC_INDEX, index);
    outp(GC_DATA, value);
    gc_shadow[index] = value;
}

static void sc_write(int index, int value)
{
    if (sc_shadow[index] == value)
        return;
    outp(SC_INDEX, index);
    outp(SC_DATA, value);
    sc_shadow[index] = value;
}

static void reset_shadow(void)
{
    int i;

    for (i = 0; i < 16; ++i)
        gc_shadow[i] = -1;
    for (i = 0; i < 8; ++i)
        sc_shadow[i] = -1;
}

void video_set_mode(unsigned char mode)
{
    union REGS r;

    r.h.ah = 0x00;
    r.h.al = mode;
    int86(0x10, &r, &r);
    reset_shadow();
}

/* Solid fill: write mode 0 with set/reset (color) on all planes. */
static void fill_setup(unsigned char color)
{
    gc_write(0, color & 0x0F);  /* set/reset value = color */
    gc_write(1, 0x0F);          /* enable set/reset on all planes */
    gc_write(3, 0x00);          /* replace, no rotate */
    gc_write(5, 0x00);          /* write mode 0, read mode 0 */
    gc_write(6, 0x05);          /* graphics mode, A000:0000 */
    gc_write(8, 0xFF);          /* bit mask: all pixels */
    sc_write(2, 0x0F);          /* map mask: all planes */
}

static void fill_end(void)
{
    gc_write(1, 0x00);
    gc_write(8, 0xFF);
}

/* Fill whole, byte-aligned bytes with one color. */
static void fill_bytes(unsigned char __far *p, int count, unsigned char color)
{
    if (count <= 0)
        return;
    fill_setup(color);
    _fmemset(p, 0xFF, count);
    fill_end();
}

/* Write the pixels selected by mask in one byte with one color.
   Uses write mode 0 with set/reset: the color goes to the four planes
   through the set/reset register, and the bit mask (GC 8) selects the
   pixels. A read before the write loads the VGA latches with the old
   byte, so the pixels outside the mask keep their old values. The
   read goes through a volatile variable, so the compiler cannot drop
   it. This is much faster than reading and writing the four planes
   separately. */
static volatile unsigned char latch_sink;

static void write_masked_byte(unsigned char __far *p, unsigned char mask,
                              unsigned char color)
{
    latch_sink = *p;            /* load the latches with the old byte */
    gc_write(0, color & 0x0F);
    gc_write(1, 0x0F);          /* enable set/reset on all planes */
    gc_write(3, 0x00);
    gc_write(5, 0x00);          /* write mode 0, read mode 0 */
    gc_write(6, 0x05);
    sc_write(2, 0x0F);
    gc_write(8, mask);          /* bit mask: only these pixels */
    *p = 0xFF;
}

void video_clear(unsigned char color)
{
    video_fill_rect(0, 0, VGA_WIDTH, VGA_HEIGHT, color);
}

void video_fill_rect(int x, int y, int w, int h, unsigned char color)
{
    int row;
    int b0, b1;
    unsigned char m0, m1;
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

    b0 = x >> 3;
    b1 = (x + w - 1) >> 3;
    m0 = (unsigned char)(0xFF >> (x & 7));
    m1 = (unsigned char)(0xFF << (7 - ((x + w - 1) & 7)));

    p = VGA + y * VGA_STRIDE;
    if ((x & 7) == 0 && (w & 7) == 0) {
        /* Byte-aligned rectangle: one mask for all rows, no port I/O. */
        fill_setup(color);
        for (row = 0; row < h; ++row) {
            _fmemset(p + b0, 0xFF, w >> 3);
            p += VGA_STRIDE;
        }
        fill_end();
    } else if (b0 == b1) {
        for (row = 0; row < h; ++row) {
            write_masked_byte(p + b0, (unsigned char)(m0 & m1), color);
            p += VGA_STRIDE;
        }
    } else {
        for (row = 0; row < h; ++row) {
            write_masked_byte(p + b0, m0, color);
            fill_bytes(p + b0 + 1, b1 - b0 - 1, color);
            write_masked_byte(p + b1, m1, color);
            p += VGA_STRIDE;
        }
    }
}

void video_put_pixel(int x, int y, unsigned char color)
{
    if (x < 0 || x >= VGA_WIDTH || y < 0 || y >= VGA_HEIGHT)
        return;
    write_masked_byte(VGA + y * VGA_STRIDE + (x >> 3),
                      (unsigned char)(0x80 >> (x & 7)), color);
}

void video_draw_line(int x0, int y0, int x1, int y1, unsigned char color)
{
    int dx, dy, sx, sy, err, e2;

    dx = x1 - x0;
    if (dx < 0)
        dx = -dx;
    sx = (x0 < x1) ? 1 : -1;
    dy = y1 - y0;
    if (dy < 0)
        dy = -dy;
    sy = (y0 < y1) ? 1 : -1;
    dy = -dy;
    err = dx + dy;

    for (;;) {
        if (x0 >= 0 && x0 < VGA_WIDTH && y0 >= 0 && y0 < VGA_HEIGHT)
            write_masked_byte(VGA + y0 * VGA_STRIDE + (x0 >> 3),
                              (unsigned char)(0x80 >> (x0 & 7)), color);
        if (x0 == x1 && y0 == y1)
            break;
        e2 = 2 * err;
        if (e2 >= dy) {
            err += dy;
            x0 += sx;
        }
        if (e2 <= dx) {
            err += dx;
            y0 += sy;
        }
    }
}

static void circle_point(int x, int y, unsigned char color)
{
    if (x >= 0 && x < VGA_WIDTH && y >= 0 && y < VGA_HEIGHT)
        write_masked_byte(VGA + y * VGA_STRIDE + (x >> 3),
                          (unsigned char)(0x80 >> (x & 7)), color);
}

void video_draw_circle(int cx, int cy, int r, unsigned char color)
{
    int x, y, err;

    if (r < 0)
        return;
    x = r;
    y = 0;
    err = 1 - r;
    while (x >= y) {
        circle_point(cx + x, cy + y, color);
        circle_point(cx + y, cy + x, color);
        circle_point(cx - y, cy + x, color);
        circle_point(cx - x, cy + y, color);
        circle_point(cx - x, cy - y, color);
        circle_point(cx - y, cy - x, color);
        circle_point(cx + y, cy - x, color);
        circle_point(cx + x, cy - y, color);
        ++y;
        if (err < 0) {
            err += 2 * y + 1;
        } else {
            --x;
            err += 2 * (y - x) + 1;
        }
    }
}

void video_fill_circle(int cx, int cy, int r, unsigned char color)
{
    int dy, dx, rem;

    if (r < 0)
        return;
    for (dy = -r; dy <= r; ++dy) {
        rem = r * r - dy * dy;
        dx = 0;
        while ((dx + 1) * (dx + 1) <= rem)
            ++dx;
        video_fill_rect(cx - dx, cy + dy, 2 * dx + 1, 1, color);
    }
}

void video_draw_sprite(int x, int y, const unsigned char *sprite,
                       int w, int h, unsigned char transparent)
{
    int sy, bx, px, py, color, i;
    int x0, x1, bx0, bx1;
    unsigned char masks[16];
    unsigned char __far *p;

    if (w <= 0 || h <= 0)
        return;
    x0 = x;
    x1 = x + w;
    if (x0 < 0)
        x0 = 0;
    if (x1 > VGA_WIDTH)
        x1 = VGA_WIDTH;
    if (x0 >= x1)
        return;
    bx0 = x0 >> 3;
    bx1 = (x1 - 1) >> 3;

    /* Draw one byte at a time: collect which pixels of the byte
       belong to each color, then write each color with one masked
       write. write_masked_byte reads the byte first, so the colors
       already written and the transparent pixels stay untouched. */
    for (sy = 0; sy < h; ++sy) {
        py = y + sy;
        if (py < 0 || py >= VGA_HEIGHT)
            continue;
        p = VGA + py * VGA_STRIDE;
        for (bx = bx0; bx <= bx1; ++bx) {
            for (i = 0; i < 16; ++i)
                masks[i] = 0;
            for (px = bx * 8; px < bx * 8 + 8; ++px) {
                if (px < x0 || px >= x1)
                    continue;
                color = sprite[sy * w + (px - x)];
                if (color == transparent)
                    continue;
                masks[color & 0x0F] |=
                    (unsigned char)(0x80 >> (px & 7));
            }
            for (color = 0; color < 16; ++color) {
                if (masks[color] == 0)
                    continue;
                write_masked_byte(p + bx, masks[color],
                                  (unsigned char)color);
            }
        }
    }
}

/* Save and restore a byte-aligned block of the screen through the four
   VGA planes. Used to erase the player quickly: the background under
   the sprite is saved when the sprite is drawn and restored when the
   player moves, so the tiles do not need to be drawn again. */
void video_save_block(int x, int y, int w, int h, unsigned char *buf)
{
    int plane, row, i, bx0, bytes;
    unsigned char __far *p;

    if (w <= 0 || h <= 0)
        return;
    bx0 = x >> 3;
    bytes = ((x + w - 1) >> 3) - bx0 + 1;
    gc_write(0, 0x00);
    gc_write(1, 0x00);
    gc_write(3, 0x00);
    gc_write(5, 0x00);
    gc_write(6, 0x05);
    gc_write(7, 0x0F);          /* read map select: 1 for each plane */
    gc_write(8, 0xFF);
    sc_write(2, 0x0F);
    for (plane = 0; plane < 4; ++plane) {
        gc_write(4, plane);
        p = VGA + y * VGA_STRIDE + bx0;
        for (row = 0; row < h; ++row) {
            for (i = 0; i < bytes; ++i)
                buf[(plane * h + row) * bytes + i] = p[i];
            p += VGA_STRIDE;
        }
    }
    gc_write(4, 0);
}

void video_restore_block(int x, int y, int w, int h,
                         const unsigned char *buf)
{
    int plane, row, i, bx0, bytes;
    unsigned char __far *p;

    if (w <= 0 || h <= 0)
        return;
    bx0 = x >> 3;
    bytes = ((x + w - 1) >> 3) - bx0 + 1;
    gc_write(0, 0x00);
    gc_write(1, 0x00);
    gc_write(3, 0x00);
    gc_write(5, 0x00);
    gc_write(6, 0x05);
    gc_write(8, 0xFF);
    for (plane = 0; plane < 4; ++plane) {
        sc_write(2, 1 << plane);
        p = VGA + y * VGA_STRIDE + bx0;
        for (row = 0; row < h; ++row) {
            for (i = 0; i < bytes; ++i)
                p[i] = buf[(plane * h + row) * bytes + i];
            p += VGA_STRIDE;
        }
    }
    sc_write(2, 0x0F);
    gc_write(1, 0x00);
    gc_write(8, 0xFF);
}


/* Wait for the start of a vertical retrace. */
void video_wait_vsync(void)
{
    while (inp(0x3DA) & 0x08)
        ;
    while (!(inp(0x3DA) & 0x08))
        ;
}

/* Test helper: save the 640x480 framebuffer as one byte per pixel.
   Each plane row is read with one read map select. */
void video_save_raw(const char *name)
{
    FILE *f;
    unsigned char row[VGA_WIDTH];
    unsigned char pbuf[4][VGA_STRIDE];
    int y, i, plane, bit, color;
    unsigned char __far *p;

    f = fopen(name, "wb");
    if (f == 0)
        return;
    gc_write(1, 0x00);
    gc_write(3, 0x00);
    gc_write(5, 0x00);
    for (y = 0; y < VGA_HEIGHT; ++y) {
        p = VGA + y * VGA_STRIDE;
        for (plane = 0; plane < 4; ++plane) {
            gc_write(4, plane);
            for (i = 0; i < VGA_STRIDE; ++i)
                pbuf[plane][i] = p[i];
        }
        for (i = 0; i < VGA_STRIDE; ++i) {
            for (bit = 7; bit >= 0; --bit) {
                color = 0;
                for (plane = 0; plane < 4; ++plane) {
                    if (pbuf[plane][i] & (1 << bit))
                        color |= (1 << plane);
                }
                row[i * 8 + (7 - bit)] = (unsigned char)color;
            }
        }
        fwrite(row, 1, VGA_WIDTH, f);
    }
    fclose(f);
    gc_write(4, 0);
    gc_write(8, 0xFF);
}
