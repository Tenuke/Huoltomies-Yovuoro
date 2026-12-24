#include <stdio.h>
#include "meter_view.h"
#include "video.h"
#include "font.h"
#include "ui.h"
#include "heating.h"
#include "world.h"

/* Colors (VGA default palette). */
#define C_BLACK   0
#define C_BLUE    1
#define C_GREEN   2
#define C_RED     4
#define C_GRAY    7
#define C_DGRAY   8
#define C_LGREEN  10
#define C_YELLOW  14
#define C_WHITE   15

#define PANEL_Y   40
#define PANEL_H   404
#define PANEL_W   204
#define PANEL_X1  8
#define PANEL_X2  218
#define PANEL_X3  428

/* sin(0..90 degrees) * 1000 */
static const int sin_tab[91] = {
      0,  17,  35,  52,  70,  87, 105, 122, 139, 156, 174, 191, 208, 225, 242,
    259, 276, 292, 309, 326, 342, 358, 375, 391, 407, 423, 438, 454, 469, 485,
    500, 515, 530, 545, 559, 574, 588, 602, 616, 629, 643, 656, 669, 682, 695,
    707, 719, 731, 743, 755, 766, 777, 788, 799, 809, 819, 829, 839, 848, 857,
    866, 875, 883, 891, 899, 906, 914, 921, 927, 934, 940, 946, 951, 956, 961,
    966, 970, 974, 978, 982, 985, 988, 990, 993, 995, 996, 998, 999, 999, 1000,
    1000
};

static int sin_deg(int deg)
{
    deg %= 360;
    if (deg < 0)
        deg += 360;
    if (deg <= 90)
        return sin_tab[deg];
    if (deg <= 180)
        return sin_tab[180 - deg];
    if (deg <= 270)
        return -sin_tab[deg - 180];
    return -sin_tab[360 - deg];
}

static int cos_deg(int deg)
{
    return sin_deg(deg + 90);
}

static void text_centered(int cx, int y, const char *text,
                          unsigned char color, int scale)
{
    font_draw_text(cx - font_text_width(text, scale) / 2, y, text, color,
                   scale);
}

/* Angle for a fraction 0..1 of the 270 degree scale (starts lower left). */
static int gauge_angle(int value, int max)
{
    if (value < 0)
        value = 0;
    if (value > max)
        value = max;
    return -135 + (value * 270) / max;
}

static void gauge_point(int cx, int cy, int angle, int radius,
                        int *px, int *py)
{
    *px = cx + radius * sin_deg(angle) / 1000;
    *py = cy - radius * cos_deg(angle) / 1000;
}

/* Round dial. mode 0 = temperature scale (labels 0, 20, ... max),
   mode 1 = pressure scale in 0.1 bar (labels 0, 0.5, ... 2.0 bar).
   limit_lo/limit_hi are red marks in the same units (or -1). */
static void draw_gauge(int cx, int cy, int r, int value, int max, int mode,
                       int limit_lo, int limit_hi)
{
    int i, ticks, angle, inner, major;
    int x0, y0, x1, y1;
    int v;
    char buf[12];

    video_fill_circle(cx, cy, r, C_GRAY);
    video_draw_circle(cx, cy, r, C_DGRAY);

    /* Scale marks. */
    ticks = (mode == 0) ? 12 : 10;
    for (i = 0; i <= ticks; ++i) {
        angle = -135 + (i * 270) / ticks;
        major = (mode == 0) ? (i % 2 == 0) : (i % 5 == 0);
        inner = major ? (r - 9) : (r - 5);
        gauge_point(cx, cy, angle, inner, &x0, &y0);
        gauge_point(cx, cy, angle, r - 2, &x1, &y1);
        video_draw_line(x0, y0, x1, y1, C_BLACK);
    }

    /* A few scale numbers (small font): start, middle, end. */
    if (mode == 0) {
        for (v = 0; v <= max; v += 60) {
            angle = gauge_angle(v, max);
            gauge_point(cx, cy, angle, r - 19, &x0, &y0);
            sprintf(buf, "%d", v);
            font_draw_text(x0 - font_text_width(buf, 1) / 2, y0 - 3,
                           buf, C_BLACK, 1);
        }
    } else {
        for (v = 0; v <= max; v += 10) {
            angle = gauge_angle(v, max);
            gauge_point(cx, cy, angle, r - 21, &x0, &y0);
            if (v == 0)
                sprintf(buf, "0");
            else
                sprintf(buf, "%d.%d", v / 10, v % 10);
            font_draw_text(x0 - font_text_width(buf, 1) / 2, y0 - 3,
                           buf, C_BLACK, 1);
        }
    }

    /* Limit marks. */
    if (limit_lo >= 0) {
        angle = gauge_angle(limit_lo, max);
        gauge_point(cx, cy, angle, r - 13, &x0, &y0);
        gauge_point(cx, cy, angle, r - 2, &x1, &y1);
        video_draw_line(x0, y0, x1, y1, C_RED);
    }
    if (limit_hi >= 0) {
        angle = gauge_angle(limit_hi, max);
        gauge_point(cx, cy, angle, r - 13, &x0, &y0);
        gauge_point(cx, cy, angle, r - 2, &x1, &y1);
        video_draw_line(x0, y0, x1, y1, C_RED);
    }

    /* Needle and hub. */
    angle = gauge_angle(value, max);
    gauge_point(cx, cy, angle, r - 9, &x1, &y1);
    gauge_point(cx, cy, angle + 180, 8, &x0, &y0);
    video_draw_line(x0, y0, x1, y1, C_RED);
    video_fill_circle(cx, cy, 3, C_BLACK);
}

static void gauge_caption(int cx, int cy, int r, const char *caption,
                          const char *value)
{
    text_centered(cx, cy + r + 6, caption, C_GRAY, 1);
    text_centered(cx, cy + r + 16, value, C_YELLOW, 1);
}

static void format_bar(char *buf, int dbar)
{
    sprintf(buf, "%d.%d BAR", dbar / 10, dbar % 10);
}

static void draw_section(int x, const char *title, const char *subtitle)
{
    video_fill_rect(x, PANEL_Y, PANEL_W, PANEL_H, C_BLUE);
    video_fill_rect(x, PANEL_Y, PANEL_W, 2, C_WHITE);
    video_fill_rect(x, PANEL_Y + PANEL_H - 2, PANEL_W, 2, C_WHITE);
    video_fill_rect(x, PANEL_Y, 2, PANEL_H, C_WHITE);
    video_fill_rect(x + PANEL_W - 2, PANEL_Y, 2, PANEL_H, C_WHITE);
    font_draw_text(x + 10, PANEL_Y + 8, title, C_YELLOW, 2);
    font_draw_text(x + 10, PANEL_Y + 26, subtitle, C_GRAY, 1);
    video_fill_rect(x + 6, PANEL_Y + 38, PANEL_W - 12, 1, C_DGRAY);
}

static void draw_box(int x, int y, int w, int h, const char *title)
{
    video_fill_rect(x, y, w, h, C_BLACK);
    video_fill_rect(x, y, w, 1, C_DGRAY);
    video_fill_rect(x, y + h - 1, w, 1, C_DGRAY);
    video_fill_rect(x, y, 1, h, C_DGRAY);
    video_fill_rect(x + w - 1, y, 1, h, C_DGRAY);
    if (title[0] != 0) {
        font_draw_text(x + 8, y + 6, title, C_LGREEN, 1);
        video_fill_rect(x + 6, y + 16, w - 12, 1, C_DGRAY);
    }
}

static void draw_primary(void)
{
    int cx, cy, r;
    char buf[24];

    draw_section(PANEL_X1, "KAUKOLAMPO", "(ENSIO)");
    cx = PANEL_X1 + 36;
    cy = 132;
    r = 30;

    draw_gauge(cx, cy, r, heating_primary_supply_temp(), 120, 0, -1, -1);
    sprintf(buf, "%d C", heating_primary_supply_temp());
    gauge_caption(cx, cy, r, "TULO", buf);

    cx = PANEL_X1 + 102;
    draw_gauge(cx, cy, r, heating_primary_return_temp(), 120, 0, -1, -1);
    sprintf(buf, "%d C", heating_primary_return_temp());
    gauge_caption(cx, cy, r, "PALUU", buf);

    cx = PANEL_X1 + 168;
    draw_gauge(cx, cy, r, heating_primary_pressure_diff_dbar(), 20, 1,
               -1, -1);
    format_bar(buf, heating_primary_pressure_diff_dbar());
    gauge_caption(cx, cy, r, "PAINE-ERO", buf);

    /* Heat energy meter: power, flow, energy. */
    draw_box(PANEL_X1 + 8, 198, 188, 112, "LAMPOMITTARI");
    font_draw_text(PANEL_X1 + 16, 218, "TEHO", C_GRAY, 1);
    sprintf(buf, "%d KW", heating_energy_power_kw());
    font_draw_text(PANEL_X1 + 16, 226, buf, C_WHITE, 2);
    font_draw_text(PANEL_X1 + 16, 244, "VIRTAUS", C_GRAY, 1);
    sprintf(buf, "%d.%d M3/H", heating_primary_flow_dl_h() / 10,
            heating_primary_flow_dl_h() % 10);
    font_draw_text(PANEL_X1 + 16, 252, buf, C_WHITE, 2);
    font_draw_text(PANEL_X1 + 16, 270, "ENERGIA", C_GRAY, 1);
    sprintf(buf, "%d KWH", heating_energy_total_kwh());
    font_draw_text(PANEL_X1 + 16, 278, buf, C_WHITE, 2);

    draw_box(PANEL_X1 + 8, 320, 188, 36, "");
    text_centered(PANEL_X1 + 102, 332, "LAMMONSIIRRIN", C_LGREEN, 2);
}

static void draw_secondary(void)
{
    int cx, cy, r;
    char buf[32];

    draw_section(PANEL_X2, "LAMMITYSVERKKO", "(TOISIO)");
    cx = PANEL_X2 + 36;
    cy = 132;
    r = 30;

    draw_gauge(cx, cy, r, heating_supply_temp(), 120, 0, -1, -1);
    sprintf(buf, "%d C", heating_supply_temp());
    gauge_caption(cx, cy, r, "MENOVESI", buf);

    cx = PANEL_X2 + 102;
    draw_gauge(cx, cy, r, heating_return_temp(), 120, 0, -1, -1);
    sprintf(buf, "%d C", heating_return_temp());
    gauge_caption(cx, cy, r, "PALUUVESI", buf);

    cx = PANEL_X2 + 168;
    draw_gauge(cx, cy, r, heating_pressure_dbar(), 20, 1,
               HEATING_PRESSURE_MIN_DBAR, HEATING_PRESSURE_MAX_DBAR);
    format_bar(buf, heating_pressure_dbar());
    gauge_caption(cx, cy, r, "PAINE", buf);

    /* Control automation display: sensor layer and control outputs. */
    draw_box(PANEL_X2 + 8, 198, 188, 240, "SAATOAUTOMATIIKKA");
    sprintf(buf, "TAVOITE %d C", heating_auto_supply_target());
    font_draw_text(PANEL_X2 + 16, 224, buf, C_WHITE, 2);
    sprintf(buf, "MENOVESI %d C", heating_auto_supply_temp());
    font_draw_text(PANEL_X2 + 16, 246, buf, C_WHITE, 2);
    sprintf(buf, "PALUUVESI %d C", heating_auto_return_temp());
    font_draw_text(PANEL_X2 + 16, 268, buf, C_WHITE, 2);
    format_bar(buf, heating_auto_pressure_dbar());
    sprintf(buf, "PAINE %s", buf);
    font_draw_text(PANEL_X2 + 16, 290, buf, C_WHITE, 2);
    sprintf(buf, "VENTTIILI %d %%", heating_auto_valve_position());
    font_draw_text(PANEL_X2 + 16, 312, buf, C_WHITE, 2);
    sprintf(buf, "ULKOLAMPO %d C", heating_auto_outdoor_temp());
    font_draw_text(PANEL_X2 + 16, 334, buf, C_WHITE, 2);
    font_draw_text(PANEL_X2 + 16, 352, "PUMPPU", C_GRAY, 1);
    if (heating_auto_pump_running())
        font_draw_text(PANEL_X2 + 16, 360, "KAYNNISSA", C_WHITE, 2);
    else
        font_draw_text(PANEL_X2 + 16, 360, "SEISOO", C_WHITE, 2);
    if (heating_auto_pressure_alarm())
        font_draw_text(PANEL_X2 + 16, 386, "PAINEHALYTYS", C_YELLOW, 2);
    else
        font_draw_text(PANEL_X2 + 16, 386, "EI HALYTYKSIA", C_LGREEN, 2);
}

static void draw_dhw(void)
{
    int cx, cy, r;
    char buf[32];

    draw_section(PANEL_X3, "KAYTTOVESI", "(LAMMIN KAYTTOVESI)");
    cx = PANEL_X3 + 102;
    cy = 132;
    r = 32;

    draw_gauge(cx, cy, r, heating_dhw_temp(), 120, 0, -1, -1);
    sprintf(buf, "%d C", heating_dhw_temp());
    gauge_caption(cx, cy, r, "LAMMIN KAYTOVESI", buf);

    draw_box(PANEL_X3 + 8, 202, 188, 60, "");
    text_centered(PANEL_X3 + 102, 212, "LAMMONSIIRRIN", C_LGREEN, 2);
    text_centered(PANEL_X3 + 102, 236, "KAYTTOVESI", C_GRAY, 1);

    draw_box(PANEL_X3 + 8, 278, 188, 88, "KAYTTOVESI");
    sprintf(buf, "LAMPOTILA %d C", heating_auto_dhw_temp());
    font_draw_text(PANEL_X3 + 16, 304, buf, C_WHITE, 2);
    sprintf(buf, "TAVOITE %d C", heating_dhw_target_temp());
    font_draw_text(PANEL_X3 + 16, 328, buf, C_WHITE, 2);
}

/* Bottom line: measurement result or its hint on the left, tool and
   close hints on the right. The thermal camera shows the true pipe
   temperatures automatically. */
static void draw_footer(const char *result)
{
    const char *right;

    if (result[0] == 0 && world_has_camera())
        result = world_measure_pipes();
    if (result[0] != 0)
        font_draw_text(16, 456, result, C_YELLOW, 1);
    else if (world_has_thermometer())
        font_draw_text(16, 456, "L = MITTAA KOSKETUSMITTARILLA", C_GRAY, 1);
    if (world_has_multimeter()) {
        right = "M = YLEISMITTARI  ESC = SULJE";
        font_draw_text(VGA_WIDTH - 16 - font_text_width(right, 1),
                       456, right, C_GRAY, 1);
    } else {
        right = "ESC = SULJE";
        font_draw_text(VGA_WIDTH - 16 - font_text_width(right, 1),
                       456, right, C_GRAY, 1);
    }
}

void meter_view_draw_with_result(const char *result)
{
    video_clear(C_BLACK);
    text_centered(VGA_WIDTH / 2, 8, "LAMMONJAKOKESKUS", C_YELLOW, 2);
    draw_primary();
    draw_secondary();
    draw_dhw();
    draw_footer(result);
}

void meter_view_draw(void)
{
    meter_view_draw_with_result("");
}

void meter_view_show(void)
{
    int key;
    const char *result;

    result = "";
    for (;;) {
        meter_view_draw_with_result(result);
        key = ui_wait_key();
        if (key == KEY_ESC || key == KEY_ENTER)
            return;
        if ((key & 0xFF) == 'l' || (key & 0xFF) == 'L')
            result = world_measure_pipes();
        else if ((key & 0xFF) == 'm' || (key & 0xFF) == 'M') {
            const char *test;

            test = world_multimeter_test();
            if (test[0] != 0)
                result = test;
        }
    }
}
