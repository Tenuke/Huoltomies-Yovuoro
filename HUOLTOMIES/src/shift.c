#include <stdio.h>
#include <string.h>
#include <time.h>
#include "shift.h"
#include "heating.h"
#include "iv.h"
#include "world.h"
#include "map.h"

/* Shift: 22:00 -> 06:00. One real second is one game minute (8 min real). */
#define SHIFT_START_MIN  (22 * 60)
#define SHIFT_END_MIN    (SHIFT_ELAPSED_MAX + 1) /* 22:00 -> 06:00 */
#define PUMP_STOP_MIN    240      /* noisy pump stops at 02:00 */
#define PUMP_RESTART_MIN 120      /* time to the next stop after a restart */
#define NO_MORE_STOP     30000    /* fits in 16-bit int */
#define SHIFT_DEF_NONE   (-1)     /* empty task slot */
#define SHIFT_SEED_MAX   1000000UL

typedef struct {
    const char *title;
    int report_min;
    int urgency;
    const char *place;
    const char *tone;         /* resident type label shown in the report */
    const char *line[2];
    const char *pro_name;
    int base_price;
    int work_min;
    const char *event[2];
    const char *log[2];
} DefectDef;

/* Fault type definitions 0-27. Names are added to the title by the
   slot number (e.g. "1. ..."). Types 0-5 are night 1's faults; 6-13
   are the new faults U1-U8 on nights 2 and 3; 14-20 are night 4's
   faults (0.20.0): leaking radiator valve, pressure sensor fault, pump
   flow switch fault, supply sensor wiring fault, a false alarm, a
   clogged ventilation filter and a tripped motor protection relay.
   Types 21-27 are night 5's faults (0.21.0): IV unit fuse, IV unit
   contactor, heating strainer, IV pressure sensor hose, apartment
   water leak, resident's own closed radiator valve and a neighbour's
   report with a call back. Types 28-30 are night 6's sensor and
   wiring faults (0.22.0): return sensor wiring fault, faulty IV
   pressure difference sensor and a pressure transmitter that hides
   low network pressure. Types 31-35 are night 7's everyday small
   maintenance jobs (0.23.0): radiator air lock, burnt stairwell lamp,
   stopped domestic hot water circulation pump, blown apartment fuse
   and a talkative resident's complaint about the colour of the
   cellar light. */
static const DefectDef defects[SHIFT_DEF_COUNT] = {
    {
        "PATTERI ON KYLMA (ASUNTO 12)", 0, SHIFT_URG_NORMAL, "ASUNTO 12",
        "TEKNINEN",
        { "OLOHUONEEN PATTERI ON KYLMA.", "MUUT HUONEET OVAT LAMPIA." },
        "LVI-ASENTAJA", 150, 60,
        { "PATTERIVENTTIILI AVATTU.", "PATTERI LAMPENEE." },
        { "PATTERI KYLMA, ASUNTO 12.",
          "PATTERI KYLMA, ASUNTO 12. VENTTIILI TODENNAKOISESTI KIINNI. AVAA PATTERIVENTTIILI." }
    },
    {
        "PATTERIT VIILEITA (ASUNTO 7)", 10, SHIFT_URG_NORMAL, "ASUNTO 7",
        "VALINPITAMATON",
        { "PATTERIT TUNTUVAT VIILEILTA.", "LAMPINTA VETTA TULEE NORMAAALISTI." },
        "LVI-ASENTAJA", 190, 120,
        { "PAINE LISATTY JA VUOTO ETSITTY.", "PAINE ON NORMAALI." },
        { "VERKON PAINE ALHAALLA.",
          "PAINE 0.7 BAR, PAINEHALYTYS. EI NAHTAVAA VUOTOA. LISAA VETTA JA ETSI VUOTO." }
    },
    {
        "KOLINAA SEINAN TAKANA (ASUNTO 9)", 30, SHIFT_URG_NOW, "ASUNTO 9",
        "HYSTERINEN",
        { "KOVA KOLINA SEINAN TAKAA!", "KOHTA HAJOAA KAIKKI!" },
        "LVI-ASENTAJA", 250, 150,
        { "PUMPPU KORJATTU.", "AANI ON TASAINEN." },
        { "PUMPPU PITAA KOLINAA.",
          "PUMPPU PITAA KOLINAA. TILAA ASENTAJA SEURAAVAAN VUOROON." }
    },
    {
        "PATTERIT OVAT KYLMIA (ASUNTO 5)", 60, SHIFT_URG_URGENT, "ASUNTO 5",
        "IKAANTYNYT",
        { "KAIKKI PATTERIT OVAT KYLMIA.", "NE OLIVAT LAMPIMIA VIELA ALKUILLASTA." },
        "AUTOMAATIOASENTAJA", 160, 60,
        { "MENOVEDEN LAMPOTILA-ANTURI VAIHDETTU.", "SAATO TOIMII JALLEEN." },
        { "MENOVEDEN LAMPOTILA-ANTURI NAYTTAA VIRHEELLISESTI.",
          "AUTOMAATIO NAYTTAA MENOVETTA 45 C, MITTARI 22 C. ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA." }
    },
    {
        "PATTERIT OVAT HAALEITA (ASUNTO 8)", 90, SHIFT_URG_URGENT, "ASUNTO 8",
        "IKAANTYNYT",
        { "ULKONA ON KOVA PAKKANEN.", "PATTERIT OVAT VAIN HAALEITA." },
        "AUTOMAATIOASENTAJA", 140, 60,
        { "ULKOLAMPOTILA-ANTURI VAIHDETTU.", "SAATOKAYRA TOIMII JALLEEN." },
        { "ULKOLAMPOTILA-ANTURI NAYTTAA +10 C.",
          "ULKOLAMPO +10 C, PATTERIT HAALEITA. ULKOLAMPOTILA-ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA." }
    },
    {
        "LAMMIN VESI ON KYLMAA (ASUNTO 3)", 120, SHIFT_URG_NOW, "ASUNTO 3",
        "HYSTERINEN",
        { "SUIHKUSSA TULEE VAIN KYLMAA VETTA.", "LAMMINVETTA EI TULE OLLENKAAN." },
        "AUTOMAATIOASENTAJA", 110, 45,
        { "KAYTTOVEDEN LAMPOTILA-ANTURI VAIHDETTU.", "LAMMINVESI LAMPENEE." },
        { "LAMMIN KAYTTOVESI ON KYLMAA.",
          "KAYTTOVESI 22 C, AUTOMAATIO 58 C. ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA." }
    },
    {
        "PATTERIT EIVAT LAMPEA (ASUNTO 6)", 0, SHIFT_URG_URGENT, "ASUNTO 6",
        "VALINPITAMATON",
        { "PATTERIT OVAT AIVAN KYLMIA.", "EIKA LAMPOA TUNNU TULEVAN." },
        "LVI-ASENTAJA", 150, 60,
        { "SAATOVENTTIILI VAIHDETTU.", "VESI KIERTAA JALLEEN." },
        { "SAATOVENTTIILI EI LIIKU.",
          "TAVOITE 42 C, MENOVESI 22 C, VENTTIILI 0 %. SAATOVENTTIILI JUMMISSA. TILAA LVI-ASENTAJA." }
    },
    {
        "PATTERIT OVAT HAALEITA (ASUNTO 2)", 30, SHIFT_URG_NORMAL, "ASUNTO 2",
        "IKAANTYNYT",
        { "PATTERIT OVAT VAIN HAALEITA.", "LAMPINTA VETTA TULEE KYLLA." },
        "AUTOMAATIOASENTAJA", 110, 45,
        { "PALUUVEDEN LAMPOTILA-ANTURI VAIHDETTU.", "SAATO TOIMII TAAS OIKEIN." },
        { "PALUUVEDEN LAMPOTILA-ANTURI NAYTTAA 45 C.",
          "AUTOMAATIO NAYTTAA PALUUVETTA 45 C, MITTARI 31 C. ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA." }
    },
    {
        "PATTERIT HEHKUVAT (ASUNTO 11)", 90, SHIFT_URG_NORMAL, "ASUNTO 11",
        "VALINPITAMATON",
        { "ASUNNOISSA ON LIIAN KUUMAA.", "ULKONA ON VAIN -5 C." },
        "AUTOMAATIOASENTAJA", 140, 60,
        { "ULKOLAMPOTILA-ANTURI VAIHDETTU.", "LAMPO PALAA NORMAALIKSI." },
        { "ULKOLAMPOTILA-ANTURI NAYTTAA -25 C.",
          "ULKOLAMPO -25 C, ULKONA -5 C. TAVOITE 58 C. ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA." }
    },
    {
        "KUUMA VESI POLTTAA (ASUNTO 1)", 120, SHIFT_URG_NOW, "ASUNTO 1",
        "HYSTERINEN",
        { "HANASTA TULEE KIEHUVA VETTA.", "VESI POLTTAA KASIA." },
        "AUTOMAATIOASENTAJA", 110, 45,
        { "KAYTTOVEDEN LAMPOTILA-ANTURI VAIHDETTU.", "LAMMINVESI VIILENEE." },
        { "KAYTTOVESI ON LIIAN KUUMAA.",
          "KAYTTOVESI 75 C, AUTOMAATIO 22 C. ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA." }
    },
    {
        "PUMPPU SEISOO (ASUNTO 4)", 45, SHIFT_URG_URGENT, "ASUNTO 4",
        "TEKNINEN",
        { "PATTERIT OVAT KYLMIA.", "MISTAAN EI KUULU MITAAN AANIA." },
        "LVI-ASENTAJA", 250, 90,
        { "PUMPPU KAYNNISTETTY.", "VESI KIERTAA JALLEEN." },
        { "PUMPPU SEISOO.",
          "PUMPPU SEISOO. PATTERIT KYLMIA. TILAA LVI-ASENTAJA." }
    },
    {
        "PATTERIT LIIAN KUUMIA (ASUNTO 4)", 20, SHIFT_URG_NORMAL, "ASUNTO 4",
        "HYSTERINEN",
        { "ASUNNOSSA ON LIIAN KUUMAA.", "LAPSI HERASI HIKISENA." },
        "AUTOMAATIOASENTAJA", 150, 60,
        { "PALUUVEDEN LAMPOTILA-ANTURI VAIHDETTU.", "SAATO TOIMII JALLEEN." },
        { "PALUUVEDEN LAMPOTILA-ANTURI NAYTTAA 25 C.",
          "AUTOMAATIO NAYTTAA PALUUVETTA 25 C, MITTARI 51 C. ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA." }
    },
    {
        "KUUMA VESI POLTTAA (ASUNTO 10)", 120, SHIFT_URG_NOW, "ASUNTO 10",
        "HYSTERINEN",
        { "HANASTA TULEE KIEHUVA VETTA.", "VESI POLTTAA KASIA." },
        "AUTOMAATIOASENTAJA", 190, 75,
        { "KAYTTOVEDEN LAMPOTILA-ANTURI VAIHDETTU.", "LAMMINVESI VIILENEE." },
        { "KAYTTOVESI ON LIIAN KUUMAA.",
          "KAYTTOVESI 75 C, AUTOMAATIO 45 C. ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA." }
    },
    {
        "PATTERIT OVAT KYLMIA (ASUNTO 7)", 60, SHIFT_URG_URGENT, "ASUNTO 7",
        "TEKNINEN",
        { "PATTERIT OVAT AIVAN KYLMIA.", "LAMMINTAA EI TUNNU TULEVAN." },
        "AUTOMAATIOASENTAJA", 200, 90,
        { "MENOVEDEN LAMPOTILA-ANTURI VAIHDETTU.", "SAATO TOIMII JALLEEN." },
        { "MENOVEDEN LAMPOTILA-ANTURI NAYTTAA 60 C.",
          "AUTOMAATIO NAYTTAA MENOVETTA 60 C, MITTARI 22 C. ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA." }
    },
    {
        "PATTERIVENTTIILI VUOTAA (ASUNTO 12)", 0, SHIFT_URG_URGENT, "ASUNTO 12",
        "HYSTERINEN",
        { "OLOHUONEESSA ON VETTA LATTIALLA!", "PATTERISTA TIPPUU! TULKAA HETI!" },
        "LVI-ASENTAJA", 150, 60,
        { "PATTERIVENTTIILI SULJETTU JA KIRISTETTY.", "VUOTO LAKKASI." },
        { "PATTERIVENTTIILI VUOTAA.",
          "PATTERIVENTTIILI VUOTAA, ASUNTO 12. SULJE PATTERIVENTTIILI." }
    },
    {
        "PATTERIT OVAT HAALEITA (ASUNTO 7)", 20, SHIFT_URG_NORMAL, "ASUNTO 7",
        "VALINPITAMATON",
        { "PATTERIT OVAT HAALEITA.", "EI HAITTAA, MUTTA KANNATTAA KATSOA." },
        "LVI-ASENTAJA", 190, 60,
        { "PAINEANSIJA VAIHDETTU.", "SAATO TOIMII JALLEEN." },
        { "PATTERIT HAALEITA, PAINEHALYTYS.",
          "PAINEHALYTYS 0.7 BAR, MITTARI 1.4 BAR. PAINEANSIJA VIALLINEN. TILAA LVI-ASENTAJA." }
    },
    {
        "PUMPPU SEISOO -HALYTYS (ETAVALVONTA)", 40, SHIFT_URG_URGENT, "ETAVALVONTA",
        "JARJESTELMA",
        { "HALYTYS: KIERTOVESIPUMPPU SEISOO.", "TARKISTA PUMPPU JA ANTURIT." },
        "LVI-ASENTAJA", 150, 45,
        { "VIRTAUSKYTKIN VAIHDETTU.", "VALVONTA NAKEE PUMPUN KAYNNIN." },
        { "PUMPPU KAY, VIRTAUSKYTKIN VIALLINEN.",
          "AUTOMAATIO NAYTTAA PUMPUN SEISOVAN, MITTARI 38 C, PATTERIT LAMPIMIA. VIRTAUSKYTKIN VIALLINEN. TILAA LVI-ASENTAJA." }
    },
    {
        "PATTERIT OVAT KYLMIA (ASUNTO 3)", 60, SHIFT_URG_URGENT, "ASUNTO 3",
        "IKAANTYNYT",
        { "PATTERIT OVAT KYLMIA.", "EIKO LAMMOA SAADA PAALLE MITENKAAN." },
        "AUTOMAATIOASENTAJA", 170, 60,
        { "MENOANTURIN JOHDIN KORJATTU.", "SAATO TOIMII JALLEEN." },
        { "MENOANTURIN JOHDINVIKA.",
          "AUTOMAATIO NAYTTAA MENOVETTA 0 C, MITTARI 22 C. JOHDINVIKA. TILAA AUTOMAATIOASENTAJA." }
    },
    {
        "PATTERIT OVAT KYLMIA (ASUNTO 9)", 80, SHIFT_URG_NORMAL, "ASUNTO 9",
        "IKAANTYNYT",
        { "PATTERIT TUNTUVAT KYLMILTA.", "EN TIEDA ONKO TAALLA VIKAA." },
        "AUTOMAATIOASENTAJA", 160, 45,
        { "TARKISTUS TEHTY. VIKAA EI LOYTYNYT.", "EI TOIMENPITEITA." },
        { "PATTERIT TUNTUVAT KYLMILTA, EI VIKAA.",
          "TARKISTUS: PATTERIT LAMPIMIA, VERKKO KUNNOSSA. EI VIKAA." }
    },
    {
        "ILMA TUNTUU TUKEVALTA (ASUNTO 6)", 100, SHIFT_URG_NORMAL, "ASUNTO 6",
        "VALINPITAMATON",
        { "ASUNNOSSA ON TUKEVA ILMA.", "IKKUNAN AVAAMINEN EI AUTA." },
        "LVI-ASENTAJA", 180, 60,
        { "SUODATIN VAIHDETTU.", "ILMAVAIHTO TOIMII JALLEEN." },
        { "ILMANVAIHTOKONEEN SUODATIN ON TUKOSSA.",
          "SUODATIN TUKOSSA, PAINE-ERO 240 PA. VAIHDA SUODATIN ILMANVAIHTOKONEHUONEESSA." }
    },
    {
        "PATTERIT OVAT KYLMIA (ASUNTO 2)", 120, SHIFT_URG_URGENT, "ASUNTO 2",
        "VALINPITAMATON",
        { "PATTERIT OVAT AIVAN KYLMIA.", "EIKA AANIA KUULU." },
        "LVI-ASENTAJA", 220, 75,
        { "MOOTTORINSUOJA PALAUTETTU.", "PUMPPU KAY JALLEEN." },
        {         "PUMPPU SEISOO, MOOTTORINSUOJA LAUENNUT.",
          "PUMPPU SEISOO. MOOTTORINSUOJA LAUENNUT SAHKOPAAKESKUKSESSA. PALAUTA SUOJA." }
    },
    {
        "ILMA ON TUKEVA (ASUNTO 5)", 0, SHIFT_URG_NORMAL, "ASUNTO 5",
        "VALINPITAMATON",
        { "ASUNNOSSA ON TUKEVA ILMA.", "KONE EI PIDA AANTA." },
        "SAHKOMIES", 190, 60,
        { "SULAKE VAIHDETTU.", "ILMAVAIHTO TOIMII." },
        { "ILMANVAIHTOKONEEN SULAKE PALANUT.",
          "ILMANVAIHTOKONEEN SULAKE F1 PALANUT. VAIHDA SULAKE ILMANVAIHTOKONEHUONEESSA." }
    },
    {
        "ILMANVAIHTO SEISOO (ASUNTO 11)", 20, SHIFT_URG_URGENT, "ASUNTO 11",
        "TEKNINEN",
        { "ILMAVAIHTO ON SEISAHTUNUT.", "KONEESTA EI KUULU AANTA." },
        "SAHKOMIES", 240, 75,
        { "KONTAKTORI VAIHDETTU.", "ILMAVAIHTO TOIMII." },
        { "ILMANVAIHTOKONEEN KONTAKTORI RIKKI.",
          "ILMANVAIHTOKONEEN KONTAKTORI RIKKI. TILAA SAHKOMIES." }
    },
    {
        "PATTERIT OVAT HAALEITA (ASUNTO 1)", 40, SHIFT_URG_URGENT, "ASUNTO 1",
        "IKAANTYNYT",
        { "PATTERIT OVAT VAIN HAALEITA.", "VESI EI TUNNU KIERTAVAN." },
        "LVI-ASENTAJA", 160, 45,
        { "SIHTI PUHDISTETTU.", "VIRTAUS ON NORMAALI." },
        { "LAMMITYSVERKON SIHTI ON TUKOSSA.",
          "SIHTI TUKOSSA. PUHDISTA SIHTI LAMMONJAKOHUONEESSA." }
    },
    {
        "ILMA TUNTUU TUKEVALTA (ASUNTO 7)", 60, SHIFT_URG_NORMAL, "ASUNTO 7",
        "TEKNINEN",
        { "ILMA TUNTUU TUKEVALTA.", "AUTOMAATIO HALYTTAA SUODATTIMESTA." },
        "LVI-ASENTAJA", 140, 45,
        { "ANTURIN LETKU KIINNITETTY.", "ILMAVAIHTO TOIMII." },
        { "SUODATIN ON PUHDAS, ANTURIN LETKU IRTI.",
          "SUODATIN PUHDAS, PAINE-ERO 80 PA. ANTURIN LETKU IRTI. KIINNITA LETKU ILMANVAIHTOKONEHUONEESSA." }
    },
    {
        "VETTA LATTIALLA (ASUNTO 4)", 80, SHIFT_URG_NOW, "ASUNTO 4",
        "HYSTERINEN",
        { "KYLPYHUONEESSA ON VETTA LATTIALLA!", "VESI TULEE KOKO AJAN!" },
        "LVI-ASENTAJA", 200, 60,
        { "PAANEVENTTIILI SULJETTU JA VUOTO KORJATTU.", "VUOTO LAKKASI." },
        { "ASUNNON PAANEVENTTIILI VUOTAA.",
          "ASUNNON PAANEVENTTIILI VUOTAA, ASUNTO 4. SULJE PAANEVENTTIILI." }
    },
    {
        "PATTERI ON KYLMAA (ASUNTO 6)", 100, SHIFT_URG_NORMAL, "ASUNTO 6",
        "ASUKAS ITSE",
        { "OLOHUONEEN PATTERI ON KYLMAA.", "MUISSA HUONEISSA ON LAMMIN." },
        "LVI-ASENTAJA", 120, 45,
        { "PATTERIVENTTIILI AVATTU.", "PATTERI LAMPENEE." },
        { "PATTERIVENTTIILI ON KIINNI.",
          "PATTERIVENTTIILI KIINNI. AVAA PATTERIVENTTIILI ASUNNOSSA 6." }
    },
    {
        "NAAPURIN ILMOITUS (ASUNTO 10)", 120, SHIFT_URG_NORMAL, "ASUNTO 10",
        "NAAPURI",
        { "NAAPURI KERTOI: PATTERIT OVAT KYLMIA.", "SOITAN UUDELLEEN, KUN SAAN HANET KIINNI." },
        "LVI-ASENTAJA", 130, 45,
        { "TARKISTUS TEHTY.", "EI TOIMENPITEITA." },
        { "TARKISTUS: EI VIKAA, PATTERIT LAMPIMIA.",
          "TARKISTUSRAPORTTI: NAAPURIN PATTERIT LAMPIMIA, EI VIKAA." }
    },
    {
        "PATTERIT HEHKUVAT (ASUNTO 8)", 40, SHIFT_URG_NORMAL, "ASUNTO 8",
        "IKAANTYNYT",
        { "ASUNNOSSA ON KUUMAA KUIN SAUNASSA.", "PATTERIT HEHKUVAT." },
        "AUTOMAATIOASENTAJA", 150, 60,
        { "PALUUANTURIN LIITOS KORJATTU.", "SAATO TOIMII JALLEEN." },
        { "PALUUVEDEN ANTURIN JOHDINVIKA.",
          "AUTOMAATIO NAYTTAA PALUUVETTA 0 C, MITTARI 72 C. JOHDINVIKA. TILAA AUTOMAATIOASENTAJA." }
    },
    {
        "ILMA TUNTUU TUKEVALTA (ASUNTO 9)", 80, SHIFT_URG_NORMAL, "ASUNTO 9",
        "VALINPITAMATON",
        { "ASUNNOSSA ON TUKEVA ILMA.", "AUTOMAATIO HALYTTAA SUODATTIMESTA." },
        "LVI-ASENTAJA", 140, 45,
        { "PAINE-EROANTURI VAIHDETTU.", "ILMAVAIHTO TOIMII." },
        { "PAINE-EROANTURI NAYTTAA 240 PA.",
          "SUODATIN PUHDAS, LETKU KIINNI. PAINE-EROANTURI VIALLINEN. TILAA LVI-ASENTAJA." }
    },
    {
        "PATTERIT OVAT HAALEITA (ASUNTO 2)", 100, SHIFT_URG_URGENT, "ASUNTO 2",
        "VALINPITAMATON",
        { "PATTERIT OVAT VAIN HAALEITA.", "LAMPINTA VETTA TULEE KYLLA." },
        "LVI-ASENTAJA", 190, 90,
        { "PAINEANTURI VAIHDETTU JA PAINE LISATTY.", "PAINE ON NORMAALI." },
        { "PATTERIT HAALEITA, AUTOMAATIO 1.4 BAR.",
          "AUTOMAATIO 1.4 BAR, MITTARI 0.7 BAR. PAINEANTURI VIALLINEN. TILAA LVI-ASENTAJA." }
    },
    {
        "PATTERI ON YLHAALTA KYLMAA (ASUNTO 3)", 10, SHIFT_URG_NORMAL, "ASUNTO 3",
        "IKAANTYNYT",
        { "OLOHUONEEN PATTERI ON YLHAALTA KYLMAA.", "ALHAALTA SE ON HIEMAN LAMMIN." },
        "LVI-ASENTAJA", 110, 45,
        { "PATTERI ILMATTU.", "PATTERI LAMPENEE." },
        { "PATTERI YLHAALTA KYLMAA, ILMAA PATTERISSA.",
          "PATTERISSA ILMAA. AVAAN ILMAUSVENTTIILIN, ILMA POISTUU. PATTERI LAMPENEE." }
    },
    {
        "PORRASHUONEEN LAMPPU ON PIMEA", 30, SHIFT_URG_LOW, "PORRASH. B, 1. KRS",
        "IKAANTYNYT",
        { "PORRASHUONEEN LAMPPU EI SYTY.", "KATTOVALAISIN ON PIMEA." },
        "SAHKOMIES", 90, 30,
        { "LAMPPU VAIHDETTU.", "VALO TOIMII." },
        { "PORRASHUONEEN LAMPPU ON PALANUT.",
          "PORRASHUONEEN LAMPPU PALANUT. VAIHDAN LAMPUN, VALO SYTTYY." }
    },
    {
        "LAMMIN VESI VIIVYTTAA (ASUNTO 5)", 50, SHIFT_URG_NORMAL, "ASUNTO 5",
        "VALINPITAMATON",
        { "LAMMINTA VETTA SAA ODOTTAA KAUAN.", "HANASTA TULEE ENSIN KYLMAA." },
        "LVI-ASENTAJA", 110, 45,
        { "KAYTTOVESIKIERON PUMPPU KAYNNISTETTY.", "LAMMIN VESI KIERTAA JALLEEN." },
        { "KAYTTOVESIKIERON PUMPPU SEISOO.",
          "KAYTTOVESIKIERON PUMPPU SEISOO. KAYNNISTAN PUMPUN, LAMMIN VESI KIERTAA." }
    },
    {
        "SAHKOT POIS PAALTA (ASUNTO 9)", 70, SHIFT_URG_NORMAL, "ASUNTO 9",
        "VALINPITAMATON",
        { "ASUNNOSTA ON SAHKOT POIS.", "VALOT EIVAT SYTY." },
        "SAHKOMIES", 120, 45,
        { "SULAKE PALAUTETTU.", "SAHKOT TOIMIVAT." },
        { "ASUNNON SULAKE ON PALANUT.",
          "ASUNNON SULAKE PALANUT. PALAUTAN SULAKKEEN SAHKOPAAKESKUKSESSA. SAHKOT TOIMIVAT." }
    },
    {
        "KELLARIN VALO ON VAARAN VARINEN", 90, SHIFT_URG_LOW, "KELLARI",
        "PUHELIAS",
        { "KELLARIN VALO ON VIHERIAVA SAEVYINEN.", "MINUSTA SE ON VAARAN VARINEN." },
        "SAHKOMIES", 90, 30,
        { "VALAISIN TARKISTETTU.", "VALO PALAA NORMAALISTI." },
        { "TARKISTUS: EI VIKAA, VALO PALAA.",
          "KELLARIN VALO PALAA JA ON KUNNOSSA. EI VIKAA. KIRJAAN TARKISTUKSEN." }
    }
};

/* Where the fault is fixed: stairwell and floor for apartments, room
   name for technical spaces (shown as a location hint, 0.21.0). */
static const char * const defect_where[SHIFT_DEF_COUNT] = {
    "PORRASH. B, 3. KRS",              /* 0 asunto 12 */
    "KELLARI, LAMMONJAKOHUONE",        /* 1 */
    "KELLARI, LAMMONJAKOHUONE",        /* 2 */
    "KELLARI, LAMMONJAKOHUONE",        /* 3 */
    "KELLARI, LAMMONJAKOHUONE",        /* 4 */
    "KELLARI, LAMMONJAKOHUONE",        /* 5 */
    "KELLARI, LAMMONJAKOHUONE",        /* 6 */
    "KELLARI, LAMMONJAKOHUONE",        /* 7 */
    "KELLARI, LAMMONJAKOHUONE",        /* 8 */
    "KELLARI, LAMMONJAKOHUONE",        /* 9 */
    "KELLARI, LAMMONJAKOHUONE",        /* 10 */
    "KELLARI, LAMMONJAKOHUONE",        /* 11 */
    "KELLARI, LAMMONJAKOHUONE",        /* 12 */
    "KELLARI, LAMMONJAKOHUONE",        /* 13 */
    "PORRASH. B, 3. KRS",              /* 14 asunto 12 */
    "KELLARI, LAMMONJAKOHUONE",        /* 15 */
    "KELLARI, LAMMONJAKOHUONE",        /* 16 */
    "KELLARI, LAMMONJAKOHUONE",        /* 17 */
    "PORRASH. B, 2. KRS",              /* 18 asunto 9 */
    "KELLARI, ILMANVAIHTOKONEHUONE",   /* 19 */
    "KELLARI, SAHKOPAAKESKUS",         /* 20 */
    "KELLARI, ILMANVAIHTOKONEHUONE",   /* 21 */
    "KELLARI, ILMANVAIHTOKONEHUONE",   /* 22 */
    "KELLARI, LAMMONJAKOHUONE",        /* 23 */
    "KELLARI, ILMANVAIHTOKONEHUONE",   /* 24 */
    "PORRASH. A, 2. KRS",              /* 25 asunto 4 */
    "PORRASH. A, 3. KRS",              /* 26 asunto 6 */
    "PORRASH. B, 2. KRS",              /* 27 asunto 10 */
    "KELLARI, LAMMONJAKOHUONE",        /* 28 return sensor wiring */
    "KELLARI, ILMANVAIHTOKONEHUONE",   /* 29 IV pressure difference sensor */
    "KELLARI, LAMMONJAKOHUONE",        /* 30 pressure transmitter masked low pressure */
    "PORRASH. A, 2. KRS",              /* 31 asunto 3 */
    "PORRASH. B, 1. KRS",              /* 32 stairwell lamp */
    "KELLARI, LAMMONJAKOHUONE",        /* 33 DHW circulation pump */
    "KELLARI, SAHKOPAAKESKUS",         /* 34 apartment fuse */
    "KELLARI"                          /* 35 cellar lamp complaint */
};

/* Room where each fault is fixed (ROOM_* in map.h), shown on the
   floor map (0.22.0). */
static const int defect_room[SHIFT_DEF_COUNT] = {
    ROOM_APT12,                        /* 0 asunto 12 */
    ROOM_HEAT, ROOM_HEAT, ROOM_HEAT, ROOM_HEAT, ROOM_HEAT, ROOM_HEAT,
    ROOM_HEAT, ROOM_HEAT, ROOM_HEAT, ROOM_HEAT, ROOM_HEAT, ROOM_HEAT,
    ROOM_HEAT,                         /* 1-13 heating substation */
    ROOM_APT12,                        /* 14 asunto 12 */
    ROOM_HEAT, ROOM_HEAT, ROOM_HEAT,   /* 15-17 */
    ROOM_APT9,                         /* 18 asunto 9 check */
    ROOM_VENT,                         /* 19 */
    ROOM_ELECTRIC,                     /* 20 */
    ROOM_VENT, ROOM_VENT,              /* 21, 22 */
    ROOM_HEAT,                         /* 23 */
    ROOM_VENT,                         /* 24 */
    ROOM_APT4,                         /* 25 asunto 4 */
    ROOM_APT6,                         /* 26 asunto 6 */
    ROOM_APT10,                        /* 27 asunto 10 */
    ROOM_HEAT,                         /* 28 */
    ROOM_VENT,                         /* 29 */
    ROOM_HEAT,                         /* 30 */
    ROOM_APT3,                         /* 31 asunto 3 radiator */
    ROOM_STAIR_B1,                     /* 32 stairwell lamp */
    ROOM_HEAT,                         /* 33 DHW circulation pump */
    ROOM_ELECTRIC,                     /* 34 apartment fuse */
    ROOM_KELLARI                      /* 35 cellar lamp complaint */
};

/* Fault type in each task slot on nights 1-7. Nights 1-3 use six slots
   (slot 6 is empty, -1); nights 4-7 use all seven slots. Night 6
   (0.22.0) gathers the sensor and wiring faults: return sensor wiring,
   IV pressure difference sensor, masked low pressure, closed radiator
   valve, stopped pump, clogged strainer and a neighbour's report. */
static const int night_templates[SHIFT_NIGHTS][SHIFT_TASK_COUNT] = {
    { 0, 1, 2, 3, 4, 5, SHIFT_DEF_NONE },
    { 6, 7, 10, 3, 4, 12, SHIFT_DEF_NONE },
    { 0, 11, 2, 13, 8, 9, SHIFT_DEF_NONE },
    { 14, 15, 16, 17, 18, 19, 20 },
    { 21, 22, 23, 24, 25, 26, 27 },
    { 28, 29, 30, 0, 10, 23, 27 },
    { 31, 32, 33, 34, 35, 0, 23 }
};

static unsigned long last_real;
static int time_fast;
static int night;
static int night_finalized;
static int elapsed_min;
static int next_pump_stop;
static int difficulty = SHIFT_DIFF_NORMAL;
static int start_night = 1;
static unsigned long report_seed;
static int challenge = SHIFT_CH_NONE;
static int night_report_count;
static NightReport night_reports[SHIFT_NIGHTS];
static int colleague_used;
static int col_state[SHIFT_TASK_COUNT];
static int col_finish[SHIFT_TASK_COUNT];
static int col_fee[SHIFT_TASK_COUNT];
static int col_event[SHIFT_TASK_COUNT];
static int task_defs[SHIFT_TASK_COUNT];
static int log_opt[SHIFT_TASK_COUNT];
static int report_acked[SHIFT_TASK_COUNT];
static int report_minutes[SHIFT_TASK_COUNT];
static int carried[SHIFT_TASK_COUNT];
static int worsened[SHIFT_TASK_COUNT];
static int consequence[SHIFT_TASK_COUNT];
static char title_buf[SHIFT_TASK_COUNT][56];

/* Professionals: order state, schedule, charged price and budget.
   Budget values are long so a save can carry values up to 100000
   even on 16-bit DOS. */
static long budget_left;
static long budget_spent;
static long spent_total;
static int handled_total;
static int best_night_handled;
static int order_state[SHIFT_TASK_COUNT];
static int order_arrive[SHIFT_TASK_COUNT];
static int order_finish[SHIFT_TASK_COUNT];
static int order_price[SHIFT_TASK_COUNT];
static int pro_event_pending[SHIFT_TASK_COUNT];

static char text_buf[128];

static const char *urgency_texts[4] = {
    "VALITON", "KIIREELLINEN", "NORMAALI", "EI KIIREELLINEN"
};
static const int urgency_colors[4] = { 12, 14, 15, 7 };

static const char *status_texts[6] = {
    "AVOIN", "VALMIS", "KIRJATTU", "LUOVUTETTU", "TILATTU", "HOIDETTU"
};

static const char *difficulty_texts[SHIFT_DIFF_COUNT] = {
    "RAUHALLINEN", "TAVALLINEN", "KIIREINEN"
};

static const char *difficulty_lines[SHIFT_DIFF_COUNT] = {
    "BUDJETTI 1200 EUR/YO, ASENTAJA 45 MIN.",
    "BUDJETTI 1000 EUR/YO, ASENTAJA 60 MIN.",
    "BUDJETTI 900 EUR/YO, ASENTAJA 90 MIN, ILMOITUKSET NOPEAMMIN."
};

static int task_def(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return SHIFT_DEF_NONE;
    if (task_defs[task] < 0 || task_defs[task] >= SHIFT_DEF_COUNT)
        return SHIFT_DEF_NONE;
    return task_defs[task];
}

static void update_title(int task)
{
    int def;

    def = task_def(task);
    if (def < 0)
        title_buf[task][0] = 0;
    else
        sprintf(title_buf[task], "%d. %s", task + 1, defects[def].title);
}

static void update_all_titles(void)
{
    int i;

    for (i = 0; i < SHIFT_TASK_COUNT; ++i)
        update_title(i);
}

/* Set the fault of a new task on the heating or ventilation system. */
static void apply_fault(int def)
{
    if (def == 0)
        heating_set_radiator_valve_open(0);
    else if (def == 1)
        heating_set_pressure_fault(1);
    else if (def == 2) {
        heating_set_pump_noise(1);
        heating_set_pump_stopped(0);
        next_pump_stop = PUMP_STOP_MIN;
    } else if (def == 3)
        heating_set_supply_sensor_fault(1);
    else if (def == 4)
        heating_set_outdoor_sensor_mode(1);
    else if (def == 5)
        heating_set_dhw_sensor_mode(1);
    else if (def == 6)
        heating_set_valve_stuck(1);
    else if (def == 7)
        heating_set_return_sensor_fault(1);
    else if (def == 8)
        heating_set_outdoor_sensor_mode(2);
    else if (def == 9)
        heating_set_dhw_sensor_mode(2);
    else if (def == 10) {
        heating_set_pump_noise(0);
        heating_set_pump_stopped(1);
        next_pump_stop = NO_MORE_STOP;
    } else if (def == 11)
        heating_set_return_sensor_mode(2);
    else if (def == 12)
        heating_set_dhw_sensor_mode(3);
    else if (def == 13)
        heating_set_supply_sensor_mode(2);
    else if (def == 14) {
        heating_set_radiator_valve_open(1);
        heating_set_radiator_leak(1);
    } else if (def == 15)
        heating_set_pressure_sensor_fault(1);
    else if (def == 16)
        heating_set_flow_switch_fault(1);
    else if (def == 17)
        heating_set_supply_wire_fault(1);
    else if (def == 18) {
        /* False alarm: the system is healthy. */
    } else if (def == 19)
        iv_set_filter_clogged(1);
    else if (def == 20) {
        heating_set_pump_noise(0);
        heating_set_pump_stopped(1);
        heating_set_motor_tripped(1);
        next_pump_stop = NO_MORE_STOP;
    } else if (def == 21)
        iv_set_fuse_blown(1);
    else if (def == 22)
        iv_set_contactor_broken(1);
    else if (def == 23)
        heating_set_strainer_clogged(1);
    else if (def == 24)
        iv_set_hose_loose(1);
    else if (def == 25)
        heating_set_apartment_leak(1);
    else if (def == 26)
        heating_set_apt_valve_closed(6);
    else if (def == 27) {
        /* Neighbour's report: the system is healthy. */
    } else if (def == 28)
        heating_set_return_sensor_mode(3);
    else if (def == 29)
        iv_set_pressure_sensor_fault(1);
    else if (def == 30)
        heating_set_pressure_sensor_mode(2);
    else if (def == 31)
        heating_set_apt_radiator_air(3);
    else if (def == 32)
        world_set_stair_lamp_burnt(1);
    else if (def == 33)
        heating_set_dhw_pump_stopped(1);
    else if (def == 34)
        world_set_apt_fuse_blown(1);
    /* def 35: the cellar lamp works, there is nothing to break. */
}

/* Repair the fault of a task when its professional finishes. */
static void repair_fault(int def)
{
    if (def == 0)
        heating_open_radiator_valve();
    else if (def == 1)
        heating_set_pressure_fault(0);
    else if (def == 2) {
        heating_set_pump_noise(0);
        heating_set_pump_stopped(0);
        next_pump_stop = NO_MORE_STOP;
    } else if (def == 3)
        heating_set_supply_sensor_fault(0);
    else if (def == 4)
        heating_set_outdoor_sensor_mode(0);
    else if (def == 5)
        heating_set_dhw_sensor_mode(0);
    else if (def == 6)
        heating_set_valve_stuck(0);
    else if (def == 7)
        heating_set_return_sensor_fault(0);
    else if (def == 8)
        heating_set_outdoor_sensor_mode(0);
    else if (def == 9)
        heating_set_dhw_sensor_mode(0);
    else if (def == 10) {
        heating_set_pump_noise(0);
        heating_set_pump_stopped(0);
        next_pump_stop = NO_MORE_STOP;
    } else if (def == 11)
        heating_set_return_sensor_mode(0);
    else if (def == 12)
        heating_set_dhw_sensor_mode(0);
    else if (def == 13)
        heating_set_supply_sensor_mode(0);
    else if (def == 14) {
        heating_set_radiator_leak(0);
        heating_set_radiator_valve_open(1);
    } else if (def == 15)
        heating_set_pressure_sensor_fault(0);
    else if (def == 16)
        heating_set_flow_switch_fault(0);
    else if (def == 17)
        heating_set_supply_wire_fault(0);
    else if (def == 18) {
        /* False alarm: nothing to repair. */
    } else if (def == 19)
        iv_set_filter_clogged(0);
    else if (def == 20) {
        heating_set_motor_tripped(0);
        heating_set_pump_stopped(0);
        next_pump_stop = NO_MORE_STOP;
    } else if (def == 21)
        iv_set_fuse_blown(0);
    else if (def == 22)
        iv_set_contactor_broken(0);
    else if (def == 23)
        heating_set_strainer_clogged(0);
    else if (def == 24)
        iv_set_hose_loose(0);
    else if (def == 25)
        heating_set_apartment_leak(0);
    else if (def == 26)
        heating_set_apt_valve_closed(0);
    else if (def == 27) {
        /* Neighbour's report: nothing to repair. */
    } else if (def == 28)
        heating_set_return_sensor_mode(0);
    else if (def == 29)
        iv_set_pressure_sensor_fault(0);
    else if (def == 30)
        heating_set_pressure_sensor_mode(0);
    else if (def == 31)
        heating_set_apt_radiator_air(0);
    else if (def == 32)
        world_set_stair_lamp_burnt(0);
    else if (def == 33)
        heating_set_dhw_pump_stopped(0);
    else if (def == 34)
        world_set_apt_fuse_blown(0);
    /* def 35: nothing to repair. */
}

/* Severe faults are an immediate danger: a handover log alone is not
   enough, and an untreated fault causes a consequence at night end
   (0.21.0). */
static int severe_def(int def)
{
    return def == 9 || def == 12 || def == 14 || def == 21 ||
           def == 22 || def == 25;
}

static int consequence_for_def(int def)
{
    if (def == 14)
        return SHIFT_CONS_WATER;
    if (def == 9 || def == 12)
        return SHIFT_CONS_SCALD;
    if (def == 21 || def == 22)
        return SHIFT_CONS_VENT;
    if (def == 25)
        return SHIFT_CONS_APT;
    return SHIFT_CONS_NONE;
}

static int consequence_fee(int type)
{
    if (type == SHIFT_CONS_WATER)
        return SHIFT_CONS_WATER_FEE;
    if (type == SHIFT_CONS_SCALD)
        return SHIFT_CONS_SCALD_FEE;
    if (type == SHIFT_CONS_VENT)
        return SHIFT_CONS_VENT_FEE;
    if (type == SHIFT_CONS_APT)
        return SHIFT_CONS_APT_FEE;
    return 0;
}

/* Tasks the player can finish without a professional. Returns 1 when
   the task is already handled by the player's own action (for a false
   alarm: when the check has been logged). */
static int task_self_fixed(int task)
{
    int def;

    def = task_def(task);
    if (def < 0)
        return 0;
    if (def == 0)
        return heating_radiator_heats();
    if (def == 10)
        return heating_pump_running();
    if (def == 14)
        return !heating_radiator_leak();
    if (def == 18)
        return log_opt[task] >= 0;
    if (def == 19)
        return !iv_filter_clogged();
    if (def == 20)
        return !heating_motor_tripped() && heating_pump_running();
    if (def == 21)
        return !iv_fuse_blown();
    if (def == 22)
        return !iv_contactor_broken();
    if (def == 23)
        return !heating_strainer_clogged();
    if (def == 24)
        return !iv_hose_loose();
    if (def == 25)
        return !heating_apartment_leak();
    if (def == 26)
        return heating_apt_valve_closed() == 0;
    if (def == 27)
        return log_opt[task] >= 0;
    if (def == 28)
        return !heating_return_wire_fault();
    if (def == 29)
        return !iv_pressure_sensor_fault();
    if (def == 30)
        return heating_pressure_sensor_mode() != 2;
    if (def == 31)
        return heating_apt_radiator_air() == 0;
    if (def == 32)
        return !world_stair_lamp_burnt();
    if (def == 33)
        return !heating_dhw_pump_stopped();
    if (def == 34)
        return !world_apt_fuse_blown();
    if (def == 35)
        return log_opt[task] >= 0;
    return 0;
}

static void minute_clock_text(int elapsed, char *buf)
{
    int total;

    total = SHIFT_START_MIN + elapsed;
    if (total >= 24 * 60)
        total -= 24 * 60;
    sprintf(buf, "%02d:%02d", total / 60, total % 60);
}

/* A proper handover log isolates the fault and keeps the base price. */
static int task_good_log(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return 0;
    return log_opt[task] >= 0 && shift_log_option_good(task, log_opt[task]);
}

/* The professional has finished the job: repair the fault. */
static void complete_order(int task)
{
    int def;

    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return;
    order_state[task] = SHIFT_ORDER_DONE;
    pro_event_pending[task] = 1;
    def = task_def(task);
    if (def >= 0)
        repair_fault(def);
}

/* Time the colleague needs at the site after arriving. */
static int colleague_work_minutes(int task)
{
    int def;

    def = task_def(task);
    if (def == 19 || def == 23)
        return 10;
    return 5;
}

/* The colleague has finished the job: repair the fault and show the
   popup on the next frame. */
static void complete_colleague(int task)
{
    int def;

    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return;
    if (col_state[task] != SHIFT_COL_ACTIVE)
        return;
    col_state[task] = SHIFT_COL_DONE;
    col_event[task] = 1;
    def = task_def(task);
    if (def >= 0)
        repair_fault(def);
}

/* Stop the noisy pump once its time has come. The fault progresses by
   itself; logging or other work does not stop it. */
static void update_faults(void)
{
    int i;

    if (elapsed_min >= next_pump_stop && heating_pump_running()) {
        heating_set_pump_stopped(1);
        next_pump_stop = NO_MORE_STOP;
    }
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        if (order_state[i] == SHIFT_ORDER_ACTIVE &&
            elapsed_min >= order_finish[i])
            complete_order(i);
        if (col_state[i] == SHIFT_COL_ACTIVE &&
            elapsed_min >= col_finish[i])
            complete_colleague(i);
    }
}

/* Weather change during the night: -5 C at 22:00, stays until 02:00,
   then the frost deepens to -18 C by 06:00. */
static void update_weather(void)
{
    int drop, temp;

    if (elapsed_min <= SHIFT_WEATHER_START_MIN) {
        temp = SHIFT_WEATHER_START_C;
    } else {
        drop = (13 * (elapsed_min - SHIFT_WEATHER_START_MIN)) /
               (SHIFT_ELAPSED_MAX - SHIFT_WEATHER_START_MIN);
        if (drop > 13)
            drop = 13;
        temp = SHIFT_WEATHER_START_C - drop;
    }
    heating_set_outdoor_temp(temp);
}

/* Small deterministic generator for varied report times (0.21.0).
   Only report times use it; fault behaviour and measurements stay
   deterministic. Seed 0 keeps the old fixed report times. */
static unsigned long seed_next(unsigned long *state)
{
    *state = (*state * 1103515245UL + 12345UL) & 0x7FFFFFFFUL;
    return *state;
}

static int template_task_count(int night_no)
{
    int i, n;

    n = 0;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i)
        if (night_templates[night_no - 1][i] >= 0)
            ++n;
    return n;
}

/* Fill the report times for a night. With keep_carried = 1 the times
   of carried task slots are left unchanged. */
static void build_report_times(int night_no, int keep_carried)
{
    unsigned long state;
    int i, minute, gap, def, n, count;

    if (night_no < 1 || night_no > SHIFT_NIGHTS)
        return;
    if (report_seed == 0) {
        for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
            if (keep_carried && carried[i])
                continue;
            def = task_def(i);
            report_minutes[i] = (def >= 0) ? defects[def].report_min : 0;
        }
        return;
    }
    state = report_seed + (unsigned long)night_no * 7919UL;
    minute = (int)(seed_next(&state) % 21UL);   /* 0..20 min after 22:00 */
    count = template_task_count(night_no);
    n = 0;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        if (night_templates[night_no - 1][i] < 0) {
            if (!(keep_carried && carried[i]) && !carried[i])
                report_minutes[i] = 0;
            continue;
        }
        if (!(keep_carried && carried[i]))
            report_minutes[i] = minute;
        if (n + 1 < count) {
            gap = 12 + (int)(seed_next(&state) % 30UL); /* 12..41 min */
            minute += gap;
        }
        ++n;
    }
}

void shift_set_seed(unsigned long seed)
{
    report_seed = (seed > SHIFT_SEED_MAX) ? (seed % SHIFT_SEED_MAX) : seed;
}

unsigned long shift_seed(void)
{
    return report_seed;
}

void shift_set_start_night(int n)
{
    if (n < 1 || n > SHIFT_NIGHTS)
        return;
    start_night = n;
}

int shift_start_night(void)
{
    return start_night;
}

/* Last night of the current game: the challenge end night or the
   campaign end. */
static int end_night(void)
{
    if (challenge == SHIFT_CH_POOR)
        return SHIFT_POOR_NIGHT;
    if (challenge == SHIFT_CH_CLEAN)
        return SHIFT_CLEAN_NIGHT;
    return SHIFT_NIGHTS;
}

static int challenge_start_night(void)
{
    if (challenge == SHIFT_CH_POOR)
        return SHIFT_POOR_NIGHT;
    if (challenge == SHIFT_CH_CLEAN)
        return SHIFT_CLEAN_NIGHT;
    return 1;
}

int shift_challenge_end_night(void)
{
    return end_night();
}

int shift_nights_played(void)
{
    return end_night() - start_night + 1;
}

int shift_campaign_tasks(void)
{
    int n, total;

    total = 0;
    for (n = start_night; n <= end_night(); ++n)
        total += template_task_count(n);
    return total;
}

int shift_task_severe(int task)
{
    int def;

    def = task_def(task);
    if (def < 0)
        return 0;
    return severe_def(def);
}

int shift_task_consequence(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return SHIFT_CONS_NONE;
    return consequence[task];
}

int shift_task_room(int task)
{
    int def;

    def = task_def(task);
    if (def < 0)
        return -1;
    return defect_room[def];
}

int shift_difficulty(void)
{
    return difficulty;
}

void shift_set_difficulty(int d)
{
    if (d < 0 || d >= SHIFT_DIFF_COUNT)
        return;
    difficulty = d;
}

const char *shift_difficulty_text(int d)
{
    if (d < 0 || d >= SHIFT_DIFF_COUNT)
        return "";
    return difficulty_texts[d];
}

const char *shift_difficulty_line(int d)
{
    if (d < 0 || d >= SHIFT_DIFF_COUNT)
        return "";
    return difficulty_lines[d];
}

int shift_budget_start(void)
{
    if (difficulty == SHIFT_DIFF_CALM)
        return SHIFT_BUDGET_CALM;
    if (difficulty == SHIFT_DIFF_BUSY)
        return SHIFT_BUDGET_BUSY;
    return SHIFT_BUDGET_START;
}

/* Challenge setup (0.23.0): a challenge fixes the start night, the
   difficulty, the report times (seed 0) and the first night's budget. */
void shift_set_challenge(int id)
{
    if (id < 0 || id > SHIFT_CH_COUNT)
        id = SHIFT_CH_NONE;
    challenge = id;
}

int shift_challenge(void)
{
    return challenge;
}

const char *shift_challenge_name(int id)
{
    if (id == SHIFT_CH_POOR)
        return "KOYHA YO";
    if (id == SHIFT_CH_CLEAN)
        return "PUHDAS POYTA";
    if (id == SHIFT_CH_FULL)
        return "KOKO KAMPANJA";
    return "";
}

const char *shift_challenge_code(int id)
{
    if (id == SHIFT_CH_POOR)
        return "KOYHA_YO";
    if (id == SHIFT_CH_CLEAN)
        return "PUHDAS_POYTA";
    if (id == SHIFT_CH_FULL)
        return "KOKO_KAMPANJA";
    return "";
}

const char *shift_challenge_line(int id)
{
    if (id == SHIFT_CH_POOR)
        return "YO 4, BUDJETTI 400 EUR, HOIDA VAINTAAN 6/7 TEHTAVAA.";
    if (id == SHIFT_CH_CLEAN)
        return "YO 5, ILMAN YHTAAN LISALASKUA. TAVALLISET BUDJETIT.";
    if (id == SHIFT_CH_FULL)
        return "7 YOTA, HOIDA VAINTAAN 43/46, KULUT ENINTAAN 3500 EUR.";
    return "";
}

const char *shift_challenge_goal_text(void)
{
    if (challenge == SHIFT_CH_POOR)
        return "TAVOITE: HOIDA VAINTAAN 6/7 TEHTAVAA, BUDJETTI 400 EUR.";
    if (challenge == SHIFT_CH_CLEAN)
        return "TAVOITE: EI YHTAAN LISALASKUA.";
    if (challenge == SHIFT_CH_FULL)
        return "TAVOITE: HOIDA VAINTAAN 43/46 TEHTAVAA, KULUT ENINTAAN 3500 EUR.";
    return "";
}

int shift_challenge_passed(void)
{
    int i, cons;

    if (challenge == SHIFT_CH_NONE)
        return -1;
    if (challenge == SHIFT_CH_POOR)
        return (handled_total >= SHIFT_POOR_GOAL) ? 1 : 0;
    if (challenge == SHIFT_CH_CLEAN) {
        cons = 0;
        for (i = 0; i < SHIFT_TASK_COUNT; ++i)
            if (consequence[i] != SHIFT_CONS_NONE)
                ++cons;
        return (cons == 0) ? 1 : 0;
    }
    if (challenge == SHIFT_CH_FULL)
        return (handled_total >= SHIFT_FULL_GOAL &&
                spent_total <= (long)SHIFT_FULL_SPENT) ? 1 : 0;
    return 0;
}

int shift_counts_in_stats(void)
{
    if (challenge != SHIFT_CH_NONE)
        return 1;
    return shift_start_night() == 1 ? 1 : 0;
}

void shift_init(void)
{
    int i;

    /* A challenge overrides the menus: start night, difficulty and
       fixed report times (seed 0). */
    if (challenge != SHIFT_CH_NONE) {
        difficulty = SHIFT_DIFF_NORMAL;
        start_night = challenge_start_night();
        report_seed = 0;
    }
    /* Start of the first night (or the chosen practice night): faults
       include a closed radiator valve (heating_init) and the template
       faults of that night. The night's own fixture faults (stairwell
       lamp, apartment fuse) are cleared first and set by the template
       afterwards; tools and other world state are left alone. */
    heating_init();
    iv_init();
    world_set_stair_lamp_burnt(0);
    world_set_apt_fuse_blown(0);
    if (start_night < 1 || start_night > SHIFT_NIGHTS)
        start_night = 1;

    last_real = (unsigned long)time(0);
    time_fast = 0;
    night = start_night;
    night_finalized = 0;
    elapsed_min = 0;
    next_pump_stop = NO_MORE_STOP;
    budget_left = (challenge == SHIFT_CH_POOR) ? SHIFT_POOR_BUDGET
                                               : shift_budget_start();
    budget_spent = 0;
    spent_total = 0;
    handled_total = 0;
    best_night_handled = 0;
    night_report_count = 0;
    colleague_used = 0;
    for (i = 0; i < SHIFT_NIGHTS; ++i) {
        night_reports[i].night = 0;
        night_reports[i].handled = 0;
        night_reports[i].tasks = 0;
        night_reports[i].spent = 0;
        night_reports[i].consequence_count = 0;
        night_reports[i].consequence_fee = 0;
    }
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        task_defs[i] = night_templates[night - 1][i];
        update_title(i);
        log_opt[i] = -1;
        report_acked[i] = 0;
        order_state[i] = SHIFT_ORDER_NONE;
        order_arrive[i] = -1;
        order_finish[i] = -1;
        order_price[i] = 0;
        pro_event_pending[i] = 0;
        carried[i] = 0;
        worsened[i] = 0;
        consequence[i] = 0;
        report_minutes[i] = 0;
        col_state[i] = SHIFT_COL_NONE;
        col_finish[i] = -1;
        col_fee[i] = 0;
        col_event[i] = 0;
        if (task_defs[i] >= 0)
            apply_fault(task_defs[i]);
    }
    if (heating_pump_noise() && heating_pump_running())
        next_pump_stop = PUMP_STOP_MIN;
    build_report_times(night, 0);
    update_weather();
}

int shift_time_fast(void)
{
    return time_fast;
}

int shift_time_speed(void)
{
    return time_fast ? SHIFT_TIME_FAST : 1;
}

void shift_toggle_time_fast(void)
{
    time_fast = time_fast ? 0 : 1;
}

/* Advance the clock by real seconds at the current speed. Actions and
   log entries still add their own game minutes via
   shift_advance_minutes(). */
void shift_tick_seconds(int real_seconds)
{
    int add;

    if (real_seconds <= 0 || elapsed_min >= SHIFT_END_MIN)
        return;
    add = real_seconds * (time_fast ? SHIFT_TIME_FAST : 1);
    if (add > SHIFT_END_MIN - elapsed_min)
        add = SHIFT_END_MIN - elapsed_min;
    elapsed_min += add;
    update_weather();
    update_faults();
}

void shift_tick(void)
{
    unsigned long now;
    unsigned long secs;

    if (elapsed_min >= SHIFT_END_MIN)
        return;
    now = (unsigned long)time(0);
    secs = now - last_real;
    if (secs == 0)
        return;
    last_real = now;
    shift_tick_seconds((int)secs);
}

void shift_advance_minutes(int minutes)
{
    if (minutes <= 0)
        return;
    elapsed_min += minutes;
    if (elapsed_min > SHIFT_END_MIN)
        elapsed_min = SHIFT_END_MIN;
    update_weather();
    update_faults();
}

int shift_minutes_elapsed(void)
{
    return elapsed_min;
}

int shift_minutes_left(void)
{
    return SHIFT_END_MIN - elapsed_min;
}

int shift_is_over(void)
{
    return elapsed_min >= SHIFT_END_MIN;
}

void shift_clock_text(char *buf)
{
    int total;

    total = SHIFT_START_MIN + elapsed_min;
    if (total >= 24 * 60)
        total -= 24 * 60;
    sprintf(buf, "%02d:%02d", total / 60, total % 60);
}

int shift_night(void)
{
    return night;
}

void shift_night_text(char *buf)
{
    sprintf(buf, "YO %d/%d", night, SHIFT_NIGHTS);
}

int shift_is_last_night(void)
{
    return night >= end_night();
}

int shift_task_carried(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return 0;
    return carried[task];
}

int shift_task_worsened(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return 0;
    return worsened[task];
}

int shift_handled_total(void)
{
    return handled_total;
}

int shift_best_night_handled(void)
{
    return best_night_handled;
}

long shift_spent_total(void)
{
    return spent_total;
}

/* End the current night. Unfinished professional orders complete during
   the day, their popups are not shown, and the night's results are added
   to the campaign totals. Safe to call more than once. */
void shift_finish_night(void)
{
    int i, handled, real, st, cons_count;
    long cons_fee;
    NightReport *rep;

    if (night_finalized)
        return;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        if (order_state[i] == SHIFT_ORDER_ACTIVE)
            complete_order(i);
        if (col_state[i] == SHIFT_COL_ACTIVE)
            complete_colleague(i);
    }
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        pro_event_pending[i] = 0;
        col_event[i] = 0;
    }
    handled = 0;
    real = 0;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        if (task_def(i) < 0)
            continue;
        ++real;
        st = shift_task_status(i);
        if (st == SHIFT_TASK_DONE || st == SHIFT_TASK_HANDED ||
            st == SHIFT_TASK_PRO)
            ++handled;
    }
    handled_total += handled;
    if (handled > best_night_handled)
        best_night_handled = handled;

    /* Consequences of severe faults left untreated (0.21.0): an extra
       bill is charged from the maintenance budget and the summary
       shows what happened. */
    cons_count = 0;
    cons_fee = 0;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        int def, type, fee;
        long pay;

        def = task_def(i);
        type = consequence_for_def(def);
        if (type == SHIFT_CONS_NONE)
            continue;
        if (task_self_fixed(i) || order_state[i] == SHIFT_ORDER_DONE ||
            col_state[i] == SHIFT_COL_DONE)
            continue;
        consequence[i] = type;
        fee = consequence_fee(type);
        pay = ((long)fee <= budget_left) ? (long)fee : budget_left;
        budget_left -= pay;
        budget_spent += pay;
        ++cons_count;
        cons_fee += pay;
    }
    spent_total += budget_spent;

    /* Campaign diary (0.23.0): keep one short record of this night. */
    if (night_report_count >= 0 && night_report_count < SHIFT_NIGHTS) {
        rep = &night_reports[night_report_count];
        rep->night = night;
        rep->handled = handled;
        rep->tasks = real;
        rep->spent = budget_spent;
        rep->consequence_count = cons_count;
        rep->consequence_fee = (int)cons_fee;
        ++night_report_count;
    }
    night_finalized = 1;
}

/* Start the next night. Unfinished tasks carry over with their fault
   type, log entry and status and are marked as worsened (left untreated
   overnight). Fixed slots get the next night's template fault. Returns
   1 if a new night started. */
int shift_next_night(void)
{
    int i, def, old_status[SHIFT_TASK_COUNT], old_def[SHIFT_TASK_COUNT];

    if (!night_finalized)
        shift_finish_night();
    if (night >= end_night())
        return 0;

    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        old_status[i] = shift_task_status(i);
        old_def[i] = task_def(i);
    }

    night = night + 1;
    colleague_used = 0;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        col_state[i] = SHIFT_COL_NONE;
        col_finish[i] = -1;
        col_fee[i] = 0;
        col_event[i] = 0;
    }
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        consequence[i] = 0;
        if (old_def[i] >= 0 &&
            (old_status[i] == SHIFT_TASK_OPEN ||
             old_status[i] == SHIFT_TASK_LOGGED ||
             old_status[i] == SHIFT_TASK_HANDED)) {
            carried[i] = 1;
            worsened[i] = 1;
            report_acked[i] = 1;
        } else {
            def = night_templates[night - 1][i];
            task_defs[i] = def;
            update_title(i);
            log_opt[i] = -1;
            report_acked[i] = 0;
            order_state[i] = SHIFT_ORDER_NONE;
            order_arrive[i] = -1;
            order_finish[i] = -1;
            order_price[i] = 0;
            pro_event_pending[i] = 0;
            carried[i] = 0;
            worsened[i] = 0;
            if (def >= 0)
                apply_fault(def);
        }
    }
    for (i = 0; i < SHIFT_TASK_COUNT; ++i)
        pro_event_pending[i] = 0;
    build_report_times(night, 1);

    budget_left += shift_budget_start();
    budget_spent = 0;
    elapsed_min = 0;
    time_fast = 0;
    last_real = (unsigned long)time(0);
    night_finalized = 0;
    update_weather();

    if (heating_pump_noise() && heating_pump_running())
        next_pump_stop = PUMP_STOP_MIN;
    else
        next_pump_stop = NO_MORE_STOP;
    return 1;
}

int shift_task_count(void)
{
    return SHIFT_TASK_COUNT;
}

int shift_report_minute(int task)
{
    int def, minute;

    def = task_def(task);
    if (def < 0)
        return 0;
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return 0;
    if (report_minutes[task] > 0 || carried[task] || report_seed != 0)
        minute = report_minutes[task];
    else
        minute = defects[def].report_min;
    if (difficulty == SHIFT_DIFF_BUSY)
        minute = minute / 2;
    return minute;
}

/* Carried tasks count as arrived immediately, even if their original
   report time would be later in the night. */
int shift_task_arrived(int task)
{
    int def;

    def = task_def(task);
    if (def < 0)
        return 0;
    if (carried[task])
        return 1;
    return elapsed_min >= shift_report_minute(task);
}

int shift_active_count(void)
{
    int i, n;

    n = 0;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i)
        if (shift_task_arrived(i))
            ++n;
    return n;
}

int shift_active_task(int index)
{
    int i, n;

    n = 0;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        if (!shift_task_arrived(i))
            continue;
        if (n == index)
            return i;
        ++n;
    }
    return -1;
}

void shift_report_time_text(int task, char *buf)
{
    int def, total;

    def = task_def(task);
    if (def < 0) {
        strcpy(buf, "--:--");
        return;
    }
    total = SHIFT_START_MIN + shift_report_minute(task);
    if (total >= 24 * 60)
        total -= 24 * 60;
    sprintf(buf, "%02d:%02d", total / 60, total % 60);
}

const char *shift_report_place(int task)
{
    int def;

    def = task_def(task);
    if (def < 0)
        return "";
    return defects[def].place;
}

const char *shift_report_location(int task)
{
    int def;

    def = task_def(task);
    if (def < 0)
        return "";
    return defect_where[def];
}

const char *shift_report_tone(int task)
{
    int def;

    def = task_def(task);
    if (def < 0)
        return "";
    return defects[def].tone;
}

/* 1 when the neighbour's report (def 27) has had its call back. */
static int callback_due(int task)
{
    if (task_def(task) != 27)
        return 0;
    return elapsed_min >= shift_report_minute(task) + SHIFT_CALLBACK_DELAY;
}

const char *shift_report_line(int task, int line)
{
    int def;

    def = task_def(task);
    if (def < 0 || line < 0 || line > 1)
        return "";
    if (def == 27 && line == 1 && callback_due(task))
        return "SOITTO UUDELLEEN: NAAPURI ON KUNNOSSA.";
    return defects[def].line[line];
}

int shift_task_urgency(int task)
{
    int def;

    def = task_def(task);
    if (def < 0)
        return SHIFT_URG_NORMAL;
    return defects[def].urgency;
}

const char *shift_urgency_text(int urgency)
{
    if (urgency < 0 || urgency > SHIFT_URG_LOW)
        return "";
    return urgency_texts[urgency];
}

int shift_urgency_color(int urgency)
{
    if (urgency < 0 || urgency > SHIFT_URG_LOW)
        return 7;
    return urgency_colors[urgency];
}

int shift_pending_report(void)
{
    int i;

    for (i = SHIFT_TASK_COUNT - 1; i >= 0; --i) {
        if (!shift_task_arrived(i))
            continue;
        if (report_acked[i] == 0)
            return i;
        if (report_acked[i] == 1 && callback_due(i))
            return i;
    }
    return -1;
}

void shift_ack_report(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return;
    if (callback_due(task))
        report_acked[task] = 2;
    else if (report_acked[task] == 0)
        report_acked[task] = 1;
}

const char *shift_task_title(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return "";
    return title_buf[task];
}

int shift_log_option_count(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return 0;
    if (task_def(task) < 0)
        return 0;
    return 2;
}

const char *shift_log_option_text(int task, int opt)
{
    int def;

    if (task < 0 || task >= SHIFT_TASK_COUNT || opt < 0 || opt > 1)
        return "";
    def = task_def(task);
    if (def < 0)
        return "";
    if (def == 0) {
        if (heating_radiator_heats()) {
            if (opt == 0)
                return "PATTERI KUNNOSSA, ASUNTO 12.";
            return "PATTERIVENTTIILI AVATTU. PATTERI ALKAA LAMPETA. VALMIS.";
        }
        if (opt == 0)
            return "PATTERI KYLMA, ASUNTO 12.";
        return defects[0].log[1];
    }
    if (def == 10) {
        if (heating_pump_running()) {
            if (opt == 0)
                return "PUMPPU KAY, KAYNNISTETTY UUDELLEEN.";
            return "PUMPPU SEISOO. KAYNNISTIN PUMPUN PANEELISTA. PUMPPU KAY.";
        }
        return defects[def].log[opt];
    }
    if (def == 2) {
        if (opt == 0)
            return "PUMPPU PITAA KOLINAA.";
        if (!heating_pump_running())
            return "PUMPPU SEISOO, KAYNNISTETTY UUDELLEEN. PITAA KOLINAA. TILAA ASENTAJA.";
        return "PUMPPU PITAA KOLINAA. TILAA ASENTAJA SEURAAVAAN VUOROON.";
    }
    if (def == 14) {
        if (!heating_radiator_leak()) {
            if (opt == 0)
                return "PATTERIVENTTIILI SULJETTU, VUOTO LAKKASI.";
            return "PATTERIVENTTIILI VUOTI. SULJIN VENTTIILIN, VUOTO LAKKASI.";
        }
        if (opt == 0)
            return "PATTERIVENTTIILI VUOTAA.";
        return defects[14].log[1];
    }
    if (def == 18) {
        if (opt == 0)
            return "TARKISTUS: EI VIKAA, PATTERIT LAMPIMIA.";
        return "TARKISTUSRAPORTTI: EI VIKAA, VERKKO JA PATTERIT KUNNOSSA.";
    }
    if (def == 19) {
        if (!iv_filter_clogged()) {
            if (opt == 0)
                return "ILMANVAIHTO KUNNOSSA, SUODATIN VAIHDETTU.";
            return "SUODATIN TUKOSSA. VAIHDOIN SUODATTIMEN, ILMAVAIHTO TOIMII.";
        }
        if (opt == 0)
            return "ILMANVAIHTOKONEEN SUODATIN ON TUKOSSA.";
        return defects[19].log[1];
    }
    if (def == 20) {
        if (!heating_motor_tripped() && heating_pump_running()) {
            if (opt == 0)
                return "MOOTTORINSUOJA PALAUTETTU, PUMPPU KAY.";
            return "PUMPPU SEISOO. MOOTTORINSUOJA LAUENNUT SAHKOPAAKESKUKSESSA. PALAUTIN SUOJAN, PUMPPU KAY.";
        }
        if (opt == 0)
            return "PUMPPU SEISOO.";
        return defects[20].log[1];
    }
    if (def == 21) {
        if (!iv_fuse_blown()) {
            if (opt == 0)
                return "ILMANVAIHTO KUNNOSSA, SULAKE VAIHDETTU.";
            return "ILMANVAIHTOKONEEN SULAKE F1 PALANUT. VAIHDOIN SULAKKEEN, ILMAVAIHTO TOIMII.";
        }
        if (opt == 0)
            return "ILMANVAIHTOKONEEN SULAKE ON PALANUT.";
        return defects[21].log[1];
    }
    if (def == 23) {
        if (!heating_strainer_clogged()) {
            if (opt == 0)
                return "SIHTI PUHDISTETTU, VIRTAUS NORMAALI.";
            return "LAMMITYSVERKON SIHTI TUKOSSA. PUHDISTIN SIHIN, VIRTAUS ON NORMAALI.";
        }
        if (opt == 0)
            return "LAMMITYSVERKON SIHTI ON TUKOSSA.";
        return defects[23].log[1];
    }
    if (def == 24) {
        if (!iv_hose_loose()) {
            if (opt == 0)
                return "LETKU KIINNITETTY, PAINE-ERO 80 PA.";
            return "PAINE-EROANTURIN LETKU IRTI. KIINNITIN LETKUN, PAINE-ERO 80 PA.";
        }
        if (opt == 0)
            return "SUODATIN ON PUHDAS, ANTURIN LETKU IRTI.";
        return defects[24].log[1];
    }
    if (def == 25) {
        if (!heating_apartment_leak()) {
            if (opt == 0)
                return "PAANEVENTTIILI SULJETTU, VUOTO LAKKASI.";
            return "ASUNNON PAANEVENTTIILI VUOTI. SULJIN VENTTIILIN, VUOTO LAKKASI.";
        }
        if (opt == 0)
            return "ASUNNON PAANEVENTTIILI VUOTAA.";
        return defects[25].log[1];
    }
    if (def == 26) {
        if (heating_apt_valve_closed() == 0) {
            if (opt == 0)
                return "PATTERIVENTTIILI AVATTU, PATTERI LAMPENEE.";
            return "PATTERIVENTTIILI OLI KIINNI. AVASIN VENTTIILIN, PATTERI LAMPENEE.";
        }
        if (opt == 0)
            return "PATTERIVENTTIILI ON KIINNI.";
        return defects[26].log[1];
    }
    if (def == 27) {
        if (opt == 0)
            return "TARKISTUS: EI VIKAA, PATTERIT LAMPIMIA.";
        return defects[27].log[1];
    }
    if (def == 28) {
        if (!heating_return_wire_fault()) {
            if (opt == 0)
                return "PALUUANTURIN JOHDIN KORJATTU, SAATO TOIMII.";
            return "PALUUANTURIN JOHDINVIKA. JOHDIN KORJATTU, SAATO TOIMII.";
        }
        if (opt == 0)
            return "PALUUANTURIN PIIRI AUKI, AUTOMAATIO 0 C.";
        return defects[28].log[1];
    }
    if (def == 29) {
        if (!iv_pressure_sensor_fault()) {
            if (opt == 0)
                return "PAINE-EROANTURI VAIHDETTU, 80 PA.";
            return "PAINE-EROANTURI OLI VIALLINEN. VAIHDETTU, PAINE-ERO 80 PA.";
        }
        if (opt == 0)
            return "PAINE-EROANTURI NAYTTAA 240 PA, SUODATIN PUHDAS.";
        return defects[29].log[1];
    }
    if (def == 30) {
        if (heating_pressure_sensor_mode() != 2) {
            if (opt == 0)
                return "PAINEANTURI VAIHDETTU, PAINE 1.4 BAR.";
            return "PAINEANTURI OLI VIALLINEN. VAIHDETTU, PAINE 1.4 BAR.";
        }
        if (opt == 0)
            return "AUTOMAATIO 1.4 BAR, MITTARI 0.7 BAR.";
        return defects[30].log[1];
    }
    if (def == 31) {
        if (heating_apt_radiator_air() == 0) {
            if (opt == 0)
                return "PATTERI ILMATTU, PATTERI LAMPENEE.";
            return "PATTERISSA OLI ILMAA. ILMASIN PATTERIN, PATTERI LAMPENEE.";
        }
        if (opt == 0)
            return "PATTERI YLHAALTA KYLMAA, ILMAA PATTERISSA.";
        return defects[31].log[1];
    }
    if (def == 32) {
        if (!world_stair_lamp_burnt()) {
            if (opt == 0)
                return "LAMPPU VAIHDETTU, VALO TOIMII.";
            return "PORRASHUONEEN LAMPPU PALOI. VAIHDOIN LAMPUN, VALO SYTTYY.";
        }
        if (opt == 0)
            return "PORRASHUONEEN LAMPPU ON PIMEA.";
        return defects[32].log[1];
    }
    if (def == 33) {
        if (!heating_dhw_pump_stopped()) {
            if (opt == 0)
                return "KAYTTOVESIKIERON PUMPPU KAY, VESI KIERTAA.";
            return "KAYTTOVESIKIERON PUMPPU SEISOO. KAYNNISTIN PUMPUN, VESI KIERTAA.";
        }
        if (opt == 0)
            return "KAYTTOVESIKIERON PUMPPU SEISOO.";
        return defects[33].log[1];
    }
    if (def == 34) {
        if (!world_apt_fuse_blown()) {
            if (opt == 0)
                return "SULAKE PALAUTETTU, SAHKOT TOIMIVAT.";
            return "ASUNNON 9 SULAKE PALANUT. PALAUTIN SULAKKEEN, SAHKOT TOIMIVAT.";
        }
        if (opt == 0)
            return "ASUNNON 9 SULAKE ON PALANUT.";
        return defects[34].log[1];
    }
    if (def == 35) {
        if (opt == 0)
            return "TARKISTUS: EI VIKAA, VALO PALAA.";
        return defects[35].log[1];
    }
    return defects[def].log[opt];
}

int shift_log_option_minutes(int task, int opt)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT || opt < 0 || opt > 1)
        return 0;
    return (opt == 0) ? 1 : 3;
}

int shift_log_option_good(int task, int opt)
{
    int def;

    if (task < 0 || task >= SHIFT_TASK_COUNT || opt < 0 || opt > 1)
        return 0;
    def = task_def(task);
    if (def < 0)
        return 0;
    /* A false alarm report is closed by the check itself. */
    if (def == 18 || def == 27 || def == 35)
        return 1;
    if (opt == 1)
        return 1;
    /* A short note is enough when the task is already fixed. */
    return task_self_fixed(task);
}

void shift_log_task(int task, int opt)
{
    int minutes;

    if (task < 0 || task >= SHIFT_TASK_COUNT || opt < 0 || opt > 1)
        return;
    if (task_def(task) < 0)
        return;
    log_opt[task] = opt;
    minutes = shift_log_option_minutes(task, opt);
    shift_advance_minutes(minutes);
}

int shift_task_logged(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return 0;
    return log_opt[task] >= 0;
}

const char *shift_task_log_text(int task)
{
    if (!shift_task_logged(task))
        return "";
    return shift_log_option_text(task, log_opt[task]);
}

int shift_task_status(int task)
{
    int def;

    def = task_def(task);
    if (def < 0)
        return SHIFT_TASK_OPEN;
    if (order_state[task] == SHIFT_ORDER_DONE ||
        col_state[task] == SHIFT_COL_DONE)
        return SHIFT_TASK_PRO;
    if (task_self_fixed(task))
        return SHIFT_TASK_DONE;
    if (order_state[task] == SHIFT_ORDER_ACTIVE ||
        col_state[task] == SHIFT_COL_ACTIVE)
        return SHIFT_TASK_ORDERED;
    if (log_opt[task] < 0)
        return SHIFT_TASK_OPEN;
    /* A severe fault cannot be handed over with a log alone. */
    if (severe_def(def))
        return SHIFT_TASK_LOGGED;
    return shift_log_option_good(task, log_opt[task]) ?
           SHIFT_TASK_HANDED : SHIFT_TASK_LOGGED;
}

const char *shift_task_status_text(int task)
{
    return status_texts[shift_task_status(task)];
}

void shift_notify_pump_restarted(void)
{
    /* A noisy pump stops again after two hours. A pump that was only
       stopped by a control fault keeps running after the restart. */
    if (heating_pump_noise())
        next_pump_stop = elapsed_min + PUMP_RESTART_MIN;
    else
        next_pump_stop = NO_MORE_STOP;
}

const char *shift_pro_name(int task)
{
    int def;

    def = task_def(task);
    if (def < 0)
        return "";
    return defects[def].pro_name;
}

int shift_pro_base_price(int task)
{
    int def;

    def = task_def(task);
    if (def < 0)
        return 0;
    return defects[def].base_price;
}

int shift_pro_work_minutes(int task)
{
    int def;

    def = task_def(task);
    if (def < 0)
        return 0;
    return defects[def].work_min;
}

int shift_pro_has_good_log(int task)
{
    return task_good_log(task);
}

int shift_pro_price_now(int task)
{
    int def, price;

    def = task_def(task);
    if (def < 0)
        return 0;
    price = defects[def].base_price;
    if (!task_good_log(task))
        price += SHIFT_PRO_SEARCH_FEE;
    if (worsened[task])
        price += SHIFT_WORSENED_FEE;
    return price;
}

int shift_pro_arrive_minutes(void)
{
    if (difficulty == SHIFT_DIFF_CALM)
        return SHIFT_PRO_ARRIVE_CALM;
    if (difficulty == SHIFT_DIFF_BUSY)
        return SHIFT_PRO_ARRIVE_BUSY;
    return SHIFT_PRO_ARRIVE_MIN;
}

int shift_order_state(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return SHIFT_ORDER_NONE;
    return order_state[task];
}

int shift_order_price(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return 0;
    if (order_state[task] != SHIFT_ORDER_NONE)
        return order_price[task];
    return shift_pro_price_now(task);
}

int shift_order_arrived(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return 0;
    return order_state[task] == SHIFT_ORDER_ACTIVE &&
           elapsed_min >= order_arrive[task];
}

int shift_order_finish_minute(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT ||
        order_state[task] != SHIFT_ORDER_ACTIVE)
        return -1;
    return order_finish[task];
}

void shift_order_arrive_time_text(int task, char *buf)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT ||
        order_state[task] == SHIFT_ORDER_NONE) {
        strcpy(buf, "--:--");
        return;
    }
    minute_clock_text(order_arrive[task], buf);
}

void shift_order_finish_time_text(int task, char *buf)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT ||
        order_state[task] == SHIFT_ORDER_NONE) {
        strcpy(buf, "--:--");
        return;
    }
    minute_clock_text(order_finish[task], buf);
}

long shift_budget_spent(void)
{
    return budget_spent;
}

long shift_budget_left(void)
{
    return budget_left;
}

long shift_budget_available(void)
{
    return budget_left + budget_spent;
}

int shift_spend_tools(int cost)
{
    return shift_spend_fee(cost);
}

int shift_spend_fee(int cost)
{
    if (cost <= 0)
        return 0;
    if ((long)cost > budget_left)
        return 0;
    budget_left -= cost;
    budget_spent += cost;
    return 1;
}

int shift_order_can_order(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return 0;
    if (task_def(task) < 0)
        return 0;
    if (order_state[task] != SHIFT_ORDER_NONE ||
        col_state[task] != SHIFT_COL_NONE)
        return 0;
    if (!shift_task_arrived(task))
        return 0;
    if (task_self_fixed(task))
        return 0;
    if ((long)shift_pro_price_now(task) > budget_left)
        return 0;
    return 1;
}

int shift_order_do(int task)
{
    if (!shift_order_can_order(task))
        return 0;
    order_price[task] = shift_pro_price_now(task);
    budget_spent += order_price[task];
    budget_left -= order_price[task];
    order_arrive[task] = elapsed_min + shift_pro_arrive_minutes();
    order_finish[task] = order_arrive[task] + shift_pro_work_minutes(task);
    order_state[task] = SHIFT_ORDER_ACTIVE;
    return 1;
}

int shift_order_can_cancel(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return 0;
    return order_state[task] == SHIFT_ORDER_ACTIVE &&
           elapsed_min < order_arrive[task];
}

int shift_order_cancel(int task)
{
    if (!shift_order_can_cancel(task))
        return 0;
    budget_spent -= order_price[task];
    budget_left += order_price[task];
    order_price[task] = 0;
    order_state[task] = SHIFT_ORDER_NONE;
    order_arrive[task] = -1;
    order_finish[task] = -1;
    return 1;
}

int shift_pending_pro_event(void)
{
    int i;

    for (i = 0; i < SHIFT_TASK_COUNT; ++i)
        if (pro_event_pending[i])
            return i;
    return -1;
}

void shift_ack_pro_event(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return;
    pro_event_pending[task] = 0;
}

const char *shift_pro_event_line(int task, int line)
{
    int def;

    def = task_def(task);
    if (def < 0 || line < 0 || line > 1)
        return "";
    return defects[def].event[line];
}

/* ---- Colleague on call (0.23.0) ---------------------------------- */

int shift_colleague_limit(void)
{
    if (difficulty == SHIFT_DIFF_CALM)
        return SHIFT_COL_LIMIT_CALM;
    return 1;
}

int shift_colleague_used(void)
{
    return colleague_used;
}

int shift_colleague_price(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return 0;
    return SHIFT_COL_FEE;
}

/* The colleague handles only simple tasks the player could also do
   himself: radiator valve, pump restart, strainer, IV fuse and hose,
   filter, apartment main valve, resident's own valve, the no-fault
   checks and the small jobs of night 7. Electrical and automation
   faults that need a certificate are left to professionals. */
int shift_colleague_eligible(int task)
{
    int def;

    def = task_def(task);
    if (def < 0)
        return 0;
    if (def == 0 || def == 10 || def == 18 || def == 19 || def == 21 ||
        def == 23 || def == 24 || def == 25 || def == 26 || def == 27 ||
        def == 31 || def == 32 || def == 33 || def == 34 || def == 35)
        return 1;
    return 0;
}

int shift_colleague_can(int task)
{
    int st;

    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return 0;
    if (task_def(task) < 0)
        return 0;
    if (!shift_task_arrived(task))
        return 0;
    if (!shift_colleague_eligible(task))
        return 0;
    if (col_state[task] != SHIFT_COL_NONE)
        return 0;
    if (order_state[task] != SHIFT_ORDER_NONE)
        return 0;
    st = shift_task_status(task);
    if (st == SHIFT_TASK_DONE || st == SHIFT_TASK_HANDED ||
        st == SHIFT_TASK_PRO)
        return 0;
    if (colleague_used >= shift_colleague_limit())
        return 0;
    if ((long)SHIFT_COL_FEE > budget_left)
        return 0;
    return 1;
}

const char *shift_colleague_deny_text(int task)
{
    int st;

    if (task < 0 || task >= SHIFT_TASK_COUNT || task_def(task) < 0)
        return "";
    if (shift_colleague_can(task))
        return "";
    if (!shift_colleague_eligible(task))
        return "TYOKAVERI EI HOIDA TATA VIKAA. TILAA AMMATTILAINEN.";
    if (col_state[task] == SHIFT_COL_ACTIVE)
        return "TYOKAVERI ON JO MATKALLA.";
    if (col_state[task] == SHIFT_COL_DONE)
        return "TYOKAVERI ON JO HOITANUT TAMAN.";
    if (order_state[task] != SHIFT_ORDER_NONE)
        return "TEHTAVALLE ON JO TILATTU AMMATTILAINEN.";
    st = shift_task_status(task);
    if (st == SHIFT_TASK_DONE || st == SHIFT_TASK_HANDED ||
        st == SHIFT_TASK_PRO)
        return "TEHTAVA ON JO HOIDETTU.";
    if (!shift_task_arrived(task))
        return "ILMOITUS EI OLE VIELA TULLUT.";
    if (colleague_used >= shift_colleague_limit())
        return "TYOKAVERIN SOITOT LOPPUVAT TALTA YOLTA.";
    if ((long)SHIFT_COL_FEE > budget_left)
        return "BUDJETTI EI RIITA TYOKAVERIIN.";
    return "TYOKAVERIA EI VOI SOITTAA.";
}

int shift_colleague_do(int task)
{
    if (!shift_colleague_can(task))
        return 0;
    budget_spent += SHIFT_COL_FEE;
    budget_left -= SHIFT_COL_FEE;
    col_fee[task] = SHIFT_COL_FEE;
    col_state[task] = SHIFT_COL_ACTIVE;
    col_finish[task] = elapsed_min + SHIFT_COL_ARRIVE +
                       colleague_work_minutes(task);
    ++colleague_used;
    return 1;
}

int shift_colleague_state(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return SHIFT_COL_NONE;
    return col_state[task];
}

int shift_colleague_finish_minute(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT ||
        col_state[task] != SHIFT_COL_ACTIVE)
        return -1;
    return col_finish[task];
}

void shift_colleague_finish_text(int task, char *buf)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT ||
        col_state[task] == SHIFT_COL_NONE) {
        strcpy(buf, "--:--");
        return;
    }
    minute_clock_text(col_finish[task], buf);
}

int shift_pending_col_event(void)
{
    int i;

    for (i = 0; i < SHIFT_TASK_COUNT; ++i)
        if (col_event[i])
            return i;
    return -1;
}

void shift_ack_col_event(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return;
    col_event[task] = 0;
}

int shift_note_count(void)
{
    int i, n, st;

    n = 0;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        if (task_def(i) < 0)
            continue;
        st = shift_task_status(i);
        if (st == SHIFT_TASK_OPEN || st == SHIFT_TASK_LOGGED)
            ++n;
        if (order_state[i] == SHIFT_ORDER_ACTIVE)
            ++n;
    }
    ++n;    /* pump condition */
    if (heating_pressure_dbar() < HEATING_PRESSURE_MIN_DBAR)
        ++n;
    if (heating_supply_sensor_fault())
        ++n;
    if (heating_outdoor_sensor_fault())
        ++n;
    if (heating_dhw_sensor_fault())
        ++n;
    if (heating_valve_stuck())
        ++n;
    if (heating_return_sensor_fault())
        ++n;
    if (heating_pressure_sensor_fault())
        ++n;
    if (heating_flow_switch_fault())
        ++n;
    if (heating_supply_wire_fault())
        ++n;
    if (heating_radiator_leak())
        ++n;
    if (iv_filter_clogged())
        ++n;
    if (heating_motor_tripped())
        ++n;
    if (iv_fuse_blown())
        ++n;
    if (iv_contactor_broken())
        ++n;
    if (iv_hose_loose())
        ++n;
    if (iv_pressure_sensor_fault())
        ++n;
    if (heating_strainer_clogged())
        ++n;
    if (heating_apartment_leak())
        ++n;
    if (heating_apt_valve_closed() != 0)
        ++n;
    if (heating_apt_radiator_air() != 0)
        ++n;
    if (world_stair_lamp_burnt())
        ++n;
    if (heating_dhw_pump_stopped())
        ++n;
    if (world_apt_fuse_blown())
        ++n;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i)
        if (consequence[i] != SHIFT_CONS_NONE)
            ++n;
    if (budget_spent > 0)
        ++n;
    if (colleague_used > 0)
        ++n;
    return n;
}

const char *shift_note_text(int index)
{
    int i, n, st;

    n = 0;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        if (task_def(i) < 0)
            continue;
        st = shift_task_status(i);
        if (st == SHIFT_TASK_OPEN) {
            if (index == n) {
                if (worsened[i])
                    sprintf(text_buf,
                            "TEHTAVA %d: VIKA PAHENTUNUT, EI TOIMENPITEITA.",
                            i + 1);
                else
                    sprintf(text_buf,
                            "TEHTAVA %d: EI TOIMENPITEITA EIKA KIRJAUSTA.",
                            i + 1);
                return text_buf;
            }
            ++n;
        } else if (st == SHIFT_TASK_LOGGED) {
            if (index == n) {
                if (severe_def(task_def(i)))
                    sprintf(text_buf,
                            "TEHTAVA %d: VALITON VAARA, KIRJAUS EI RIITA.",
                            i + 1);
                else if (worsened[i])
                    sprintf(text_buf,
                            "TEHTAVA %d: VIKA PAHENTUNUT, KIRJAUS PUUTTEELLINEN.",
                            i + 1);
                else
                    sprintf(text_buf,
                            "TEHTAVA %d: KIRJAUS ON PUUTTEELLINEN.", i + 1);
                return text_buf;
            }
            ++n;
        }
        if (order_state[i] == SHIFT_ORDER_ACTIVE) {
            if (index == n) {
                sprintf(text_buf,
                        "TEHTAVA %d: ASENTAJA TILATTU, TYO KESKEN.", i + 1);
                return text_buf;
            }
            ++n;
        }
    }
    if (index == n) {
        if (!heating_pump_running())
            return "KIERTOVESIPUMPPU SEISOO. LAMMITYSVERKKO JAHTYY.";
        if (heating_pump_noise())
            return "KIERTOVESIPUMPPU KAY POIKKEAVALLA AANELLA.";
        return "KIERTOVESIPUMPPU KAY NORMAALISTI.";
    }
    ++n;
    if (heating_pressure_dbar() < HEATING_PRESSURE_MIN_DBAR) {
        if (index == n)
            return "VERKON PAINE ON ALHAALLA. LAMMONSIIRTO ON HEIKENTYNYT.";
        ++n;
    }
    if (heating_supply_sensor_fault()) {
        if (index == n) {
            if (heating_supply_sensor_mode() == 2)
                return "MENOVEDEN LAMPOTILA-ANTURI NAYTTAA 60 C.";
            return "MENOVEDEN LAMPOTILA-ANTURI NAYTTAA VIRHEELLISESTI.";
        }
        ++n;
    }
    if (heating_outdoor_sensor_fault()) {
        if (index == n) {
            if (heating_outdoor_sensor_mode() == 2)
                return "ULKOLAMPOTILA-ANTURI NAYTTAA LIIAN KYLMAA.";
            return "ULKOLAMPOTILA-ANTURI NAYTTAA VIRHEELLISESTI.";
        }
        ++n;
    }
    if (heating_dhw_sensor_fault()) {
        if (index == n) {
            if (heating_dhw_sensor_mode() == 2)
                return "KAYTTOVEDEN LAMPOTILA-ANTURI NAYTTAA LIIAN KYLMAA.";
            if (heating_dhw_sensor_mode() == 3)
                return "KAYTTOVEDEN LAMPOTILA-ANTURI NAYTTAA 45 C.";
            return "KAYTTOVEDEN LAMPOTILA-ANTURI NAYTTAA VIRHEELLISESTI.";
        }
        ++n;
    }
    if (heating_valve_stuck()) {
        if (index == n)
            return "SAATOVENTTIILI ON JUMMISSA.";
        ++n;
    }
    if (heating_return_sensor_fault()) {
        if (index == n) {
            if (heating_return_sensor_mode() == 2)
                return "PALUUVEDEN LAMPOTILA-ANTURI NAYTTAA 25 C.";
            if (heating_return_sensor_mode() == 3)
                return "PALUUVEDEN ANTURIN JOHDINVIKA: AUTOMAATIO NAYTTAA 0 C.";
            return "PALUUVEDEN LAMPOTILA-ANTURI NAYTTAA VIRHEELLISESTI.";
        }
        ++n;
    }
    if (heating_pressure_sensor_fault()) {
        if (index == n) {
            if (heating_pressure_sensor_mode() == 2)
                return "PAINEANTURI VIALLINEN: AUTOMAATIO 1.4 BAR, MITTARI 0.7 BAR.";
            return "PAINEANSIJA VIALLINEN: AUTOMAATIO 0.7 BAR, MITTARI 1.4 BAR.";
        }
        ++n;
    }
    if (heating_flow_switch_fault()) {
        if (index == n)
            return "VIRTAUSKYTKIN VIALLINEN: AUTOMAATIO NAYTTAA PUMPUN SEISOVAN.";
        ++n;
    }
    if (heating_supply_wire_fault()) {
        if (index == n)
            return "MENOVEDEN ANTURIN JOHDINVIKA: AUTOMAATIO NAYTTAA 0 C.";
        ++n;
    }
    if (heating_radiator_leak()) {
        if (index == n)
            return "PATTERIVENTTIILI VUOTAA (ASUNTO 12).";
        ++n;
    }
    if (iv_filter_clogged()) {
        if (index == n)
            return "ILMANVAIHTOKONEEN SUODATIN ON TUKOSSA.";
        ++n;
    }
    if (heating_motor_tripped()) {
        if (index == n)
            return "MOOTTORINSUOJA ON LAUENNUT SAHKOPAAKESKUKSESSA.";
        ++n;
    }
    if (iv_fuse_blown()) {
        if (index == n)
            return "ILMANVAIHTOKONEEN SULAKE ON PALANUT.";
        ++n;
    }
    if (iv_contactor_broken()) {
        if (index == n)
            return "ILMANVAIHTOKONEEN KONTAKTORI ON RIKKI.";
        ++n;
    }
    if (iv_hose_loose()) {
        if (index == n)
            return "PAINE-EROANTURIN LETKU ON IRTI.";
        ++n;
    }
    if (iv_pressure_sensor_fault()) {
        if (index == n)
            return "ILMANVAIHDON PAINE-EROANTURI ON VIALLINEN.";
        ++n;
    }
    if (heating_strainer_clogged()) {
        if (index == n)
            return "LAMMITYSVERKON SIHTI ON TUKOSSA.";
        ++n;
    }
    if (heating_apartment_leak()) {
        if (index == n)
            return "ASUNNON 4 PAANEVENTTIILI VUOTAA.";
        ++n;
    }
    if (heating_apt_valve_closed() != 0) {
        if (index == n) {
            sprintf(text_buf, "ASUNNON %d PATTERIVENTTIILI ON KIINNI.",
                    heating_apt_valve_closed());
            return text_buf;
        }
        ++n;
    }
    if (heating_apt_radiator_air() != 0) {
        if (index == n) {
            sprintf(text_buf, "ASUNNON %d PATTERISSA ON ILMAA.",
                    heating_apt_radiator_air());
            return text_buf;
        }
        ++n;
    }
    if (world_stair_lamp_burnt()) {
        if (index == n)
            return "PORRASHUONEEN LAMPPU ON PIMEA.";
        ++n;
    }
    if (heating_dhw_pump_stopped()) {
        if (index == n)
            return "KAYTTOVESIKIERON PUMPPU SEISOO.";
        ++n;
    }
    if (world_apt_fuse_blown()) {
        if (index == n)
            return "ASUNNON 9 SULAKE ON PALANUT.";
        ++n;
    }
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        if (consequence[i] == SHIFT_CONS_NONE)
            continue;
        if (index == n)
            return shift_consequence_text(i);
        ++n;
    }
    if (budget_spent > 0 && index == n) {
        sprintf(text_buf,
                "BUDJETTIA KAYTETTY %ld EUR, JALJELLA %ld EUR.",
                budget_spent, budget_left);
        return text_buf;
    }
    if (budget_spent > 0)
        ++n;
    if (colleague_used > 0 && index == n) {
        sprintf(text_buf, "TYOKAVERI KAYVI %d KERTAA, KULU %d EUR.",
                colleague_used, colleague_used * SHIFT_COL_FEE);
        return text_buf;
    }
    return 0;
}

const char *shift_consequence_text(int task)
{
    if (task < 0 || task >= SHIFT_TASK_COUNT)
        return "";
    if (consequence[task] == SHIFT_CONS_WATER)
        return "VESIVAHINKO: PATTERIVENTTIILI VUOTI, LISAKULU 150 EUR.";
    if (consequence[task] == SHIFT_CONS_SCALD)
        return "PALOVAMMAVAARA: KUUMA VESI 75 C, LISAKULU 80 EUR.";
    if (consequence[task] == SHIFT_CONS_VENT)
        return "ILMANVAIHTOKATKO: KONE SEISOO, LISAKULU 60 EUR.";
    if (consequence[task] == SHIFT_CONS_APT)
        return "VESIVAHINKO: ASUNNON VESIVUOTO, LISAKULU 200 EUR.";
    return "";
}

const char *shift_grade_text(void)
{
    int i, handled, real, st;

    handled = 0;
    real = 0;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        if (task_def(i) < 0)
            continue;
        ++real;
        st = shift_task_status(i);
        if (st == SHIFT_TASK_DONE || st == SHIFT_TASK_HANDED ||
            st == SHIFT_TASK_ORDERED || st == SHIFT_TASK_PRO)
            ++handled;
    }
    if (real > 0 && handled == real && heating_pump_running())
        return "YOVUORO HOIDETTU HYVIN.";
    if (real > 0 && handled == real)
        return "TEHTAVAT HOIDETTU. HUOMIOI JALJELLA OLEVAT VIAT.";
    return "OSA TEHTAVISTA JAETTUI AVOIMEEKSI.";
}

const char *shift_campaign_grade_text(void)
{
    int total;

    total = shift_campaign_tasks();
    if (total <= 0)
        return "";
    if (handled_total * 10 >= total * 9)
        return "KAMPANJA HOIDETTU ERINOMAISESTI.";
    if (handled_total * 10 >= total * 7)
        return "KAMPANJA HOIDETTU HYVIN.";
    if (handled_total * 10 >= total * 4)
        return "KAMPANJA MENI KOHTUULLISESTI.";
    return "KAMPANJA JAETTI LIIAN MONELTA OSIN KESKEN.";
}

/* ---- Morning feedback, assessments and night reports (0.23.0) ---- */

#define SHIFT_FEEDBACK_MAX 4
static char feedback_speaker[SHIFT_FEEDBACK_MAX][44];
static char feedback_text[SHIFT_FEEDBACK_MAX][2][52];
static int feedback_count;
static char report_note_buf[64];

static void copy_str(char *dst, int size, const char *src)
{
    strncpy(dst, src, size - 1);
    dst[size - 1] = 0;
}

static void night_counts(int *handled, int *real)
{
    int i, st;

    *handled = 0;
    *real = 0;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        if (task_def(i) < 0)
            continue;
        ++*real;
        st = shift_task_status(i);
        if (st == SHIFT_TASK_DONE || st == SHIFT_TASK_HANDED ||
            st == SHIFT_TASK_PRO)
            ++*handled;
    }
}

static void add_feedback(const char *speaker, const char *l0, const char *l1)
{
    if (feedback_count >= SHIFT_FEEDBACK_MAX)
        return;
    copy_str(feedback_speaker[feedback_count], 44, speaker);
    copy_str(feedback_text[feedback_count][0], 52, l0);
    copy_str(feedback_text[feedback_count][1], 52, l1);
    ++feedback_count;
}

static void add_feedback_for(int def, const char *l0, const char *l1)
{
    char speaker[44];

    sprintf(speaker, "%s (%s)", defects[def].place, defects[def].tone);
    add_feedback(speaker, l0, l1);
}

/* Complaint of a resident whose task was left open or only logged. */
static void complaint_words(int def, int severe_logged, char *l0, char *l1)
{
    const char *tone;

    tone = defects[def].tone;
    if (severe_logged) {
        copy_str(l0, 50, "KIRJAUS EI RIITA!");
        if (strcmp(tone, "IKAANTYNYT") == 0)
            copy_str(l1, 50, "VIKA ON YHA PAALLE, HOITAKAA.");
        else if (strcmp(tone, "VALINPITAMATON") == 0)
            copy_str(l1, 50, "NO, VIKA ON YHA PAALLE.");
        else if (strcmp(tone, "JARJESTELMA") == 0)
            copy_str(l1, 50, "HALYTYS ON YHA PAALLA.");
        else
            copy_str(l1, 50, "VIKA ON YHA PAALLE!");
        return;
    }
    if (strcmp(tone, "HYSTERINEN") == 0) {
        copy_str(l0, 50, "KUKAAN EI KAYNYT!");
        copy_str(l1, 50, "SOITAN TALOYHTIOLLE HETI.");
    } else if (strcmp(tone, "VALINPITAMATON") == 0) {
        copy_str(l0, 50, "EIKO TAALLA KAY KUKAAN?");
        copy_str(l1, 50, "NO, EIPA SIINA MITAAN.");
    } else if (strcmp(tone, "TEKNINEN") == 0) {
        copy_str(l0, 50, "VIKA ON YHA PAALLE.");
        copy_str(l1, 50, "EI TOIMENPITEITA.");
    } else if (strcmp(tone, "IKAANTYNYT") == 0) {
        copy_str(l0, 50, "KUKAAN EI KAYNYT.");
        copy_str(l1, 50, "EIKO TAALLA KAY KETAAN?");
    } else if (strcmp(tone, "JARJESTELMA") == 0) {
        copy_str(l0, 50, "HALYTYS JAI AVOIMEKSI.");
        copy_str(l1, 50, "KUKAAN EI KUITANNUT.");
    } else if (strcmp(tone, "NAAPURI") == 0) {
        copy_str(l0, 50, "NAAPURI ODOTTAA YHA.");
        copy_str(l1, 50, "SOITTAKAA TAKAISIN.");
    } else if (strcmp(tone, "ASUKAS ITSE") == 0) {
        copy_str(l0, 50, "OLISIN ITSE AVANNUT VENTTIILIN.");
        copy_str(l1, 50, "KUKAAN EI KAYNYT.");
    } else if (strcmp(tone, "PUHELIAS") == 0) {
        copy_str(l0, 50, "NO NIIN, EIPA TULLUT KUKAAN.");
        copy_str(l1, 50, "KERROIN TASTA JO EILEN, EIKA KUULUNUT.");
    } else {
        copy_str(l0, 50, "KUKAAN EI KAYNYT.");
        copy_str(l1, 50, "ASIA JAI HOITAMATTA.");
    }
}

/* Thank-you of a resident whose task was handled. */
static char thank_l0_buf[52];
static char thank_l1_buf[52];
static int thank_words(int task, int def, int status)
{
    const char *tone;

    tone = defects[def].tone;
    if (status == SHIFT_TASK_HANDED) {
        if (def == 18 || def == 27 || def == 35) {
            copy_str(thank_l0_buf, 50, "KIITOS TARKISTUKSESTA.");
            copy_str(thank_l1_buf, 50, "EI TURHAA KAYNTIA.");
        } else {
            copy_str(thank_l0_buf, 50, "KIITOS KIRJAUKSESTA.");
            copy_str(thank_l1_buf, 50, "ASIA ON TIEDOSSA.");
        }
        return 1;
    }
    if (status == SHIFT_TASK_PRO) {
        if (col_state[task] == SHIFT_COL_DONE)
            copy_str(thank_l0_buf, 50, "TYOKAVERI KAYVI. KIITOS!");
        else
            copy_str(thank_l0_buf, 50, "ASENTAJA KAYVI. KIITOS!");
        if (strcmp(tone, "PUHELIAS") == 0)
            copy_str(thank_l1_buf, 50, "KERROIN TASTA JO KAIKILLE.");
        else if (strcmp(tone, "HYSTERINEN") == 0)
            copy_str(thank_l1_buf, 50, "OLIN JO HUKASSA.");
        else
            copy_str(thank_l1_buf, 50, "ASIA ON KUNNOSSA.");
        return 1;
    }
    if (strcmp(tone, "HYSTERINEN") == 0) {
        copy_str(thank_l0_buf, 50, "VIHDOIN! KIITOS!");
        copy_str(thank_l1_buf, 50, "OLIN JO HUKASSA.");
    } else if (strcmp(tone, "VALINPITAMATON") == 0) {
        copy_str(thank_l0_buf, 50, "KIITOS, EIPA SIINA MITAAN.");
        copy_str(thank_l1_buf, 50, "HYVA KUN HOITUI.");
    } else if (strcmp(tone, "TEKNINEN") == 0) {
        copy_str(thank_l0_buf, 50, "KIITOS.");
        copy_str(thank_l1_buf, 50, "ASIA ON KUNNOSSA.");
    } else if (strcmp(tone, "IKAANTYNYT") == 0) {
        copy_str(thank_l0_buf, 50, "KIITOS.");
        copy_str(thank_l1_buf, 50, "OLI JO AIKA HOITAA.");
    } else if (strcmp(tone, "JARJESTELMA") == 0) {
        copy_str(thank_l0_buf, 50, "KUITTAUS VASTAANOTETTU.");
        copy_str(thank_l1_buf, 50, "KAYTTO PALAA NORMAALIKSI.");
    } else if (strcmp(tone, "NAAPURI") == 0) {
        copy_str(thank_l0_buf, 50, "KIITOS SOITOSTA.");
        copy_str(thank_l1_buf, 50, "KERROIN NAAPURILLE.");
    } else if (strcmp(tone, "ASUKAS ITSE") == 0) {
        copy_str(thank_l0_buf, 50, "NO NYT SE TOIMII. KIITOS.");
        copy_str(thank_l1_buf, 50, "OLISIN ITSE KAI KATSONUT.");
    } else if (strcmp(tone, "PUHELIAS") == 0) {
        copy_str(thank_l0_buf, 50, "KIITOS! SAIN VIHDOIN RAUHAN.");
        copy_str(thank_l1_buf, 50, "KERROIN TASTA JO KAIKILLE.");
    } else {
        copy_str(thank_l0_buf, 50, "KIITOS.");
        copy_str(thank_l1_buf, 50, "ASIA ON KUNNOSSA.");
    }
    return 1;
}

static void build_feedback(void)
{
    int i, def, st, pass;
    char l0[52], l1[52];

    feedback_count = 0;
    /* Priority: extra bills first, then open complaints, then thanks,
       so the biggest consequences are never crowded out by minor
       complaints when the list is limited to four comments. */
    for (pass = 0; pass < 3 && feedback_count < SHIFT_FEEDBACK_MAX; ++pass) {
        for (i = 0; i < SHIFT_TASK_COUNT &&
                    feedback_count < SHIFT_FEEDBACK_MAX; ++i) {
            def = task_def(i);
            if (def < 0)
                continue;
            st = shift_task_status(i);
            if (pass == 0) {
                if (consequence[i] == SHIFT_CONS_NONE)
                    continue;
                copy_str(l0, 50, "KUKAAN EI KAYNYT!");
                if (consequence[i] == SHIFT_CONS_WATER)
                    copy_str(l1, 50, "VESIVAHINKO, LISALASKU 150 EUR.");
                else if (consequence[i] == SHIFT_CONS_SCALD)
                    copy_str(l1, 50, "PALOVAMMAVAARA, LISALASKU 80 EUR.");
                else if (consequence[i] == SHIFT_CONS_VENT)
                    copy_str(l1, 50, "ILMANVAIHTOKATKO, LISALASKU 60 EUR.");
                else
                    copy_str(l1, 50, "VESIVAHINKO, LISALASKU 200 EUR.");
                add_feedback_for(def, l0, l1);
            } else if (pass == 1) {
                if (consequence[i] != SHIFT_CONS_NONE)
                    continue;
                if (st != SHIFT_TASK_OPEN && st != SHIFT_TASK_LOGGED)
                    continue;
                complaint_words(def, severe_def(def), l0, l1);
                add_feedback_for(def, l0, l1);
            } else if (st == SHIFT_TASK_DONE || st == SHIFT_TASK_HANDED ||
                       st == SHIFT_TASK_PRO) {
                thank_words(i, def, st);
                add_feedback_for(def, thank_l0_buf, thank_l1_buf);
            }
        }
    }
    if (feedback_count == 0)
        add_feedback("TALOYHTIO", "YOVUORO PAATTYI.",
                     "EI ILMOITUKSIA. RAUHALLINEN YO.");
}

int shift_feedback_count(void)
{
    build_feedback();
    return feedback_count;
}

const char *shift_feedback_speaker(int index)
{
    build_feedback();
    if (index < 0 || index >= feedback_count)
        return "";
    return feedback_speaker[index];
}

const char *shift_feedback_line(int index, int line)
{
    build_feedback();
    if (index < 0 || index >= feedback_count || line < 0 || line > 1)
        return "";
    return feedback_text[index][line];
}

/* Verbal assessments derived from real events. No separate score. */
const char *shift_satisfaction_text(void)
{
    int handled, real;

    night_counts(&handled, &real);
    if (real == 0)
        return "EI ILMOITUKSIA";
    if (handled >= real)
        return "KIITTELEVIA";
    if (handled == 0)
        return "VALITTAVIA";
    if ((real - handled) * 2 <= handled)
        return "TYYTYVAISIA";
    if (handled * 2 >= real)
        return "KAHDEN VAILILLA";
    return "VALITTAVIA";
}

const char *shift_condition_text(void)
{
    int i, handled, real, cons;

    night_counts(&handled, &real);
    cons = 0;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i)
        if (consequence[i] != SHIFT_CONS_NONE)
            ++cons;
    if (cons > 0)
        return "HEIKENTYNYT";
    if (!heating_pump_running())
        return "VALTTAVA";
    if (handled >= real)
        return "HYVA";
    if (handled * 2 >= real)
        return "VALTTAVA";
    return "HEIKENTYNYT";
}

const char *shift_campaign_satisfaction_text(void)
{
    int total;

    total = shift_campaign_tasks();
    if (total <= 0)
        return "";
    if (handled_total >= total)
        return "KIITTELEVIA";
    if (handled_total == 0)
        return "VALITTAVIA";
    if ((total - handled_total) * 2 <= handled_total)
        return "TYYTYVAISIA";
    if (handled_total * 2 >= total)
        return "KAHDEN VAILILLA";
    return "VALITTAVIA";
}

const char *shift_campaign_condition_text(void)
{
    int total;

    total = shift_campaign_tasks();
    if (total <= 0)
        return "";
    if (handled_total * 10 >= total * 9)
        return "HYVA";
    if (handled_total * 10 >= total * 7)
        return "VALTTAVA";
    return "HEIKENTYNYT";
}

int shift_report_count(void)
{
    return night_report_count;
}

const NightReport *shift_night_report(int index)
{
    if (index < 0 || index >= night_report_count)
        return 0;
    return &night_reports[index];
}

const char *shift_report_grade_text(const NightReport *report)
{
    if (report == 0)
        return "";
    if (report->handled >= report->tasks && report->consequence_count == 0)
        return "HYVA YO";
    if (report->consequence_count > 0)
        return "LISALASKUJA";
    if (report->handled * 2 >= report->tasks)
        return "KOHTALAINEN YO";
    return "HEIKKO YO";
}

const char *shift_report_note_text(const NightReport *report)
{
    if (report == 0)
        return "";
    if (report->consequence_count > 0)
        sprintf(report_note_buf, "LISALASKUJA %d, YHTEENSA %d EUR.",
                report->consequence_count, report->consequence_fee);
    else if (report->handled >= report->tasks)
        strcpy(report_note_buf, "KAIKKI TEHTAVAT HOIDETTU.");
    else if (report->handled == 0)
        strcpy(report_note_buf, "EI YHTAAN TEHTAVAA HOIDETTU.");
    else
        sprintf(report_note_buf, "%d TEHTAVAA JAETTI KESKEN.",
                report->tasks - report->handled);
    return report_note_buf;
}

void shift_get_state(ShiftState *state)
{
    int i;

    if (state == 0)
        return;
    state->night = night;
    state->elapsed_min = elapsed_min;
    state->next_pump_stop = next_pump_stop;
    state->budget_left = budget_left;
    state->budget_spent = budget_spent;
    state->spent_total = spent_total;
    state->handled_total = handled_total;
    state->difficulty = difficulty;
    state->best_night_handled = best_night_handled;
    state->start_night = start_night;
    state->seed = report_seed;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        state->defs[i] = task_defs[i];
        state->log_opt[i] = log_opt[i];
        state->report_acked[i] = report_acked[i];
        state->report_min[i] = report_minutes[i];
        state->order_state[i] = order_state[i];
        state->order_arrive[i] = order_arrive[i];
        state->order_finish[i] = order_finish[i];
        state->order_price[i] = order_price[i];
        state->pro_event_pending[i] = pro_event_pending[i];
        state->carried[i] = carried[i];
        state->worsened[i] = worsened[i];
        state->consequence[i] = consequence[i];
    }
    state->challenge = challenge;
    state->night_report_count = night_report_count;
    for (i = 0; i < SHIFT_NIGHTS; ++i)
        state->reports[i] = night_reports[i];
    state->colleague_used = colleague_used;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        state->col_state[i] = col_state[i];
        state->col_finish[i] = col_finish[i];
        state->col_fee[i] = col_fee[i];
        state->col_event[i] = col_event[i];
    }
}

int shift_set_state(const ShiftState *state)
{
    int i, j, missing_times;

    if (state == 0)
        return 0;
    if (state->night < 1 || state->night > SHIFT_NIGHTS)
        return 0;
    if (state->start_night < 1 || state->start_night > SHIFT_NIGHTS)
        return 0;
    if (state->seed > SHIFT_SEED_MAX)
        return 0;
    if (state->elapsed_min < 0 || state->elapsed_min > SHIFT_ELAPSED_MAX)
        return 0;
    if (state->next_pump_stop < 0 || state->next_pump_stop > NO_MORE_STOP)
        return 0;
    if (state->budget_left < 0 || state->budget_left > 100000L)
        return 0;
    if (state->budget_spent < 0 || state->budget_spent > 100000L)
        return 0;
    if (state->spent_total < 0 || state->spent_total > 100000L)
        return 0;
    if (state->difficulty < 0 || state->difficulty >= SHIFT_DIFF_COUNT)
        return 0;
    if (state->best_night_handled < 0 ||
        state->best_night_handled > SHIFT_TASK_COUNT)
        return 0;
    if (state->handled_total < 0 ||
        state->handled_total > SHIFT_CAMPAIGN_TASKS)
        return 0;
    if (state->challenge < 0 || state->challenge > SHIFT_CH_COUNT)
        return 0;
    if (state->night_report_count < 0 ||
        state->night_report_count > SHIFT_NIGHTS)
        return 0;
    for (i = 0; i < state->night_report_count; ++i) {
        if (state->reports[i].night < 1 ||
            state->reports[i].night > SHIFT_NIGHTS)
            return 0;
        if (state->reports[i].handled < 0 ||
            state->reports[i].handled > SHIFT_TASK_COUNT)
            return 0;
        if (state->reports[i].tasks < 0 ||
            state->reports[i].tasks > SHIFT_TASK_COUNT)
            return 0;
        if (state->reports[i].spent < 0 ||
            state->reports[i].spent > 100000L)
            return 0;
        if (state->reports[i].consequence_count < 0 ||
            state->reports[i].consequence_count > SHIFT_TASK_COUNT)
            return 0;
        if (state->reports[i].consequence_fee < 0 ||
            state->reports[i].consequence_fee > 10000)
            return 0;
    }
    if (state->colleague_used < 0 ||
        state->colleague_used > SHIFT_COL_LIMIT_CALM)
        return 0;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        if (state->defs[i] < SHIFT_DEF_NONE ||
            state->defs[i] >= SHIFT_DEF_COUNT)
            return 0;
        if (state->defs[i] < 0)
            continue;
        for (j = i + 1; j < SHIFT_TASK_COUNT; ++j)
            if (state->defs[i] == state->defs[j])
                return 0;
    }
    missing_times = 0;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        if (state->log_opt[i] < -1 || state->log_opt[i] > 1)
            return 0;
        if (state->report_acked[i] < 0 || state->report_acked[i] > 2)
            return 0;
        if (state->report_min[i] < -1 ||
            state->report_min[i] > SHIFT_ELAPSED_MAX)
            return 0;
        if (state->report_min[i] < 0)
            missing_times = 1;
        if (state->consequence[i] < SHIFT_CONS_NONE ||
            state->consequence[i] > SHIFT_CONS_APT)
            return 0;
        if (state->order_state[i] < SHIFT_ORDER_NONE ||
            state->order_state[i] > SHIFT_ORDER_DONE)
            return 0;
        if (state->order_arrive[i] < -1 || state->order_arrive[i] > 30000)
            return 0;
        if (state->order_finish[i] < -1 || state->order_finish[i] > 30000)
            return 0;
        if (state->order_price[i] < 0 || state->order_price[i] > 1000)
            return 0;
        if (state->pro_event_pending[i] < 0 ||
            state->pro_event_pending[i] > 1)
            return 0;
        if (state->carried[i] < 0 || state->carried[i] > 1)
            return 0;
        if (state->worsened[i] < 0 || state->worsened[i] > 1)
            return 0;
        if (state->col_state[i] < SHIFT_COL_NONE ||
            state->col_state[i] > SHIFT_COL_DONE)
            return 0;
        if (state->col_finish[i] < -1 || state->col_finish[i] > 30000)
            return 0;
        if (state->col_fee[i] < 0 || state->col_fee[i] > 1000)
            return 0;
        if (state->col_event[i] < 0 || state->col_event[i] > 1)
            return 0;
    }

    night = state->night;
    elapsed_min = state->elapsed_min;
    next_pump_stop = state->next_pump_stop;
    budget_left = state->budget_left;
    budget_spent = state->budget_spent;
    spent_total = state->spent_total;
    handled_total = state->handled_total;
    difficulty = state->difficulty;
    best_night_handled = state->best_night_handled;
    start_night = state->start_night;
    report_seed = state->seed;
    challenge = state->challenge;
    night_report_count = state->night_report_count;
    for (i = 0; i < SHIFT_NIGHTS; ++i)
        night_reports[i] = state->reports[i];
    colleague_used = state->colleague_used;
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        col_state[i] = state->col_state[i];
        col_finish[i] = state->col_finish[i];
        col_fee[i] = state->col_fee[i];
        col_event[i] = state->col_event[i];
        task_defs[i] = state->defs[i];
        log_opt[i] = state->log_opt[i];
        report_acked[i] = state->report_acked[i];
        report_minutes[i] = state->report_min[i];
        order_state[i] = state->order_state[i];
        order_arrive[i] = state->order_arrive[i];
        order_finish[i] = state->order_finish[i];
        order_price[i] = state->order_price[i];
        pro_event_pending[i] = state->pro_event_pending[i];
        carried[i] = state->carried[i];
        worsened[i] = state->worsened[i];
        consequence[i] = state->consequence[i];
    }
    if (missing_times) {
        if (report_seed != 0) {
            build_report_times(night, 0);
        } else {
            for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
                j = task_def(i);
                report_minutes[i] = (j >= 0) ? defects[j].report_min : 0;
            }
        }
    }
    update_all_titles();
    update_weather();
    night_finalized = 0;
    time_fast = 0;
    last_real = (unsigned long)time(0);
    return 1;
}
