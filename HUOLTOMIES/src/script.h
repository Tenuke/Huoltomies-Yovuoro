#ifndef SCRIPT_H
#define SCRIPT_H

/* Scripted input for autonomous playtesting (0.17.0). When a script is
   active, input_read_key() and input_shift_down() take their input from
   the script instead of the keyboard, so the real game loop, menus,
   panels and save/load can be driven without a human. The wall clock
   does not run in script mode: game time advances only through
   ADVANCE and through actions such as log entries and orders, so a
   slow emulator cannot open surprise popups in the middle of a script.

   Script commands (one per line, case-insensitive, '#' starts a comment):
     WAIT n            wait n frames (no key)
     KEY <key>         press a key once (ENTER, ESC, UP, DOWN, LEFT,
                       RIGHT, or a single character such as M, K, I, F,
                       L, T, C)
     HOLD <key> n      press a key on n consecutive frames
     SHIFT ON|OFF      hold/release Shift for movement (4x speed)
     ADVANCE n         advance game clock by n minutes (deterministic)
     SHOT <file>       save the VGA screen as RAW (640x480 bytes)
     DUMP <file>       write the current game state as text
     CHECK <field> <n> check a game state value; failure makes the run fail
     QUIT              finish the script and leave the game
   The result is logged to PLAY.LOG (RESULT OK / RESULT FAIL). */

int script_start(const char *path);
void script_stop(void);
int script_active(void);
int script_finished(void);
int script_passed(void);
int script_read_key(void);
int script_shift_down(void);

#endif
