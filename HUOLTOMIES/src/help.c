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
    row(157, "L = MITTAA LAMPOTILA   M = YLEISMITTARI PANEELISSA");

    heading(186, "HUOLTOKIRJA");
    row(208, "K = KIRJAA TEHTAVA. T = TILAA AMMATTILAINEN, C = PERU TILAUS.");
    row(225, "LYHYT KIRJAUS 1 MIN, TARKKA LUOVUTUSKIRJAUS 3 MIN.");
    row(242, "TARKKA KIRJAUS ENNEN TILAUSTA PITAA PERUSHINNAN.");
    row(259, "VALITON VAARA: KIRJAUS EI RIITA. KORJAA TAI TILAA APU.");

    heading(288, "VIAN ETSINTA");
    row(310, "AUTOMAATIO NAYTTAA ANTURIEN LUKEMAT, MITTARIT TODELLISEN TILAN.");
    row(327, "VERTAA NIITA. KAIKKI ILMOITUKSET EIVAT OLE OIKEITA.");
    row(344, "ITSE: PATTERI, PUMPPU, SUOJA, SUODATIN, SULAKE, LETKU, SIHTI");
    row(361, "JA ASUNNON PAANEVENTTIILI. MUUT VIAT KORJAA AMMATTILAINEN.");
    row(378, "ILMOITUSAIAT VAIHTELEVAT. PAKKANEN KIRISTYY YON AIKANA.");
    row(395, "HOITAMATON VAKAVA VIKA AIHEUTTAA LISAKULUN.");
    row(412, "KARTTA (P) NAYTTAA KAYDYT HUONEET, PORTAAT JA TEHTAVAT.");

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
