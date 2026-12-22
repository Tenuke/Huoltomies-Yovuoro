#ifndef PLAYER_H
#define PLAYER_H

#define PLAYER_SIZE 12

void player_init(int tile_col, int tile_row);
void player_move(int dx, int dy);
void player_draw(void);
int player_x(void);
int player_y(void);

#endif
