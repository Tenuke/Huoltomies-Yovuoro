#ifndef STATS_H
#define STATS_H

/* Campaign statistics (0.20.0). A small text file (HUOLTO.REC) keeps
   the number of completed campaigns, the best result and the lowest
   cost. The game does not use random numbers, so the numbers are
   comparable between campaigns. */

typedef struct {
    int campaigns;       /* completed campaigns */
    int best_handled;    /* most handled tasks in one campaign */
    int best_night;      /* most handled tasks in one night */
    long lowest_spent;   /* smallest campaign cost in EUR */
} Stats;

/* Change the statistics file name for tests. */
void stats_set_file(const char *name);

/* Read the statistics file. Returns 1 if a valid file exists, 0 if the
   file is missing or invalid (out is then filled with zeros). */
int stats_load(Stats *out);

/* Add one finished campaign to the statistics file. Creates the file
   if needed. A failed write leaves the old file untouched. */
void stats_record(int handled, int best_night, long spent);

#endif
