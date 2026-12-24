# AI-agentin pelitestaus – Huoltomies – Yövuoro

Tila: käytössä 2026-12-23 versiosta 0.17.0 alkaen (moduuli
`script.c/script.h`). Tämä muistio kertoo, miten agentti testaa pelin
oikeaa pelisilmukkaa itsenäisesti DOSBox-Stagingissa ilman ihmisen
näppäilyjä.

## Periaate

Peli käynnistyy tavallisesti aloitusvalikkoon. Komento

```
HUOLTO.EXE play SMOKE.TXT
```

lukee skriptitiedoston ja syöttää sen komennot pelisilmukan
näppäin- ja kuvapiiriin (`script_read_key`). Skripti voi odottaa
kuvia, painaa näppäimiä, siirtää kelloa, ottaa kuvakaappauksia,
kirjoittaa tilan tiedostoon ja tarkistaa pelin tilan.

Skriptitilassa **seinäkello ei juokse**. Aika ei kulu siitä, että
emulaattori on hidas; aikaa siirretään vain `ADVANCE`-komennolla ja
pelin omilla toimilla (kirjaus, tilaus). Siksi popupit ja
ilmoitukset eivät avaudu yllättäen kesken liikkeen ja ajot ovat
toistettavia.

Skripti ja sen kirjoittamat tiedostot käyttävät DOSin 8.3-nimiä
(esim. `SMOKE.TXT`, `PLAY.LOG`, `SHOT1.RAW`, `OUT1.TXT`).

## Ajaminen

```
cd HUOLTOMIES
make WATCOM=/tmp/owsnap
mkdir -p /tmp/playtest
cp build/HUOLTO.EXE scripts/SMOKE.TXT scripts/LOAD.TXT /tmp/playtest/
cd /tmp/playtest
SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy \
  /tmp/dbx/dosbox-staging-linux-x86_64-0.83.1-8888e/dosbox \
  -noprimaryconf -nolocalconf -exit \
  -c "mount c ." -c "c:" -c "HUOLTO.EXE play SMOKE.TXT > OUT1.TXT"
```

- `PLAY.LOG` syntyy skriptin aikana ja päättyy aina riveihin
  `CHECKS n FAILED m` ja `RESULT OK` (tai `FAIL`).
- Pelin tuloste kertoo `HUOLTO.EXE 0.17.0 - playtest OK` tai
  `playtest FAILED` (tarvitaan `> OUT.TXT`, koska VGA-tila ei näytä
  tekstiä).
- Palautuskoodi on 0, jos kaikki CHECKit menivät läpi ja skripti
  päättyi normaalisti; muuten 1.
- `SMOKE.TXT` luo tallennuksen `HUOLTO.SAV`; `LOAD.TXT` lukee sen.
  Aja LOAD vasta SMOKEn jälkeen samassa hakemistossa. Poista vanha
  `HUOLTO.SAV` ennen SMOKEa, jos haluat testata uuden pelin alusta.
- Skriptin loppuessa kesken tai `QUIT`-komennolla peli sulkeutuu
  siististi ja kirjoittaa yhteenvedon lokiin.

## Skriptikomennot

| Komento | Merkitys |
| --- | --- |
| `WAIT n` | Odottaa `n` pelisilmukan kuvaa (ei sekunteja). |
| `KEY näppäin` | Painaa näppäintä kerran. Näppäimet: `UP`, `DOWN`, `LEFT`, `RIGHT`, `ENTER`, `ESC` tai yksi kirjain (esim. `M`, `K`, `I`, `L`, `F`, `E`). |
| `HOLD näppäin n` | Pitää näppäintä pohjassa `n` kuvaa (esim. `HOLD DOWN 40`). |
| `SHIFT ON` / `SHIFT OFF` | Kytkee Shift-pikaliikkumisen (4x) päälle/pois. |
| `ADVANCE n` | Siirtää pelikelloa `n` minuuttia (`shift_advance_minutes`). Ilmoitukset ja ajastukset päivittyvät. |
| `SHOT tiedosto` | Tallentaa näytön RAW-kuvana (VGA 640 x 480, esim. `SHOT S1.RAW`). |
| `DUMP tiedosto` | Kirjoittaa pelin tilan tekstinä (esim. `DUMP S2.TXT`). |
| `CHECK kenttä arvo` | Tarkistaa, että kentän arvo on `arvo`; tulos kirjataan PLAY.LOGiin. |
| `QUIT` | Päättää skriptin ja sulkee pelin siististi. |

Tyhjä rivi ja rivit, jotka alkavat `#`- tai `;`-merkillä, ohitetaan.
Tuntematon komento, huono KEY/HOLD/ADVANCE-rivi tai tuntematon
CHECK-kenttä merkitään virheeksi ja tulokseksi tulee FAIL.

## CHECK-kentät

| Kenttä | Arvo |
| --- | --- |
| `NIGHT` | Yönumero 1–3. |
| `ELAPSED` | Kulunut aika minuutteina yön alusta. |
| `ROOM` | Huoneen numero 0–23. |
| `PLAYER_X`, `PLAYER_Y` | Pelaajan sijainti pikseleinä. |
| `HANDLED_TOTAL` (tai `HANDLED`) | Koko kampanjan hoidetut tehtävät. |
| `BUDGET_LEFT`, `BUDGET_SPENT`, `BUDGET_AVAILABLE` | Yön budjettiluvut euroina. |
| `SPENT_TOTAL` | Koko kampanjan kulut euroina. |
| `SAVE_VALID` | 0/1: onko ehjä HUOLTO.SAV olemassa. |
| `SAVE_NIGHT` | Tallennuksen yönumero. |
| `PUMP_RUNNING`, `PUMP_NOISE` | Pumpun käynti ja kolinavika 0/1. |
| `RADIATOR_OPEN` | Patteriventtiili auki 0/1. |
| `VALVE_STUCK` | Säätöventtiili jumissa 0/1. |
| `SUPPLY_SENSOR_FAULT`, `SUPPLY_MODE` | Menoanturin vika 0/1 ja tila 0–2. |
| `RETURN_SENSOR_FAULT`, `RETURN_MODE` | Paluuvesianturin vika 0/1 ja tila 0–2. |
| `OUTDOOR_SENSOR_FAULT`, `OUTDOOR_MODE` | Ulkoanturin vika 0/1 ja tila 0–2. |
| `DHW_SENSOR_FAULT`, `DHW_MODE` | Käyttövesianturin vika 0/1 ja tila 0–3. |
| `DHW_TEMP`, `AUTO_DHW_TEMP` | Todellinen ja automaation käyttövesilukema. |
| `ACTIVE` | Aktiivisten (ei hoidettujen) tehtävien määrä. |
| `TASK0`–`TASK5` | Tehtäväpaikan tila: 0 = kesken, 1 = hoidettu, 2 = luovutettu/odottaa. |
| `CARRIED0`–`CARRIED5` | Onko tehtävä siirtynyt edelliseltä yöltä (0/1). |

## DUMP-tiedoston sisältö

`DUMP` kirjoittaa (pääosin rivi per tieto):

```
HUOLTO PLAYTEST STATE
NIGHT 1
TIME 22:00
ELAPSED 0
ROOM 20
ROOM_NAME ...
PLAYER x y suunta
HANDLED_TOTAL 0
BUDGET_LEFT 1000
BUDGET_SPENT 0
BUDGET_AVAILABLE 1000
SPENT_TOTAL 0
SAVE_VALID 1
SAVE_NIGHT 1
TASK i tila kirjattu siirretty tilaus
HEAT PUMP 1 NOISE 0 RADIATOR 1 VALVE_STUCK 0
HEAT SENSORS SUPPLY 0/0 RETURN 0/0 OUTDOOR 0 DHW 0
DHW 58 AUTO_DHW 58
```

TASK-rivin kentät ovat järjestyksessä: paikka 0–5, tila, kirjattu
0/1, siirretty 0/1 ja tilauksen tila 0–2.

## Esimerkki: SMOKE.TXT

```
WAIT 10
CHECK SAVE_VALID 0
KEY ENTER
WAIT 10
CHECK ROOM 20
CHECK NIGHT 1
CHECK SAVE_VALID 1
CHECK SAVE_NIGHT 1
SHOT S1.RAW
SHIFT ON
HOLD DOWN 40
WAIT 10
SHIFT OFF
CHECK PLAYER_Y 328
KEY ENTER
WAIT 10
CHECK ROOM 19
DUMP S2.TXT
SHOT S2.RAW
KEY M
WAIT 10
SHOT S3.RAW
KEY ESC
WAIT 10
KEY K
WAIT 10
SHOT S4.RAW
KEY ESC
WAIT 10
KEY ESC
WAIT 10
SHOT S5.RAW
KEY DOWN
KEY DOWN
KEY ENTER
WAIT 10
SHOT S6.RAW
CHECK SAVE_VALID 1
CHECK SAVE_NIGHT 1
QUIT
```

`LOAD.TXT` puolestaan käynnistyy aloitusvalikkoon, valitsee JATKA
PELIA, tarkistaa tallennuksen ja huoneen, ottaa kuvan ja kirjoittaa
tilan (`T1.TXT`).

## Varmistetut tulokset 0.17.0:ssa

- `HUOLTO.EXE test`: `TEST OK`, rivit `TEST save=1` ja
  `TEST nights=1`.
- `SMOKE.TXT`: `CHECKS 9 FAILED 0`, `RESULT OK` (uusi peli,
  automaattitallennus, liikkuminen, ovi kellariin, tehtävälista,
  huoltokirja, Esc-valikko, tallentaako tallennus edelleen).
- `LOAD.TXT`: `CHECKS 4 FAILED 0`, `RESULT OK` (tallennuksen
  lataus aloitusvalikosta).
- Kuvat `S0.RAW`–`S6.RAW` ja `T0.RAW`–`T1.RAW` tallentuivat.
  Tarkistetut kuvat: S1 (puhelinilmoitus), S2 (lämmönjakohuone,
  hahmo oven edessä), S3 (tehtävälista).
- `HUOLTO.EXE shots`: `SHOTS OK` (57 kuvaa, SHOT1–SHOT57).

## Rajoitukset ja jatko

- Skripti ei testaa oikean ajan kulumista (seinäkello on pysäytetty)
  eikä ääniä. Äänet ja ulkoasu on tarkistettava erikseen.
- Kuvien visuaalinen laatu (tekstien päällekkäisyys, asettelu,
  värit) pitää tarkistaa silmin RAW-kuvista.
- Skripti liikkuu ruudukossa näppäinkomennoilla ja voi jäädä
  törmäykseen; reitit kannattaa pitää lyhyinä ja tarkistaa
  DUMP-tiedostosta.
- Skripti ei pysty valitsemaan hiirellä eikä testaamaan koko
  kampanjaa pelaamalla läpi (18 tehtävää); logiikka testataan
  `HUOLTO.EXE test` -ajossa ja näkymät `shots`-ajossa.
- `SHOT`-kuvat ovat raakaa VGA-muistia; ne muunnetaan PNG:ksi
  erillisellä työkalulla (esim. `raw2png.py`), jota ei ole
  projektin tiedostoissa.
- Jatkossa skriptiin voi lisätä komentoja (esim. hiiren liike,
  valikon valinta suoraan, usean tehtävän automaattinen hoito).
