#ifndef VIDEO_H
#define VIDEO_H

/* VGA Mode 12h: 640 x 480, 16 colors (planar). */
#define VGA_WIDTH  640
#define VGA_HEIGHT 480

void video_set_mode(unsigned char mode);
void video_clear(unsigned char color);
void video_fill_rect(int x, int y, int w, int h, unsigned char color);
void video_put_pixel(int x, int y, unsigned char color);
void video_draw_line(int x0, int y0, int x1, int y1, unsigned char color);
void video_draw_circle(int cx, int cy, int r, unsigned char color);
void video_fill_circle(int cx, int cy, int r, unsigned char color);
void video_draw_sprite(int x, int y, const unsigned char *sprite,
                       int w, int h, unsigned char transparent);
void video_save_block(int x, int y, int w, int h, unsigned char *buf);
void video_restore_block(int x, int y, int w, int h,
                         const unsigned char *buf);
void video_wait_vsync(void);
void video_save_raw(const char *name);

#endif
