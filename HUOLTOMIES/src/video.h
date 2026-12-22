#ifndef VIDEO_H
#define VIDEO_H

/* VGA Mode 13h: 320 x 200, 256 colors. */
#define VGA_WIDTH  320
#define VGA_HEIGHT 200

void video_set_mode(unsigned char mode);
void video_draw_test(void);
void video_wait_key(void);

#endif
