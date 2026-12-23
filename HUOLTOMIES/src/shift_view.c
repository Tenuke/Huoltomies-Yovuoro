#include <stdio.h>
#include "shift_view.h"
#include "video.h"
#include "font.h"
#include "ui.h"
#include "shift.h"

#define C_BLACK  0
#define C_BLUE   1
#define C_RED    4
#define C_GRAY   7
#define C_DGRAY  8
#define C_LGREEN 10
#define C_YELLOW 14
#define C_WHITE  15

static void text_centered(int cx, int y, const char *text,
                          unsigned char color, int scale)
{
    font_draw_text(cx - font_text_width(text, scale) / 2, y, text, color,
                   scale);
}

static unsigned char status_color(int status)
{
    if (status == SHIFT_TASK_DONE || status == SHIFT_TASK_HANDED)
        return C_LGREEN;
    if (status == SHIFT_TASK_LOGGED)
        return C_YELLOW;
    return C_GRAY;
}

static void draw_clock(void)
{
    char clk[8];

    shift_clock_text(clk);
    font_draw_text(VGA_WIDTH - 68, 10, clk, C_YELLOW, 2);
}

static const char *option_label(int opt)
{
    if (opt == 0)
        return "LYHYT KIRJAUS, 1 MIN";
    return "TARKKA LUOVUTUSKIRJAUS, 3 MIN";
}

void log_view_draw(int screen, int task, int sel)
{
    int i, y, color, row, urg;
    char buf[48];

    video_clear(C_BLACK);
    text_centered(VGA_WIDTH / 2, 8, "HUOLTOKIRJA", C_YELLOW, 2);
    draw_clock();

    if (screen == 0) {
        ui_panel(16, 44, 608, 360, "TEHTAVAT JA KIRJAUKSET");
        for (i = 0; i < shift_active_count(); ++i) {
            row = shift_active_task(i);
            y = 92 + i * 96;
            color = (sel == i) ? C_YELLOW : C_WHITE;
            font_draw_text(28, y, ">", (sel == i) ? C_YELLOW : C_BLUE, 2);
            font_draw_text(48, y, shift_task_title(row),
                           (unsigned char)color, 2);
            urg = shift_task_urgency(row);
            font_draw_text(604 - font_text_width(shift_urgency_text(urg), 1),
                           y + 4, shift_urgency_text(urg),
                           (unsigned char)shift_urgency_color(urg), 1);
            sprintf(buf, "TILA: %s", shift_task_status_text(row));
            font_draw_text(48, y + 24, buf,
                           status_color(shift_task_status(row)), 1);
            if (shift_task_logged(row))
                font_draw_text(60, y + 40, shift_task_log_text(row), C_GRAY, 1);
        }
        text_centered(VGA_WIDTH / 2, 440,
                      "YLOS/ALAS = VALITSE  ENTER = KIRJAA  ESC = SULJE",
                      C_GRAY, 1);
    } else {
        ui_panel(16, 44, 608, 360, "KIRJAUS");
        font_draw_text(36, 96, shift_task_title(task), C_WHITE, 2);
        for (i = 0; i < shift_log_option_count(task); ++i) {
            y = 148 + i * 120;
            color = (sel == i) ? C_YELLOW : C_WHITE;
            font_draw_text(36, y, ">", (sel == i) ? C_YELLOW : C_BLUE, 2);
            font_draw_text(56, y, option_label(i), (unsigned char)color, 2);
            font_draw_text(56, y + 26, shift_log_option_text(task, i),
                           C_GRAY, 1);
        }
        if (shift_task_logged(task)) {
            sprintf(buf, "NYKYINEN: %s", shift_task_status_text(task));
            font_draw_text(36, 384, buf, status_color(shift_task_status(task)),
                           1);
        }
        text_centered(VGA_WIDTH / 2, 440,
                      "ENTER = TALLENNA  ESC = TAKAISIN", C_GRAY, 1);
    }
}

void log_view_show(void)
{
    int sel, n, task, screen, opt, key;

    sel = 0;
    screen = 0;
    opt = 0;
    for (;;) {
        n = shift_active_count();
        if (n <= 0)
            return;
        if (sel >= n)
            sel = n - 1;
        task = shift_active_task(sel);
        log_view_draw(screen, task, screen == 0 ? sel : opt);
        key = ui_wait_key();
        if (key == KEY_ESC) {
            if (screen == 1) {
                screen = 0;
                continue;
            }
            return;
        }
        if (screen == 0) {
            if (key == KEY_UP)
                sel = (sel + n - 1) % n;
            else if (key == KEY_DOWN)
                sel = (sel + 1) % n;
            else if (key == KEY_ENTER) {
                screen = 1;
                opt = 0;
            }
        } else {
            if (key == KEY_UP || key == KEY_DOWN)
                opt = 1 - opt;
            else if (key == KEY_ENTER) {
                shift_log_task(shift_active_task(sel), opt);
                screen = 0;
                if (shift_is_over())
                    return;
            }
        }
    }
}

void report_view_draw(int task)
{
    char buf[80];
    int urg, i;
    const char *line;

    video_clear(C_BLACK);
    text_centered(VGA_WIDTH / 2, 8, "PUHELINILMOITUS", C_YELLOW, 2);
    draw_clock();
    ui_panel(16, 56, 608, 320, "VIKAILMOITUS");

    font_draw_text(36, 108, shift_report_place(task), C_WHITE, 2);
    urg = shift_task_urgency(task);
    sprintf(buf, "KIIREELLISYYS: %s", shift_urgency_text(urg));
    font_draw_text(36, 140, buf, (unsigned char)shift_urgency_color(urg), 2);

    font_draw_text(36, 186, "ASUKAS ILMOITTAA:", C_GRAY, 1);
    for (i = 0; i < 2; ++i) {
        line = shift_report_line(task, i);
        if (line[0] != 0)
            font_draw_text(36, 206 + i * 26, line, C_WHITE, 2);
    }

    sprintf(buf, "TEHTAVA: %s", shift_task_title(task));
    font_draw_text(36, 300, buf, C_GRAY, 1);
    text_centered(VGA_WIDTH / 2, 440, "ENTER = KUITTAA ILMOITUS", C_GRAY, 1);
}

void report_view_show(int task)
{
    int key;

    report_view_draw(task);
    for (;;) {
        key = ui_wait_key();
        if (key == KEY_ENTER || key == KEY_ESC)
            return;
    }
}

void summary_view_draw(void)
{
    int i, y, n;

    video_clear(C_BLACK);
    text_centered(VGA_WIDTH / 2, 8, "YOVUORON YHTEENVETO", C_YELLOW, 2);
    text_centered(VGA_WIDTH / 2, 30, "TYOVUORO KLO 22:00 - 06:00", C_GRAY, 1);

    ui_panel(16, 48, 608, 164, "TEHTAVAT");
    for (i = 0; i < shift_task_count(); ++i) {
        y = 94 + i * 38;
        font_draw_text(36, y, shift_task_title(i), C_WHITE, 2);
        font_draw_text(48, y + 19, shift_task_status_text(i),
                       status_color(shift_task_status(i)), 1);
    }

    ui_panel(16, 218, 608, 168, "HUOMIOT");
    n = shift_note_count();
    for (i = 0; i < n && i < 8; ++i) {
        y = 262 + i * 14;
        font_draw_text(36, y, shift_note_text(i), C_WHITE, 1);
    }

    text_centered(VGA_WIDTH / 2, 400, shift_grade_text(), C_YELLOW, 2);
    text_centered(VGA_WIDTH / 2, 444, "ENTER = LOPETA VUORO", C_GRAY, 2);
}

void summary_view_show(void)
{
    int key;

    summary_view_draw();
    for (;;) {
        key = ui_wait_key();
        if (key == KEY_ENTER || key == KEY_ESC)
            return;
    }
}
