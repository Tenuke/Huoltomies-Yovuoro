#include <stdio.h>
#include <string.h>
#include "stats.h"
#include "shift.h"

#define STATS_LINE_MAX 80

static char stats_file[64] = "HUOLTO.REC";
static char stats_tmp[64] = "HUOLTO.STX";

static void make_tmp_name(void)
{
    int i, dot, slash;

    strcpy(stats_tmp, stats_file);
    dot = -1;
    slash = -1;
    for (i = 0; stats_tmp[i] != 0; ++i) {
        if (stats_tmp[i] == '\\' || stats_tmp[i] == '/' || stats_tmp[i] == ':')
            slash = i;
        else if (stats_tmp[i] == '.')
            dot = i;
    }
    if (dot > slash)
        strcpy(stats_tmp + dot + 1, "STX");
    else
        strcat(stats_tmp, ".STX");
}

void stats_set_file(const char *name)
{
    if (name == 0 || name[0] == 0)
        return;
    strncpy(stats_file, name, sizeof(stats_file) - 1);
    stats_file[sizeof(stats_file) - 1] = 0;
    make_tmp_name();
}

static int read_line(FILE *f, char *buf, int size)
{
    int len;

    if (fgets(buf, size, f) == 0)
        return 0;
    len = (int)strlen(buf);
    if (len > 0 && buf[len - 1] == '\n')
        buf[--len] = 0;
    else if (len >= size - 1)
        return -1;
    if (len > 0 && buf[len - 1] == '\r')
        buf[--len] = 0;
    return 1;
}

int stats_load(Stats *out)
{
    FILE *f;
    char line[STATS_LINE_MAX];
    char tail;
    long campaigns, handled, night, spent;

    if (out != 0) {
        out->campaigns = 0;
        out->best_handled = 0;
        out->best_night = 0;
        out->lowest_spent = 0;
    }
    if (out == 0)
        return 0;
    f = fopen(stats_file, "rb");
    if (f == 0)
        return 0;
    if (read_line(f, line, STATS_LINE_MAX) != 1 ||
        strcmp(line, "HUOLTO-STATS 1") != 0)
        goto fail;
    if (read_line(f, line, STATS_LINE_MAX) != 1 ||
        sscanf(line, "CAMPAIGNS %ld %c", &campaigns, &tail) != 1 ||
        campaigns < 0 || campaigns > 100000L)
        goto fail;
    if (read_line(f, line, STATS_LINE_MAX) != 1 ||
        sscanf(line, "BEST_HANDLED %ld %c", &handled, &tail) != 1 ||
        handled < 0 || handled > SHIFT_CAMPAIGN_TASKS)
        goto fail;
    if (read_line(f, line, STATS_LINE_MAX) != 1 ||
        sscanf(line, "BEST_NIGHT %ld %c", &night, &tail) != 1 ||
        night < 0 || night > SHIFT_TASK_COUNT)
        goto fail;
    if (read_line(f, line, STATS_LINE_MAX) != 1 ||
        sscanf(line, "LOWEST_SPENT %ld %c", &spent, &tail) != 1 ||
        spent < 0 || spent > 1000000L)
        goto fail;
    if (read_line(f, line, STATS_LINE_MAX) != 1 ||
        strcmp(line, "END") != 0)
        goto fail;
    if (read_line(f, line, STATS_LINE_MAX) != 0)
        goto fail;
    fclose(f);
    out->campaigns = (int)campaigns;
    out->best_handled = (int)handled;
    out->best_night = (int)night;
    out->lowest_spent = spent;
    return 1;

fail:
    fclose(f);
    out->campaigns = 0;
    out->best_handled = 0;
    out->best_night = 0;
    out->lowest_spent = 0;
    return 0;
}

void stats_record(int handled, int best_night, long spent)
{
    Stats st;
    FILE *f;
    int ok;

    if (handled < 0)
        handled = 0;
    if (handled > SHIFT_CAMPAIGN_TASKS)
        handled = SHIFT_CAMPAIGN_TASKS;
    if (best_night < 0)
        best_night = 0;
    if (best_night > SHIFT_TASK_COUNT)
        best_night = SHIFT_TASK_COUNT;
    if (spent < 0)
        spent = 0;

    if (!stats_load(&st)) {
        st.campaigns = 0;
        st.best_handled = 0;
        st.best_night = 0;
        st.lowest_spent = 0;
    }
    if (st.campaigns == 0 || spent < st.lowest_spent)
        st.lowest_spent = spent;
    ++st.campaigns;
    if (handled > st.best_handled)
        st.best_handled = handled;
    if (best_night > st.best_night)
        st.best_night = best_night;

    f = fopen(stats_tmp, "wb");
    if (f == 0)
        return;
    fprintf(f, "HUOLTO-STATS 1\n");
    fprintf(f, "CAMPAIGNS %d\n", st.campaigns);
    fprintf(f, "BEST_HANDLED %d\n", st.best_handled);
    fprintf(f, "BEST_NIGHT %d\n", st.best_night);
    fprintf(f, "LOWEST_SPENT %ld\n", st.lowest_spent);
    fprintf(f, "END\n");
    ok = (ferror(f) == 0);
    if (fclose(f) != 0)
        ok = 0;
    if (!ok) {
        remove(stats_tmp);
        return;
    }
    remove(stats_file);
    if (rename(stats_tmp, stats_file) != 0)
        remove(stats_tmp);
}
