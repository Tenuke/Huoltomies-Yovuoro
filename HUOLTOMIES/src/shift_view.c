#include <stdio.h>
#include <string.h>
#include "shift_view.h"
#include "video.h"
#include "font.h"
#include "ui.h"
#include "shift.h"
#include "audio.h"

#define C_BLACK  0
#define C_BLUE   1
#define C_RED    4
#define C_GRAY   7
#define C_DGRAY  8
#define C_LGREEN 10
#define C_LCYAN  11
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
    if (status == SHIFT_TASK_DONE || status == SHIFT_TASK_HANDED ||
        status == SHIFT_TASK_PRO)
        return C_LGREEN;
    if (status == SHIFT_TASK_ORDERED)
        return C_LCYAN;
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

/* Night number in the top left corner of full-screen views. */
static void draw_night_badge(void)
{
    char buf[12];

    shift_night_text(buf);
    font_draw_text(10, 10, buf, C_YELLOW, 2);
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
    char buf[64];
    char clk[8];

    video_clear(C_BLACK);
    text_centered(VGA_WIDTH / 2, 8, "HUOLTOKIRJA", C_YELLOW, 2);
    draw_night_badge();
    draw_clock();

    if (screen == 0) {
        ui_panel(16, 44, 608, 360, "TEHTAVAT JA KIRJAUKSET");
        for (i = 0; i < shift_active_count(); ++i) {
            row = shift_active_task(i);
            y = 76 + i * 46;
            color = (sel == i) ? C_YELLOW : C_WHITE;
            font_draw_text(28, y, ">", (sel == i) ? C_YELLOW : C_BLUE, 2);
            font_draw_text(48, y, shift_task_title(row),
                           (unsigned char)color, 2);
            urg = shift_task_urgency(row);
            font_draw_text(604 - font_text_width(shift_urgency_text(urg), 1),
                           y + 4, shift_urgency_text(urg),
                           (unsigned char)shift_urgency_color(urg), 1);
            sprintf(buf, "TILA: %s", shift_task_status_text(row));
            font_draw_text(48, y + 16, buf,
                           status_color(shift_task_status(row)), 1);
            font_draw_text(604 - font_text_width(shift_report_location(row), 1),
                           y + 16, shift_report_location(row), C_GRAY, 1);
            if (shift_task_logged(row))
                font_draw_text(60, y + 27, shift_task_log_text(row), C_GRAY, 1);
            if (shift_task_carried(row)) {
                if (shift_task_worsened(row))
                    font_draw_text(60, y + 38,
                                  "JATKUU EDELTA YOLTA, PAHENTUNUT",
                                  C_RED, 1);
                else
                    font_draw_text(60, y + 38, "JATKUU EDELTA YOLTA", C_LCYAN, 1);
            } else if (shift_order_state(row) == SHIFT_ORDER_ACTIVE) {
                if (shift_order_arrived(row)) {
                    shift_order_finish_time_text(row, clk);
                    sprintf(buf, "ASENTAJA KOHTEESSA, VALMISTUU KLO %s", clk);
                } else {
                    shift_order_arrive_time_text(row, clk);
                    sprintf(buf, "ASENTAJA TILATTU, SAAPUU KLO %s", clk);
                }
                font_draw_text(60, y + 38, buf, C_LCYAN, 1);
            } else if (shift_order_state(row) == SHIFT_ORDER_DONE) {
                sprintf(buf, "ASENTAJA KAYNYT, LASKU %d EUR",
                        shift_order_price(row));
                font_draw_text(60, y + 38, buf, C_GRAY, 1);
            }
        }
        text_centered(VGA_WIDTH / 2, 440,
                      "YLOS/ALAS = VALITSE  ENTER = KIRJAA  T = TILAA APU  ESC = SULJE",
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
            } else if ((key & 0xFF) == 't' || (key & 0xFF) == 'T') {
                order_view_show(shift_active_task(sel));
            }
        } else {
            if (key == KEY_UP || key == KEY_DOWN)
                opt = 1 - opt;
            else if (key == KEY_ENTER) {
                shift_log_task(shift_active_task(sel), opt);
                audio_paper();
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
    draw_night_badge();
    draw_clock();
    ui_panel(16, 56, 608, 320, "VIKAILMOITUS");

    font_draw_text(36, 108, shift_report_place(task), C_WHITE, 2);
    sprintf(buf, "SIIAINTI: %s", shift_report_location(task));
    font_draw_text(36, 130, buf, C_GRAY, 1);
    urg = shift_task_urgency(task);
    sprintf(buf, "KIIREELLISYYS: %s", shift_urgency_text(urg));
    font_draw_text(36, 146, buf, (unsigned char)shift_urgency_color(urg), 2);

    font_draw_text(36, 186, "ASUKAS ILMOITTAA:", C_GRAY, 1);
    for (i = 0; i < 2; ++i) {
        line = shift_report_line(task, i);
        if (line[0] != 0)
            font_draw_text(36, 206 + i * 26, line, C_WHITE, 2);
    }
    sprintf(buf, "ILMOITTAJA: %s", shift_report_tone(task));
    font_draw_text(36, 268, buf, C_LCYAN, 1);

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

void order_view_draw(int task)
{
    char buf[96];
    char clk[8];
    int state, urg;
    unsigned char price_color;

    video_clear(C_BLACK);
    text_centered(VGA_WIDTH / 2, 8, "TILAA AMMATTILAINEN", C_YELLOW, 2);
    draw_night_badge();
    draw_clock();
    ui_panel(16, 56, 608, 344, "AMMATTILAISAPU");

    font_draw_text(36, 108, shift_task_title(task), C_WHITE, 2);
    urg = shift_task_urgency(task);
    sprintf(buf, "KIIREELLISYYS: %s", shift_urgency_text(urg));
    font_draw_text(604 - font_text_width(buf, 1), 112, buf,
                   (unsigned char)shift_urgency_color(urg), 1);
    font_draw_text(36, 138, shift_pro_name(task), C_WHITE, 2);

    state = shift_order_state(task);
    if (state == SHIFT_ORDER_NONE) {
        if (shift_pro_has_good_log(task)) {
            sprintf(buf, "VIANRAJAUS KIRJATTU. HINTA %d EUR.",
                    shift_pro_price_now(task));
            price_color = C_LGREEN;
        } else {
            sprintf(buf, "EI VIANRAJAUSTA. HINTA %d EUR.",
                    shift_pro_price_now(task));
            price_color = C_YELLOW;
        }
        font_draw_text(36, 176, buf, price_color, 2);
        if (!shift_pro_has_good_log(task)) {
            sprintf(buf,
                    "SISALTAA %d EUR SELVITYSLISAN. TEE LUOVUTUSKIRJAUS ENNEN TILAUSTA.",
                    SHIFT_PRO_SEARCH_FEE);
            font_draw_text(36, 202, buf, C_GRAY, 1);
        }
        if (shift_task_worsened(task))
            font_draw_text(36, 218,
                           "VIKA PAHENTUNUT: HINNASSA +50 EUR.", C_YELLOW, 1);
    } else {
        sprintf(buf, "MAKSETTU %d EUR.", shift_order_price(task));
        font_draw_text(36, 176, buf, C_WHITE, 2);
    }

    sprintf(buf, "SAAPUU NOIN %d MIN KULUTTAESSA.", shift_pro_arrive_minutes());
    font_draw_text(36, 234, buf, C_GRAY, 1);
    sprintf(buf, "TYON KESTO NOIN %d MIN.", shift_pro_work_minutes(task));
    font_draw_text(36, 250, buf, C_GRAY, 1);
    sprintf(buf, "HUOLTOBUDJETTI %ld EUR, JALJELLA %ld EUR.",
            shift_budget_available(), shift_budget_left());
    font_draw_text(36, 266, buf, C_GRAY, 1);

    if (state == SHIFT_ORDER_ACTIVE) {
        if (shift_order_arrived(task)) {
            shift_order_finish_time_text(task, clk);
            sprintf(buf, "TILA: ASENTAJA KOHTEESSA. VALMISTUU KLO %s.", clk);
            font_draw_text(36, 310, buf, C_LCYAN, 1);
            font_draw_text(36, 342, "ASENTAJAA EI VOI ENAA PERUA.", C_GRAY, 1);
        } else {
            shift_order_arrive_time_text(task, clk);
            sprintf(buf, "TILA: TILATTU. ASENTAJA SAAPUU KLO %s.", clk);
            font_draw_text(36, 310, buf, C_LCYAN, 1);
            font_draw_text(36, 342, "C = PERU TILAUS  ESC = TAKAISIN", C_GRAY, 1);
        }
    } else if (state == SHIFT_ORDER_DONE) {
        font_draw_text(36, 310, "TILA: VALMIS. ASENTAJA ON KAYNYT.", C_LGREEN, 1);
        font_draw_text(36, 342, "ESC = TAKAISIN", C_GRAY, 1);
    } else if (!shift_order_can_order(task)) {
        font_draw_text(36, 310, "BUDJETTI EI RIITA.", C_RED, 1);
        font_draw_text(36, 342, "ESC = TAKAISIN", C_GRAY, 1);
    } else {
        font_draw_text(36, 310, "ENTER = VAHVISTA TILAUS  ESC = TAKAISIN", C_GRAY, 1);
    }
}

void order_view_show(int task)
{
    int key;

    for (;;) {
        order_view_draw(task);
        key = ui_wait_key();
        if (key == KEY_ESC)
            return;
        if (key == KEY_ENTER) {
            if (shift_order_do(task))
                audio_order();
        } else if ((key & 0xFF) == 'c' || (key & 0xFF) == 'C')
            shift_order_cancel(task);
    }
}

void pro_event_view_draw(int task)
{
    char buf[96];

    video_clear(C_BLACK);
    text_centered(VGA_WIDTH / 2, 8, "ASENTAJA KAYNYT", C_YELLOW, 2);
    draw_night_badge();
    draw_clock();
    ui_panel(16, 56, 608, 320, "AMMATTILAISAPU");

    font_draw_text(36, 108, shift_task_title(task), C_WHITE, 2);
    sprintf(buf, "%s KAYVI KOHTEESSA.", shift_pro_name(task));
    font_draw_text(36, 144, buf, C_GRAY, 1);
    font_draw_text(36, 178, shift_pro_event_line(task, 0), C_WHITE, 2);
    font_draw_text(36, 204, shift_pro_event_line(task, 1), C_WHITE, 2);

    sprintf(buf, "TYO VALMIS. TEHTAVA: %s", shift_task_status_text(task));
    font_draw_text(36, 260, buf, C_LGREEN, 1);
    sprintf(buf, "LASKU %d EUR. BUDJETTIA JALJELLA %ld EUR.",
            shift_order_price(task), shift_budget_left());
    font_draw_text(36, 284, buf, C_YELLOW, 1);
    text_centered(VGA_WIDTH / 2, 440, "ENTER = KUITTAA", C_GRAY, 1);
}

void pro_event_view_show(int task)
{
    int key;

    pro_event_view_draw(task);
    for (;;) {
        key = ui_wait_key();
        if (key == KEY_ENTER || key == KEY_ESC)
            return;
    }
}

void summary_view_draw(void)
{
    int i, y, n;
    char title[48];

    video_clear(C_BLACK);
    sprintf(title, "YOVUORON YHTEENVETO - YO %d/%d",
            shift_night(), SHIFT_NIGHTS);
    text_centered(VGA_WIDTH / 2, 8, title, C_YELLOW, 2);
    text_centered(VGA_WIDTH / 2, 30, "TYOVUORO KLO 22:00 - 06:00", C_GRAY, 1);

    ui_panel(16, 42, 608, 222, "TEHTAVAT");
    for (i = 0; i < shift_task_count(); ++i) {
        y = 78 + i * 26;
        font_draw_text(36, y, shift_task_title(i), C_WHITE, 2);
        font_draw_text(48, y + 16, shift_task_status_text(i),
                       status_color(shift_task_status(i)), 1);
    }

    ui_panel(16, 268, 608, 166, "HUOMIOT");
    n = shift_note_count();
    if (n <= 16) {
        for (i = 0; i < n; ++i) {
            y = 300 + i * 8;
            font_draw_text(36, y, shift_note_text(i), C_WHITE, 1);
        }
    } else {
        /* Many notes (e.g. consequences on night 5): two columns so
           every note stays visible. */
        int half = (n + 1) / 2;
        if (half > 16)
            half = 16;
        for (i = 0; i < n && i < 32; ++i) {
            if (i < half) {
                y = 300 + i * 8;
                font_draw_text(24, y, shift_note_text(i), C_WHITE, 1);
            } else {
                y = 300 + (i - half) * 8;
                font_draw_text(324, y, shift_note_text(i), C_WHITE, 1);
            }
        }
    }

    text_centered(VGA_WIDTH / 2, 438, shift_grade_text(), C_YELLOW, 2);
    if (shift_is_last_night())
        text_centered(VGA_WIDTH / 2, 460,
                      "ENTER = LOPPUSUMMAUS   ESC = LOPETA", C_GRAY, 2);
    else
        text_centered(VGA_WIDTH / 2, 460,
                      "ENTER = SEURAAVA YO   ESC = LOPETA", C_GRAY, 2);
}

int summary_view_show(void)
{
    int key;

    summary_view_draw();
    for (;;) {
        key = ui_wait_key();
        if (key == KEY_ENTER)
            return 1;
        if (key == KEY_ESC)
            return 0;
    }
}

void final_view_draw(void)
{
    char buf[64];
    char title[24];

    video_clear(C_BLACK);
    text_centered(VGA_WIDTH / 2, 20, "URAN YHTEENVETO", C_YELLOW, 2);
    if (shift_nights_played() == 1)
        strcpy(title, "1 YO");
    else
        sprintf(title, "%d YOTA", shift_nights_played());
    ui_panel(16, 76, 608, 310, title);
    sprintf(buf, "YOT PALVELTU: %d", shift_nights_played());
    font_draw_text(48, 128, buf, C_WHITE, 2);
    sprintf(buf, "TEHTAVIA HOIDETTU %d / %d", shift_handled_total(),
            SHIFT_CAMPAIGN_TASKS);
    font_draw_text(48, 162, buf, C_WHITE, 2);
    sprintf(buf, "PARAS YO: %d TEHTAVAA", shift_best_night_handled());
    font_draw_text(48, 196, buf, C_WHITE, 2);
    sprintf(buf, "RAHAA KAYTETTY %ld EUR", shift_spent_total());
    font_draw_text(48, 230, buf, C_WHITE, 2);
    sprintf(buf, "BUDJETTIA JALJELLA %ld EUR", shift_budget_left());
    font_draw_text(48, 264, buf, C_WHITE, 2);
    text_centered(VGA_WIDTH / 2, 318, shift_campaign_grade_text(),
                  C_LGREEN, 2);
    text_centered(VGA_WIDTH / 2, 432, "ENTER = LOPETA PELI", C_GRAY, 2);
}

void final_view_show(void)
{
    int key;

    final_view_draw();
    for (;;) {
        key = ui_wait_key();
        if (key == KEY_ENTER || key == KEY_ESC)
            return;
    }
}
