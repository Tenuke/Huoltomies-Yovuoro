#ifndef SAVE_H
#define SAVE_H

/* Saving and loading (0.16.0). The save file is a small text file
   (HUOLTO.SAV) so it can be inspected and tested with plain text tools. */

/* Write the current game state. Returns 1 on success. On failure the
   old save file is left untouched and save_error_text() tells why. */
int save_game(void);

/* Read a save file and take it into use. Returns 1 on success. On any
   error the current game state is not changed. */
int save_load(void);

/* Is there a valid, loadable save file? Does not change the game state. */
int save_valid(void);

/* Night number of the last valid save file (0 if none). Used for the
   "JATKA PELIA (YO n/3)" menu label. */
int save_night(void);

/* Delete the save file (used when a new game starts or the night ends). */
void save_clear(void);

/* Change the save file name for tests. The temporary file name is
   derived from it by replacing the extension with TMP. */
void save_set_file(const char *name);

/* Short error text of the last save or load: "TALLENNUS EPAONNISTUI."
   or "TALLENNUS EI KELPAA.". Empty after a successful operation. */
const char *save_error_text(void);

#endif
