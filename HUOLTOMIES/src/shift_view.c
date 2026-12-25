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

/* Result of the last A (colleague) key press in the task list. */
static char log_msg[80] = "";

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
            if (shift_colleague_state(row) == SHIFT_COL_ACTIVE) {
                shift_colleague_finish_text(row, clk);
                sprintf(buf, "TYOKAVERI TULOSSA, VALMISTUU KLO %s", clk);
                font_draw_text(60, y + 38, buf, C_LCYAN, 1);
            } else if (shift_colleague_state(row) == SHIFT_COL_DONE) {
                sprintf(buf, "TYOKAVERI HOITI, LASKU %d EUR",
                        shift_colleague_price(row));
                font_draw_text(60, y + 38, buf, C_GRAY, 1);
            } else if (shift_task_carried(row)) {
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
        if (log_msg[0] != 0)
            text_centered(VGA_WIDTH / 2, 420, log_msg, C_YELLOW, 1);
        text_centered(VGA_WIDTH / 2, 440,
                      "YLOS/ALAS = VALITSE  ENTER = KIRJAA  T = TILAA APU  A = TYOKAVERI  ESC = SULJE",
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
    char clk[8];

    sel = 0;
    screen = 0;
    opt = 0;
    log_msg[0] = 0;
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
                log_msg[0] = 0;
                continue;
            }
            return;
        }
        if (screen == 0) {
            if (key == KEY_UP) {
                sel = (sel + n - 1) % n;
                log_msg[0] = 0;
            } else if (key == KEY_DOWN) {
                sel = (sel + 1) % n;
                log_msg[0] = 0;
            } else if (key == KEY_ENTER) {
                screen = 1;
                opt = 0;
                log_msg[0] = 0;
            } else if ((key & 0xFF) == 't' || (key & 0xFF) == 'T') {
                task = shift_active_task(sel);
                order_view_show(task);
                if (shift_colleague_state(task) == SHIFT_COL_ACTIVE) {
                    shift_colleague_finish_text(task, clk);
                    sprintf(log_msg, "TYOKAVERI SOITETTU. VALMISTUU KLO %s.",
                            clk);
                } else if (shift_order_state(task) == SHIFT_ORDER_ACTIVE) {
                    shift_order_finish_time_text(task, clk);
                    sprintf(log_msg, "ASENTAJA TILATTU. VALMISTUU KLO %s.",
                            clk);
                } else {
                    log_msg[0] = 0;
                }
            } else if ((key & 0xFF) == 'a' || (key & 0xFF) == 'A') {
                task = shift_active_task(sel);
                if (shift_colleague_do(task)) {
                    shift_colleague_finish_text(task, clk);
                    sprintf(log_msg, "TYOKAVERI SOITETTU. VALMISTUU KLO %s.",
                            clk);
                    audio_order();
                } else {
                    sprintf(log_msg, "%s", shift_colleague_deny_text(task));
                }
            }
        } else {
            if (key == KEY_UP || key == KEY_DOWN)
                opt = 1 - opt;
            else if (key == KEY_ENTER) {
                shift_log_task(shift_active_task(sel), opt);
                audio_paper();
                screen = 0;
                log_msg[0] = 0;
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

void col_event_view_draw(int task)
{
    char buf[96];

    video_clear(C_BLACK);
    text_centered(VGA_WIDTH / 2, 8, "TYOKAVERI KAYNYT", C_YELLOW, 2);
    draw_night_badge();
    draw_clock();
    ui_panel(16, 56, 608, 320, "TYOKAVERI APUNA");

    font_draw_text(36, 108, shift_task_title(task), C_WHITE, 2);
    font_draw_text(36, 144, "TYOKAVERI KAYVI KOHTEESSA.", C_GRAY, 1);
    font_draw_text(36, 178, shift_pro_event_line(task, 0), C_WHITE, 2);
    font_draw_text(36, 204, shift_pro_event_line(task, 1), C_WHITE, 2);

    sprintf(buf, "TYO VALMIS. TEHTAVA: %s", shift_task_status_text(task));
    font_draw_text(36, 260, buf, C_LGREEN, 1);
    sprintf(buf, "LASKU %d EUR. BUDJETTIA JALJELLA %ld EUR.",
            shift_colleague_price(task), shift_budget_left());
    font_draw_text(36, 284, buf, C_YELLOW, 1);
    text_centered(VGA_WIDTH / 2, 440, "ENTER = KUITTAA", C_GRAY, 1);
}

void col_event_view_show(int task)
{
    int key;

    col_event_view_draw(task);
    for (;;) {
        key = ui_wait_key();
        if (key == KEY_ENTER || key == KEY_ESC)
            return;
    }
}

/* Campaign diary (0.23.0): one short report of every finished night. */
void diary_view_draw(void)
{
    int i, n, y;
    const NightReport *r;
    char buf[96];
    char title[64];

    video_clear(C_BLACK);
    text_centered(VGA_WIDTH / 2, 8, "PAIVAKIRJA", C_YELLOW, 2);
    if (shift_challenge() != SHIFT_CH_NONE) {
        sprintf(title, "HAASTE: %s",
                shift_challenge_name(shift_challenge()));
        text_centered(VGA_WIDTH / 2, 28, title, C_LCYAN, 1);
    }
    ui_panel(16, 44, 608, 352, "KAMPANJAN PAIVAKIRJA");
    n = shift_report_count();
    if (n == 0) {
        text_centered(VGA_WIDTH / 2, 170, "EI VIELTA YOITA.", C_GRAY, 2);
        text_centered(VGA_WIDTH / 2, 204,
                      "PAIVAKIRJA TAYTTYY JOKAISEN YON JALKEEN.", C_GRAY, 1);
        text_centered(VGA_WIDTH / 2, 230,
                      "RAPORTIT SAILYVAT TALLENNUKSESSA.", C_GRAY, 1);
    } else {
        for (i = 0; i < n && i < SHIFT_NIGHTS; ++i) {
            r = shift_night_report(i);
            if (r == 0)
                continue;
            y = 92 + i * 42;
            sprintf(buf, "YO %d   %d/%d TEHTAVAA   KULUT %ld EUR",
                    r->night, r->handled, r->tasks, r->spent);
            font_draw_text(36, y, buf, C_YELLOW, 2);
            sprintf(buf, "ARVOSANA: %s.  %s", shift_report_grade_text(r),
                    shift_report_note_text(r));
            font_draw_text(36, y + 17, buf, C_GRAY, 1);
        }
    }
    sprintf(buf, "ASUKKAAT: %s   TALON KUNTO: %s",
            shift_campaign_satisfaction_text(),
            shift_campaign_condition_text());
    text_centered(VGA_WIDTH / 2, 414, buf, C_WHITE, 1);
    text_centered(VGA_WIDTH / 2, 440, "ENTER / ESC = SULJE", C_GRAY, 1);
}

void diary_view_show(void)
{
    int key;

    diary_view_draw();
    for (;;) {
        key = ui_wait_key();
        if (key == KEY_ENTER || key == KEY_ESC)
            return;
    }
}

void summary_view_draw(void)
{
    int i, y, n;
    char buf[96];
    char title[48];

    video_clear(C_BLACK);
    sprintf(title, "YOVUORON YHTEENVETO - YO %d", shift_night());
    text_centered(VGA_WIDTH / 2, 2, title, C_YELLOW, 2);
    if (shift_challenge() != SHIFT_CH_NONE)
        sprintf(buf, "TYOVUORO KLO 22:00 - 06:00   HAASTE: %s",
                shift_challenge_name(shift_challenge()));
    else
        strcpy(buf, "TYOVUORO KLO 22:00 - 06:00");
    text_centered(VGA_WIDTH / 2, 20, buf, C_GRAY, 1);

    ui_panel(12, 32, 300, 214, "TEHTAVAT");
    for (i = 0; i < shift_task_count(); ++i) {
        y = 74 + i * 24;
        font_draw_text(22, y, shift_task_title(i), C_WHITE, 1);
        font_draw_text(34, y + 10, shift_task_status_text(i),
                       status_color(shift_task_status(i)), 1);
    }

    ui_panel(320, 32, 308, 214, "AAMUN KUULUMISET");
    n = shift_feedback_count();
    for (i = 0; i < n; ++i) {
        y = 74 + i * 28;
        font_draw_text(332, y, shift_feedback_speaker(i), C_YELLOW, 1);
        font_draw_text(332, y + 9, shift_feedback_line(i, 0), C_WHITE, 1);
        font_draw_text(332, y + 18, shift_feedback_line(i, 1), C_WHITE, 1);
    }

    ui_panel(12, 252, 616, 164, "HUOMIOT");
    n = shift_note_count();
    if (n <= 15) {
        for (i = 0; i < n; ++i) {
            y = 292 + i * 8;
            font_draw_text(24, y, shift_note_text(i), C_WHITE, 1);
        }
    } else {
        /* Many notes (e.g. consequences): two columns so every note
           stays visible. */
        int half = (n + 1) / 2;
        if (half > 15)
            half = 15;
        for (i = 0; i < n && i < 30; ++i) {
            if (i < half) {
                y = 292 + i * 8;
                font_draw_text(24, y, shift_note_text(i), C_WHITE, 1);
            } else {
                y = 292 + (i - half) * 8;
                font_draw_text(320, y, shift_note_text(i), C_WHITE, 1);
            }
        }
    }

    sprintf(buf, "ASUKKAAT: %s   TALON KUNTO: %s",
            shift_satisfaction_text(), shift_condition_text());
    text_centered(VGA_WIDTH / 2, 420, buf, C_LCYAN, 1);
    text_centered(VGA_WIDTH / 2, 432, shift_grade_text(), C_YELLOW, 2);
    if (shift_is_last_night())
        text_centered(VGA_WIDTH / 2, 458,
                      "ENTER = LOPPUSUMMAUS   ESC = LOPETA", C_GRAY, 2);
    else
        text_centered(VGA_WIDTH / 2, 458,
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
    char buf[96];
    char title[24];
    int i, n, y, pass;
    const NightReport *r;

    video_clear(C_BLACK);
    text_centered(VGA_WIDTH / 2, 8, "URAN YHTEENVETO", C_YELLOW, 2);
    if (shift_nights_played() == 1)
        strcpy(title, "1 YO");
    else
        sprintf(title, "%d YOTA", shift_nights_played());
    ui_panel(16, 40, 608, 350, title);
    sprintf(buf, "YOT PALVELTU: %d", shift_nights_played());
    font_draw_text(36, 86, buf, C_WHITE, 2);
    sprintf(buf, "TEHTAVIA HOIDETTU %d / %d", shift_handled_total(),
            shift_campaign_tasks());
    font_draw_text(36, 114, buf, C_WHITE, 2);
    sprintf(buf, "PARAS YO: %d TEHTAVAA", shift_best_night_handled());
    font_draw_text(36, 142, buf, C_WHITE, 2);
    sprintf(buf, "RAHAA KAYTETTY %ld EUR", shift_spent_total());
    font_draw_text(36, 170, buf, C_WHITE, 2);
    sprintf(buf, "BUDJETTIA JALJELLA %ld EUR", shift_budget_left());
    font_draw_text(36, 198, buf, C_WHITE, 2);
    font_draw_text(36, 228, "KAMPANJAN PAIVAKIRJA", C_YELLOW, 1);
    n = shift_report_count();
    for (i = 0; i < n && i < SHIFT_NIGHTS; ++i) {
        r = shift_night_report(i);
        if (r == 0)
            continue;
        y = 242 + i * 11;
        sprintf(buf, "YO %d: %d/%d TEHTAVAA, %ld EUR, %s", r->night,
                r->handled, r->tasks, r->spent,
                shift_report_grade_text(r));
        font_draw_text(48, y, buf, C_GRAY, 1);
    }
    sprintf(buf, "ASUKKAAT: %s   TALON KUNTO: %s",
            shift_campaign_satisfaction_text(),
            shift_campaign_condition_text());
    text_centered(VGA_WIDTH / 2, 326, buf, C_LCYAN, 1);
    text_centered(VGA_WIDTH / 2, 344, shift_campaign_grade_text(),
                  C_LGREEN, 2);
    pass = shift_challenge_passed();
    if (pass >= 0) {
        if (pass)
            sprintf(buf, "HAASTE: %s - ONNISTUI!",
                    shift_challenge_name(shift_challenge()));
        else
            sprintf(buf, "HAASTE: %s - EI ONNISTUNUT.",
                    shift_challenge_name(shift_challenge()));
        text_centered(VGA_WIDTH / 2, 402, buf, pass ? C_LGREEN : C_RED, 2);
        text_centered(VGA_WIDTH / 2, 422, shift_challenge_goal_text(),
                      C_GRAY, 1);
    }
    text_centered(VGA_WIDTH / 2, 456, "ENTER = LOPETA PELI", C_GRAY, 2);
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
