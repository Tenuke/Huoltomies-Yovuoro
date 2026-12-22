#include <i86.h>
#include "input.h"

int input_read_key(void)
{
    union REGS r;
    volatile unsigned short __far *head =
        (volatile unsigned short __far *)MK_FP(0x40, 0x1A);
    volatile unsigned short __far *tail =
        (volatile unsigned short __far *)MK_FP(0x40, 0x1C);

    if (*head == *tail)
        return 0;

    r.h.ah = 0x00;
    int86(0x16, &r, &r);
    return (int)r.x.ax;
}
