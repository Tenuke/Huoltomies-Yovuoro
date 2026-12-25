#include "help.h"
#include "video.h"
#include "font.h"
#include "ui.h"

#define C_BLACK 0
#define C_GRAY  7
#define C_YELLOW 14
#define C_WHITE 15

static void text_centered(int y, const char *text, unsigned char color,
                          int scale)
{
    font_draw_text((VGA_WIDTH - font_text_width(text, scale)) / 2, y, text,
                   color, scale);
}

static void heading(int y, const char *text)
{
    font_draw_text(36, y, text, C_YELLOW, 2);
}

static void row(int y, const char *text)
{
    font_draw_text(48, y, text, C_WHITE, 1);
}

void help_view_draw(void)
{
    video_clear(C_BLACK);
    text_centered(8, "OHJEET", C_YELLOW, 2);
    ui_panel(16, 40, 608, 396, "PIKAOHJE");

    heading(84, "NAPPAIMET");
    row(106, "NUOLET = LIIKU   SHIFT + NUOLI = 4X   F = NOPEA AIKA X8");
    row(123, "ENTER = TUTKI, OVI TAI TOIMENPIDE   H = OHJEET   ESC = VALIKKO");
    row(140, "M = TEHTAVAT   I = INVENTAARIO   K = HUOLTOKIRJA   P = KARTTA");
    row(157, "J = PAIVAKIRJA   L = MITTAA LAMPOTILA   M = YLEISMITTARI");

    heading(186, "HUOLTOKIRJA");
    row(208, "K = KIRJAA TEHTAVA. T = TILAA AMMATTILAINEN, C = PERU TILAUS.");
    row(225, "A = SOITA TYOKAVERI APUUN (90 EUR, YKSINKERTAISET VIAT).");
    row(242, "LYHYT KIRJAUS 1 MIN, TARKKA LUOVUTUSKIRJAUS 3 MIN.");
    row(259, "TARKKA KIRJAUS ENNEN TILAUSTA PITAA PERUSHINNAN.");
    row(276, "VALITON VAARA: KIRJAUS EI RIITA. KORJAA TAI TILAA APU.");

    heading(304, "VIAN ETSINTA");
    row(326, "AUTOMAATIO NAYTTAA ANTURIEN LUKEMAT, MITTARIT TODELLISEN TILAN.");
    row(343, "VERTAA NIITA. KAIKKI ILMOITUKSET EIVAT OLE OIKEITA.");
    row(360, "ITSE: PATTERI, ILMAUS, PUMPPU, SUOJA, SUODATIN, SULAKE, LETKU,");
    row(377, "SIHTI, PAANEVENTTIILI, PORRASVALO JA SULAKEKESKUS.");
    row(394, "ILMOITUSAIAT VAIHTELEVAT. PAKKANEN KIRISTYY YON AIKANA.");
    row(411, "HOITAMATON VAKAVA VIKA AIHEUTTAA LISAKULUN. VIALLA ON JALKI.");

    text_centered(446, "ENTER / ESC = SULJE", C_GRAY, 1);
}

void help_view_show(void)
{
    int key;

    help_view_draw();
    for (;;) {
        key = ui_wait_key();
        if (key == KEY_ENTER || key == KEY_ESC)
            return;
    }
}
