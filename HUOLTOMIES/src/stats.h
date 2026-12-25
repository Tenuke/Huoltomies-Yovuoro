#ifndef STATS_H
#define STATS_H

/* Campaign statistics (0.20.0, history and stats screen 0.21.0,
   difficulty/date/nights/challenge 0.23.0). A small text file
   (HUOLTO.REC) keeps the number of completed campaigns, the best
   result, the lowest cost and the latest campaigns. The game does not
   use random numbers for fault behaviour, so the numbers are
   comparable between campaigns. Format HUOLTO-STATS 3; versions 1 and
   2 are still read. */

#define STATS_HISTORY 20
#define STATS_TEXT_MAX 16

typedef struct {
    int handled;       /* handled tasks in the campaign */
    int best_night;    /* most handled tasks in one night */
    long spent;        /* campaign cost in EUR */
    int difficulty;    /* 0..2, or -1 for an old entry without it */
    int nights;        /* nights played, 0 = unknown (old entry) */
    char date[11];     /* YYYY-MM-DD, or "" */
    char challenge[STATS_TEXT_MAX]; /* challenge code, or "" */
} StatsEntry;

typedef struct {
    int campaigns;       /* completed campaigns */
    int best_handled;    /* most handled tasks in one campaign */
    int best_night;      /* most handled tasks in one night */
    long lowest_spent;   /* smallest campaign cost in EUR */
    int count;           /* number of entries in history (0..STATS_HISTORY) */
    StatsEntry history[STATS_HISTORY]; /* newest last */
} Stats;

/* Change the statistics file name for tests. */
void stats_set_file(const char *name);

/* Read the statistics file. Returns 1 if a valid file exists, 0 if the
   file is missing or invalid (out is then filled with zeros). Reads
   both HUOLTO-STATS 1 and HUOLTO-STATS 2 files. */
int stats_load(Stats *out);

/* Add one finished campaign to the statistics file. Creates the file
   if needed. A failed write leaves the old file untouched.
   challenge is a short code ("KOYHA_YO", "PUHDAS_POYTA",
   "KOKO_KAMPANJA") or "" for a normal campaign. */
void stats_record(int handled, int best_night, long spent, int difficulty,
                  int nights, const char *challenge);

/* Date written into new entries. "" uses the DOS clock; tests set a
   fixed date ("2026-12-24"). */
void stats_set_date(const char *date);

/* Display name of a challenge code, or "" for a normal campaign. */
const char *stats_challenge_label(const char *code);

/* Full statistics screen (start menu TILASTOT). */
void stats_view_draw(void);
void stats_view_show(void);

#endif
