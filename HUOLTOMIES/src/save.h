#ifndef SAVE_H
#define SAVE_H

/* Saving and loading. The save file is a small text file so it can be
   inspected and tested with plain text tools.    Version 3 (0.21.0) adds
   the report seed and report times, the starting night for practice,
   consequences, the volume setting, IV electrical faults, the heating
   strainer, apartment valve/leak fields and up to two report popups.
   Version 4 (0.22.0) adds the faulty IV pressure difference sensor and
   the visited rooms of the floor map. Version 5 (0.23.0) adds the
   challenge, the night reports of the campaign diary, the radiator
   air lock and the domestic hot water pump (HEAT 19 fields) and the
   stairwell lamp and apartment fuse (WORLD 6 fields). Version 6
   (0.23.0) adds the colleague on call (COLLEAGUE/COL lines).
   Versions 1-5 are still read. */

#define SAVE_SLOTS   3
#define SAVE_VERSION 6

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

/* Summary of a save slot for the selection menu (0.21.0). */
typedef struct {
    int valid;
    int night;
    int difficulty;
    int elapsed_min;
    int start_night;
    int challenge;
    long budget_left;
} SaveSlotInfo;
int save_slot_info(int slot, SaveSlotInfo *info); /* 1 if valid */

/* Test helpers. save_set_file() uses one custom file (the other slots
   are then not available). save_set_slot_base() enables the slot names
   with a custom base prefix ("HT" -> HT.SAV, HT1.SAV, HT2.SAV). */
void save_set_file(const char *name);
void save_set_slot_base(const char *prefix);

/* Short error text of the last save or load: "TALLENNUS EPAONNISTUI."
   or "TALLENNUS EI KELPAA.". Empty after a successful operation. */
const char *save_error_text(void);

#endif
