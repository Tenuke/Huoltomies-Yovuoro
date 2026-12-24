#ifndef SAVE_H
#define SAVE_H

/* Saving and loading. The save file is a small text file so it can be
   inspected and tested with plain text tools. Version 2 (0.20.0) adds
   four nights, new heating/ventilation fields, the worsened flags,
   difficulty, audio mute and the special tools. Version 1 saves
   (0.16.0-0.17.0) are still read. */

#define SAVE_SLOTS   3
#define SAVE_VERSION 2

/* Write the current game state to the current save slot. Returns 1 on
   success. On failure the old save file is left untouched and
   save_error_text() tells why. The old save is copied to a backup
   file (HUOLTO.BAK) before it is replaced. */
int save_game(void);

/* Read the save file of the current slot and take it into use. Returns
   1 on success. On any error the current game state is not changed. */
int save_load(void);

/* Is there a valid, loadable save file in the current slot? Does not
   change the game state. */
int save_valid(void);

/* Night number of the last valid save file (0 if none). */
int save_night(void);

/* Delete the save file (and its backup) of the current slot. */
void save_clear(void);

/* Save slots (0.20.0): 1 = HUOLTO.SAV, 2 = HUOLTO1.SAV, 3 = HUOLTO2.SAV. */
void save_select_slot(int slot);     /* 1..SAVE_SLOTS */
int save_current_slot(void);
int save_slot_valid(int slot);       /* does not change the current slot */
int save_slot_night(int slot);       /* 0 if none or invalid */
void save_slot_clear(int slot);

/* Test helpers. save_set_file() uses one custom file (the other slots
   are then not available). save_set_slot_base() enables the slot names
   with a custom base prefix ("HT" -> HT.SAV, HT1.SAV, HT2.SAV). */
void save_set_file(const char *name);
void save_set_slot_base(const char *prefix);

/* Short error text of the last save or load: "TALLENNUS EPAONNISTUI."
   or "TALLENNUS EI KELPAA.". Empty after a successful operation. */
const char *save_error_text(void);

#endif
