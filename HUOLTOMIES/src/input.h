#ifndef INPUT_H
#define INPUT_H

/* BIOS key codes (AH = scancode, AL = ASCII). */
#define KEY_ESC   0x011B
#define KEY_ENTER 0x1C0D
#define KEY_UP   0x4800
#define KEY_DOWN 0x5000
#define KEY_LEFT 0x4B00
#define KEY_RIGHT 0x4D00

/* Set a short key repeat delay and a fast repeat rate (BIOS typematic). */
void input_init(void);

/* Returns one key code, or 0 if no key is waiting. */
int input_read_key(void);

/* Returns 1 while Shift (left or right) is held down. */
int input_shift_down(void);

#endif
