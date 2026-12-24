#include <stdio.h>
#include <string.h>
#include "stats.h"
#include "shift.h"
#include "video.h"
#include "font.h"
#include "ui.h"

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
    long campaigns, handled, night, spent, v1, v2, v3;
    int i, version, count;

    if (out != 0) {
        memset(out, 0, sizeof(*out));
    }
    if (out == 0)
        return 0;
    f = fopen(stats_file, "rb");
    if (f == 0)
        return 0;
    if (read_line(f, line, STATS_LINE_MAX) != 1)
        goto fail;
    if (strcmp(line, "HUOLTO-STATS 1") == 0)
        version = 1;
    else if (strcmp(line, "HUOLTO-STATS 2") == 0)
        version = 2;
    else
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
    count = 0;
    if (version == 2) {
        if (read_line(f, line, STATS_LINE_MAX) != 1 ||
            sscanf(line, "HISTORY %ld %c", &v1, &tail) != 1 ||
            v1 < 0 || v1 > STATS_HISTORY)
            goto fail;
        count = (int)v1;
        for (i = 0; i < count; ++i) {
            if (read_line(f, line, STATS_LINE_MAX) != 1 ||
                sscanf(line, "CAMPAIGN %ld %ld %ld %c", &v1, &v2, &v3,
                       &tail) != 3)
                goto fail;
            if (v1 < 0 || v1 > SHIFT_CAMPAIGN_TASKS ||
                v2 < 0 || v2 > SHIFT_TASK_COUNT ||
                v3 < 0 || v3 > 1000000L)
                goto fail;
            out->history[i].handled = (int)v1;
            out->history[i].best_night = (int)v2;
            out->history[i].spent = v3;
        }
    }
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
    out->count = count;
    return 1;

fail:
    fclose(f);
    memset(out, 0, sizeof(*out));
    return 0;
}

void stats_record(int handled, int best_night, long spent)
{
    Stats st;
    FILE *f;
    int ok, i;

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
        memset(&st, 0, sizeof(st));
    }
    if (st.campaigns == 0 || spent < st.lowest_spent)
        st.lowest_spent = spent;
    ++st.campaigns;
    if (handled > st.best_handled)
        st.best_handled = handled;
    if (best_night > st.best_night)
        st.best_night = best_night;

    /* Keep the newest entries; drop the oldest when the list is full. */
    if (st.count >= STATS_HISTORY) {
        for (i = 1; i < STATS_HISTORY; ++i)
            st.history[i - 1] = st.history[i];
        st.count = STATS_HISTORY - 1;
    }
    st.history[st.count].handled = handled;
    st.history[st.count].best_night = best_night;
    st.history[st.count].spent = spent;
    ++st.count;

    f = fopen(stats_tmp, "wb");
    if (f == 0)
        return;
    fprintf(f, "HUOLTO-STATS 2\n");
    fprintf(f, "CAMPAIGNS %d\n", st.campaigns);
    fprintf(f, "BEST_HANDLED %d\n", st.best_handled);
    fprintf(f, "BEST_NIGHT %d\n", st.best_night);
    fprintf(f, "LOWEST_SPENT %ld\n", st.lowest_spent);
    fprintf(f, "HISTORY %d\n", st.count);
    for (i = 0; i < st.count; ++i)
        fprintf(f, "CAMPAIGN %d %d %ld\n", st.history[i].handled,
                st.history[i].best_night, st.history[i].spent);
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

static void stats_centered(int y, const char *text, unsigned char color,
                           int scale)
{
    font_draw_text((VGA_WIDTH - font_text_width(text, scale)) / 2, y, text,
                   color, scale);
}

void stats_view_draw(void)
{
    Stats st;
    int i, first, y;
    char buf[96];

    video_clear(0);
    stats_centered(8, "TILASTOT", 14, 2);
    ui_panel(24, 44, 592, 380, "HUOLTO-URAN TILASTOT");
    if (!stats_load(&st) || st.campaigns == 0) {
        stats_centered(130, "EI VIELA KAMPANJOITA.", 7, 2);
        stats_centered(200, "PELAA KOKO KAMPANJA YOSTA 1 YOLLE 6.", 7, 1);
        stats_centered(216, "HARJOITTELUPELEJA EI LISATA TILASTOIHIN.", 7, 1);
        stats_centered(440, "ENTER / ESC = SULJE", 7, 1);
        return;
    }
    font_draw_text(44, 82, "ENNATYKSET", 14, 1);
    sprintf(buf, "KAMPANJOITA %d   PARAS TULOS %d/%d", st.campaigns,
            st.best_handled, SHIFT_CAMPAIGN_TASKS);
    font_draw_text(44, 98, buf, 15, 1);
    sprintf(buf, "PARAS YO %d TEHTAVAA   HALVIN KAMPANJA %ld EUR",
            st.best_night, st.lowest_spent);
    font_draw_text(44, 112, buf, 15, 1);
    font_draw_text(44, 134, "VIIMEISIMMAT KAMPANJAT (UUSIN ALIMPAANA)", 14, 1);
    first = st.count - 12;
    if (first < 0)
        first = 0;
    for (i = first; i < st.count; ++i) {
        y = 150 + (i - first) * 18;
        sprintf(buf, "KAMPANJA %d:  HOIDETTU %d/%d  PARAS YO %d  KULUT %ld EUR",
                i + 1, st.history[i].handled, SHIFT_CAMPAIGN_TASKS,
                st.history[i].best_night, st.history[i].spent);
        font_draw_text(44, y, buf, 7, 1);
    }
    if (st.count > 12)
        font_draw_text(44, 150 + 12 * 18,
                       "VANHEMMAT KAMPANJAT ON SIIVOTTU TULOSTA.", 7, 1);
    stats_centered(440, "ENTER / ESC = SULJE", 7, 1);
}

void stats_view_show(void)
{
    int key;

    stats_view_draw();
    for (;;) {
        key = ui_wait_key();
        if (key == KEY_ENTER || key == KEY_ESC)
            return;
    }
}
