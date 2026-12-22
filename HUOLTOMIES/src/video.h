#ifndef VIDEO_H
#define VIDEO_H

/* VGA Mode 13h: 320 x 200, 256 colors. */
#define VGA_WIDTH  320
#define VGA_HEIGHT 200

void video_set_mode(unsigned char mode);
void video_clear(unsigned char color);
void video_fill_rect(int x, int y, int w, int h, unsigned char color);
void video_draw_sprite(int x, int y, const unsigned char *sprite,
                       int w, int h, unsigned char transparent);
void video_wait_vsync(void);
void video_save_raw(const char *name);

/* Direct access to the framebuffer for fast drawing (font). */
unsigned char __far *video_mem(void);

#endif
