#include <stdio.h>
#include "video.h"

int main(void)
{
    video_set_mode(0x13);   /* VGA 320 x 200 x 256 */
    video_draw_test();
    video_wait_key();
    video_set_mode(0x03);   /* Back to 80 x 25 text mode */

    printf("HUOLTO.EXE - VGA testi OK.\n");
    return 0;
}
