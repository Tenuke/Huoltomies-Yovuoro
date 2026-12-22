#include <i86.h>
#include "input.h"

int input_read_key(void)
{
    union REGS r;
    unsigned int ax;
    volatile unsigned short __far *head =
        (volatile unsigned short __far *)MK_FP(0x40, 0x1A);
    volatile unsigned short __far *tail =
        (volatile unsigned short __far *)MK_FP(0x40, 0x1C);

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
