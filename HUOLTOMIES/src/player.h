#ifndef PLAYER_H
#define PLAYER_H

#define PLAYER_SIZE 24

#define DIR_UP    0
#define DIR_RIGHT 1
#define DIR_DOWN  2
#define DIR_LEFT  3

void player_init(int tile_col, int tile_row);
void player_place(int x, int y, int dir);
void player_move(int dx, int dy);
void player_set_dir(int dir);
int player_dir(void);
void player_draw(void);
void player_forget(void);
int player_x(void);
int player_y(void);

#endif
