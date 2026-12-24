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
    row(123, "ENTER = TUTKI ESINE, SIIRRY OVESTA TAI TEE TOIMENPIDE");
    row(140, "M = TEHTAVAT   I = INVENTAARIO   K = HUOLTOKIRJA");
    row(157, "L = MITTAA LAMPOTILA PANEELISSA JA MITTARINAKYMASSA");
    row(174, "H = OHJEET   ESC = SULJE PANEELI TAI AVAA VALIKON");

    heading(198, "HUOLTOKIRJA");
    row(220, "K = KIRJAA TEHTAVA. T = TILAA AMMATTILAINEN, C = PERU TILAUS.");
    row(237, "LYHYT KIRJAUS 1 MIN, TARKKA LUOVUTUSKIRJAUS 3 MIN.");
    row(254, "TARKKA KIRJAUS ENNEN TILAUSTA PITAA PERUSHINNAN.");

    heading(278, "VIAN ETSINTA");
    row(300, "AUTOMAATION NAYTTO NAYTTAA ANTURIEN LUKEMAT.");
    row(317, "ANALOGISET MITTARIT JA LAMPOMITTARI NAYTTAVAT TODELLISEN TILAN.");
    row(334, "VERTAA NIITA. RISTIRIITA KERTOO ANTURI- TAI JOHDINVIIASTA.");
    row(351, "PATTERIVENTTIILIN, PUMPUN, MOOTTORINSUOJAN JA IV-SUODATTIMEN");
    row(368, "VOIT HOITAA ITSE. MUUT VIAT KORJAA AMMATTILAINEN.");
    row(385, "KAIKKI ILMOITUKSET EIVAT OLE OIKEITA. TARKISTA ENNEN TILAUSTA.");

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
