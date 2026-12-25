# AI-agentin pelitestaus – Huoltomies – Yövuoro

Tila: käytössä 2026-12-23 versiosta 0.17.0 alkaen (moduuli
`script.c/script.h`); päivitetty 0.22.0:aan 2026-12-24. Tämä muistio
kertoo, miten agentti testaa pelin oikeaa pelisilmukkaa itsenäisesti
DOSBox-Stagingissa ilman ihmisen näppäilyjä.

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
- Pelin tuloste kertoo `HUOLTO.EXE 0.22.0 - playtest OK` tai
  `playtest FAILED` (tarvitaan `> OUT.TXT`, koska VGA-tila ei näytä
  tekstiä).
  (Versiossa 0.22.0 tuloste sanoo `HUOLTO.EXE 0.22.0 - playtest OK`.)
- Palautuskoodi on 0, jos kaikki CHECKit menivät läpi ja skripti
  päättyi normaalisti; muuten 1.
- `SMOKE.TXT` valitsee uuden pelin (KIIREINEN, tallennuspaikka 2,
  siemen 4242) ja tallentaa tiedostoon `HUOLTO1.SAV` (varmuuskopio
  `HUOLTO1.BAK`);
  `LOAD.TXT` lukee sen. Aja LOAD vasta SMOKEn jälkeen samassa
  hakemistossa. Poista vanhat `HUOLTO.SAV`, `HUOLTO1.SAV`,
  `HUOLTO2.SAV` ja niiden `.BAK`/`.TMP`-tiedostot ennen SMOKEa, jos
  haluat testata uuden pelin alusta.
- Skriptin loppuessa kesken tai `QUIT`-komennolla peli sulkeutuu
  siististi ja kirjoittaa yhteenvedon lokiin.

## Skriptikomennot

| Komento | Merkitys |
| --- | --- |
| `WAIT n` | Odottaa `n` pelisilmukan kuvaa (ei sekunteja). |
| `KEY näppäin` | Painaa näppäintä kerran. Näppäimet: `UP`, `DOWN`, `LEFT`, `RIGHT`, `ENTER`, `ESC` tai yksi kirjain (esim. `M`, `K`, `I`, `L`, `F`, `H`, `E`). |
| `HOLD näppäin n` | Pitää näppäintä pohjassa `n` kuvaa (esim. `HOLD DOWN 40`). |
| `SHIFT ON` / `SHIFT OFF` | Kytkee Shift-pikaliikkumisen (4x) päälle/pois. |
| `ADVANCE n` | Siirtää pelikelloa `n` minuuttia (`shift_advance_minutes`). Ilmoitukset ja ajastukset päivittyvät. (Toimi oikein 0.21.0:n korjauksesta alkaen; aiemmin arvo luettiin väärästä kentästä ja oli 0.) |
| `DIFF n` | Asettaa vaikeustason seuraavaa uutta peliä varten (0 = rauhallinen, 1 = tavallinen, 2 = kiireinen). |
| `MUTE 0` / `MUTE 1` | Asettaa äänet päälle (0) tai mykiksi (1) suoraan. |
| `VOLUME n` | Äänenvoimakkuus: 0 = hiljainen, 1 = normaali, 2 = kova (0.21.0). |
| `SEED n` | Ilmoitusaikojen siemen. 0 = kiinteät vanhat ajat, > 0 = siemenen mukaiset ajat (0.21.0). |
| `SHOT tiedosto` | Tallentaa näytön RAW-kuvana (VGA 640 x 480, esim. `SHOT S1.RAW`). |
| `DUMP tiedosto` | Kirjoittaa pelin tilan tekstinä (esim. `DUMP S2.TXT`). |
| `CHECK kenttä arvo` | Tarkistaa, että kentän arvo on `arvo`; tulos kirjataan PLAY.LOGiin. |
| `QUIT` | Päättää skriptin ja sulkee pelin siististi. |

Tyhjä rivi ja rivit, jotka alkavat `#`- tai `;`-merkillä, ohitetaan.
Tuntematon komento, huono KEY/HOLD/ADVANCE/DIFF/MUTE-rivi tai
tuntematon CHECK-kenttä merkitään virheeksi ja tulokseksi tulee FAIL.

## CHECK-kentät

| Kenttä | Arvo |
| --- | --- |
| `NIGHT` | Yönumero 1–6. |
| `ELAPSED` | Kulunut aika minuutteina yön alusta. |
| `ROOM` | Huoneen numero 0–23. |
| `PLAYER_X`, `PLAYER_Y` | Pelaajan sijainti pikseleinä. |
| `HANDLED_TOTAL` (tai `HANDLED`) | Koko kampanjan hoidetut tehtävät. |
| `BEST_NIGHT` | Parhaan yön hoidettujen tehtävien määrä (0.20.0). |
| `DIFFICULTY` | Vaikeustaso 0 = rauhallinen, 1 = tavallinen, 2 = kiireinen. |
| `MUTED` | Äänet mykistetty 0/1. |
| `VOLUME` | Äänenvoimakkuus 0 = hiljainen, 1 = normaali, 2 = kova (0.21.0). |
| `SEED` | Ilmoitusaikojen siemen (0 = kiinteät ajat) (0.21.0). |
| `START_NIGHT` | Aloitusyö 1–6 (harjoittelu) (0.21.0, 6 yötä 0.22.0). |
| `CAMPAIGN_TASKS` | Kampanjan tehtävämäärä aloitusyöstä loppuun (0.21.0). |
| `OUTDOOR` | Todellinen ulkolämpötila C (0.21.0). |
| `AUTO_OUTDOOR`, `AUTO_TARGET` | Automaation ulkolämpötila ja menoveden tavoite (0.21.0). |
| `BUDGET_LEFT`, `BUDGET_SPENT`, `BUDGET_AVAILABLE` | Yön budjettiluvut euroina. |
| `SPENT_TOTAL` | Koko kampanjan kulut euroina. |
| `SAVE_VALID` | 0/1: onko nykyisen tallennuspaikan tallennus ehjä. |
| `SAVE_NIGHT` | Tallennuksen yönumero. |
| `PUMP_RUNNING`, `PUMP_NOISE` | Pumpun käynti ja kolinavika 0/1. |
| `PUMP_STOPPED` | Pumppu pysähtynyt 0/1. |
| `RADIATOR_OPEN` | Patteriventtiili auki 0/1. |
| `RADIATOR_LEAK` (tai `LEAK`) | Patteriventtiili vuotaa 0/1 (0.20.0). |
| `VALVE_STUCK` | Säätöventtiili jumissa 0/1. |
| `SUPPLY_SENSOR_FAULT`, `SUPPLY_MODE` | Menoanturin vika 0/1 ja tila 0–2. |
| `PRESSURE_SENSOR_FAULT` | Paineanturin vika 0/1 (0.20.0). |
| `PRESSURE_SENSOR_MODE` | Paineanturin tila: 0 = kunnossa, 1 = väärä matala lukema, 2 = piilottaa matalan paineen (0.22.0). |
| `FLOW_SWITCH_FAULT` | Virtauskytkimen vika 0/1 (0.20.0). |
| `SUPPLY_WIRE_FAULT` | Menoanturin johdinvika 0/1 (0.20.0). |
| `MOTOR_TRIPPED` | Moottorinsuoja lauennut 0/1 (0.20.0). |
| `IV_FILTER` | IV-suodatin tukossa 0/1 (0.20.0). |
| `IV_FAN` | IV-puhallin käy 0/1 (0.21.0). |
| `IV_FUSE`, `IV_CONTACTOR`, `IV_HOSE` | IV-sulake palanut, kontaktori rikki, letku irti 0/1 (0.21.0). |
| `IV_PRESSURE_SENSOR` | IV:n paine-eroanturi viallinen 0/1 (0.22.0). |
| `IV_AUTO_PRESSURE` | IV-automaation paine-ero Pa (240 letku irti) (0.21.0). |
| `STRAINER` | Lämmitysverkon sihti tukossa 0/1 (0.21.0). |
| `APT_VALVE`, `APT_LEAK` | Asunnon pääventtiili suljettu (asunto 0–12) ja asunnon vesivuoto 0/1 (0.21.0). |
| `RETURN_SENSOR_FAULT`, `RETURN_MODE` | Paluuvesianturin vika 0/1 ja tila 0–3 (3 = johdinvika, automaatio 0 C, 0.22.0). |
| `RETURN_WIRE` | Paluuanturin johdinvika 0/1 (0.22.0). |
| `OUTDOOR_SENSOR_FAULT`, `OUTDOOR_MODE` | Ulkoanturin vika 0/1 ja tila 0–2. |
| `DHW_SENSOR_FAULT`, `DHW_MODE` | Käyttövesianturin vika 0/1 ja tila 0–3. |
| `DHW_TEMP`, `AUTO_DHW_TEMP` | Todellinen ja automaation käyttövesilukema. |
| `AUTO_PRESSURE`, `AUTO_PUMP`, `AUTO_SUPPLY` | Automaation lukemia (0.20.0). |
| `CAMERA`, `MULTIMETER`, `THERMOMETER` | Työkalu inventaariossa 0/1. |
| `ACTIVE` | Aktiivisten (ei hoidettujen) tehtävien määrä. |
| `TASK0`–`TASK6` | Tehtäväpaikan tila: 0 = kesken, 1 = hoidettu, 2 = luovutettu/odottaa. |
| `CARRIED0`–`CARRIED6` | Onko tehtävä siirtynyt edelliseltä yöltä (0/1). |
| `TASKROOM0`–`TASKROOM6` | Huoneen numero (0–23), jossa tehtävän vika korjataan; -1 tyhjälle paikalle (0.22.0). |
| `VISITED` | Käytyjen huoneiden määrä (0–24) (0.22.0). |
| `WORSE0`–`WORSE6` | Onko siirretty tehtävä pahentunut (0/1). |
| `REPORT0`–`REPORT6` | Tehtävän ilmoitusaika minuutteina yön alusta (0.21.0). |
| `SEVERE0`–`SEVERE6` | Onko tehtävä vakava (kirjaus ei riitä) 0/1 (0.21.0). |
| `CONSEQ0`–`CONSEQ6` | Yön lopun seuraus: 0 = ei, 1 = vesivahinko 150 €, 2 = palovamma 80 €, 3 = IV-katko 60 €, 4 = asunnon vesivuoto 200 € (0.21.0). |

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
BEST_NIGHT 0
DIFFICULTY 2
START_NIGHT 1
SEED 4242
OUTDOOR -5
MUTED 1
VOLUME 2
BUDGET_LEFT 900
BUDGET_SPENT 0
BUDGET_AVAILABLE 900
SPENT_TOTAL 0
SAVE_VALID 1
SAVE_NIGHT 1
TASK i tila kirjattu siirretty tilaus pahentunut aika vakava seuraus
HEAT PUMP 1 NOISE 0 RADIATOR 1 VALVE_STUCK 0
HEAT SENSORS SUPPLY 0/0 RETURN 0/0 OUTDOOR 0 DHW 0
DHW 58 AUTO_DHW 58
TOOLS CAMERA 0 MULTIMETER 0 THERMOMETER 0
FAULTS LEAK 0 PRESSURE_SENSOR 0 FLOW_SWITCH 0 WIRE 0 MOTOR 0 IV_FILTER 0
FAULTS2 STRAINER 0 APT_VALVE 0 APT_LEAK 0
IV FUSE 0 CONTACTOR 0 HOSE 0 FAN 1
HEAT SENSORS2 RETURN_WIRE 0 PRESSURE_SENSOR_MODE 0
IV PRESSURE_SENSOR 0
MAP VISITED 1 MASK 1048576 ROOM_VISITED 1
```

TASK-rivin kentät ovat järjestyksessä: paikka 0–6, tila, kirjattu
0/1, siirretty 0/1, tilauksen tila 0–2, pahentunut 0/1,
 ilmoitusaika minuutteina, vakava 0/1 ja seuraus 0–4.

## Esimerkki: SMOKE.TXT ja LOAD.TXT

`SMOKE.TXT` (25 tarkistusta) testaa 0.22.0:n valikot ja pelisilmukan:
start-valikko → UUSI PELI → vaikeustaso KIIREINEN → tallennuspaikka 2
→ peli alkaa (ROOM 20, NIGHT 1, DIFFICULTY 2, BUDGET_LEFT 900,
START_NIGHT 1, SEED 4242, VOLUME 1, MUTED 0, SAVE_VALID 1) → kävely
kellariin (ROOM 19, VISITED 2) → karttanäkymä (P, S2B.RAW) →
tehtävälista (M) → ohjeruutu pelissä (H, S4.RAW) →
ADVANCE 10 ja ilmoituksen kuittaus (ELAPSED 10, ACTIVE 1) →
huoltokirja (K, S4B.RAW, jossa on jo yksi ilmoitus) → Esc-valikko
(S5.RAW) → AANET: POIS (MUTED 1) → VOIMAKKUUS KOVA (VOLUME 2) →
OHJEET → TALLENNA PELI tallennuspaikkaan 2 (SAVE_VALID 1,
SAVE_NIGHT 1, MUTED 1, VOLUME 2) → LOPETA. Lyhyt ote:

```
CHECK SAVE_VALID 0
KEY ENTER
WAIT 30
KEY DOWN
KEY DOWN
KEY ENTER
WAIT 20
KEY DOWN
KEY ENTER
WAIT 40
CHECK ROOM 20
CHECK DIFFICULTY 2
CHECK BUDGET_LEFT 900
CHECK SEED 4242
CHECK VOLUME 1
CHECK SAVE_VALID 1
...
```

`LOAD.TXT` (11 tarkistusta) käynnistyy aloitusvalikkoon, valitsee JATKA
PELIA, tallennuspaikan 2 (HUOLTO1.SAV), tarkistaa tilan (ROOM 19,
VISITED 2, NIGHT 1, DIFFICULTY 2, MUTED 1, VOLUME 2, SEED 4242,
BUDGET_LEFT 900, työkalut 0) ja kirjoittaa tilan tiedostoon
`T1.TXT`.

Huom: DOSBox-Stagingilla skriptiajo kestää noin 2–3 minuuttia
(WAIT-ruudut ovat hitaita dummy-ohjaimella). Anna timeoutiksi
vähintään 260 sekuntia.

## Varmistetut tulokset 0.22.0:ssa

- `HUOLTO.EXE test`: `TEST OK`, rivit `TEST save=1`, `TEST nights=1`
  (yöt 1–6, 39 tehtävää) ja `TEST extra=1 tools=1 diff=1 worse=1
  save2=1 stats=1` (sisältää 0.22.0:n testit).
- `SMOKE.TXT`: `CHECKS 25 FAILED 0`, `RESULT OK`. Tallensi
  `HUOLTO1.SAV` ja varmuuskopion `HUOLTO1.BAK`. Ruudut `S4.RAW`
  (OHJEET), `S4B.RAW` (HUOLTOKIRJA tehtävällä) ja `S2B.RAW`
  (karttanäkymä) tarkistettiin silmin.
- `LOAD.TXT`: `CHECKS 11 FAILED 0`, `RESULT OK`.
- `HUOLTO.EXE shots`: `SHOTS OK` (87 kuvaa, SHOT1–SHOT87).
- Skriptikuvat `S0.RAW`–`S6.RAW`, `T0.RAW`–`T1.RAW` ja uudet
  `SHOT82.RAW`–`SHOT87.RAW` tarkistettiin silmin.

Aiemmat tulokset: 0.21.0:ssa TEST OK, SHOTS OK (81 kuvaa), SMOKE
24/24, LOAD 10/10; 0.20.0:ssa SMOKE 16/16, LOAD 8/8.

## Rajoitukset ja jatko

- Skripti ei testaa oikean ajan kulumista (seinäkello on pysäytetty)
  eikä ääniä. Äänet ja ulkoasu on tarkistettava erikseen.
- Kuvien visuaalinen laatu (tekstien päällekkäisyys, asettelu,
  värit) pitää tarkistaa silmin RAW-kuvista.
- Skripti liikkuu ruudukossa näppäinkomennoilla ja voi jäädä
  törmäykseen; reitit kannattaa pitää lyhyinä ja tarkistaa
  DUMP-tiedostosta.
- Skripti ei pysty valitsemaan hiirellä eikä testaamaan koko
  kampanjaa pelaamalla läpi (39 tehtävää); logiikka testataan
  `HUOLTO.EXE test` -ajossa ja näkymät `shots`-ajossa.
- `SHOT`-kuvat ovat raakaa VGA-muistia; ne muunnetaan PNG:ksi
  erillisellä työkalulla (esim. `raw2png.py`), jota ei ole
  projektin tiedostoissa.
- Jatkossa skriptiin voi lisätä komentoja (esim. hiiren liike,
  valikon valinta suoraan, usean tehtävän automaattinen hoito).

- 2026-12-24: Versio 0.23.0: SMOKE.TXT paivitetty Esc-valikon
  seitsemalle riville (PAIVAKIRJA valilla 2) ja paivakirjan
  kuvakaappaukseen S5D.RAW; ajo kestaa dummy-ohjaimella noin 3-4
  min (timeout >= 270 s). Uusi testirivi TEST v23=1 (src/test23.c)
  kattaa yo 7:n, tyokaverin, haasteet, palautteen, paivakirjan,
  tallennuksen v6 ja tilastot v3. HUOLTO.EXE shots tuottaa yha
  87 kuvaa (SHOT1-SHOT87); uudet 0.23.0:n nakymat tarkistettiin
  testilla ja skriptikuvilla S5D (paivakirja) ja S5 (Esc-valikko).
  Ajo: TEST OK, SHOTS OK, SMOKE 25/25 ja LOAD 11/11 RESULT OK.
