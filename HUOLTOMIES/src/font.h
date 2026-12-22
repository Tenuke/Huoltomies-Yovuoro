#ifndef FONT_H
#define FONT_H

/* 5 x 7 pixel font. Character spacing is 6 pixels. */

void font_draw_char(int x, int y, char c, unsigned char color, int scale);
void font_draw_text(int x, int y, const char *text, unsigned char color,
                    int scale);
int font_text_width(const char *text, int scale);

#endif
