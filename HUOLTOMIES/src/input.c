#include <i86.h>
#include "input.h"
#include "script.h"

void input_init(void)
{
    union REGS r;

    /* INT 16h AH=03h AL=05h: set typematic delay (BH) and rate (BL).
       BH = 0 -> 250 ms delay, BL = 0 -> 30 chars/s. This makes
       held arrow keys repeat often, so movement stays steady. */
    r.h.ah = 0x03;
    r.h.al = 0x05;
    r.h.bh = 0x00;
    r.h.bl = 0x00;
    int86(0x16, &r, &r);
}

int input_read_key(void)
{
    union REGS r;
    unsigned int ax;
    volatile unsigned short __far *head =
        (volatile unsigned short __far *)MK_FP(0x40, 0x1A);
    volatile unsigned short __far *tail =
        (volatile unsigned short __far *)MK_FP(0x40, 0x1C);

    if (script_active())
        return script_read_key();
    if (*head == *tail)
        return 0;

    r.h.ah = 0x00;
    int86(0x16, &r, &r);
    ax = r.x.ax;

    /* Normalize keys that use the 0xE0 scan code prefix. */
    if ((ax & 0xFF00) == 0xE000)
        ax = (ax & 0x00FF) << 8;

    /* Some environments return only the scan code for arrow keys. */
    if (ax < 0x100) {
        if (ax == 0x48 || ax == 0x50 || ax == 0x4B || ax == 0x4D)
            ax <<= 8;
        else if (ax == 0x01)
            ax = KEY_ESC;
    }

    return (int)ax;
}

int input_shift_down(void)
{
    union REGS r;

    if (script_active())
        return script_shift_down();

    /* INT 16h AH=02h: BIOS shift flags in AL. Bits 0-1 are the
       right and left Shift keys. */
    r.h.ah = 0x02;
    int86(0x16, &r, &r);
    return (r.h.al & 0x03) ? 1 : 0;
}
