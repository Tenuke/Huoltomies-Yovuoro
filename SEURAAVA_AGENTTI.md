# Ohjeet seuraavalle agentille – Huoltomies – Yövuoro

Tila: 2026-12-24, versio 0.23.0 (seitsemäs yö, työkaveri apuun,
päivystyshaasteet, aamun palaute, päiväkirja, visuaaliset vihjeet,
tallennus v6 ja tilastot v3). Käyttäjä pyysi 2026-12-24 "Toteuta
kaikki": muistion `muistiot/jatkokehitys.md` osion 6 kohdat 1–6 ja
8:n ei-ääniosat toteutettiin. Aiemmat versiot: 0.22.0 (anturivikojen
vaihe 3, yö 6, karttanäkymä), 0.21.0 (osion 5 ideat, yö 5, IV:n
sähköviat), 0.20.0 (osion 4 kymmenen ideaa ja yö 4), 0.17.0 (usean
yön kampanja, U1–U8, skriptattu pelitestaus), 0.16.0 (tallennus ja
lataus), 0.15.0 (koko talo). HUOM: `cloud_git push` on aiemmin
vienyt commitit suoraan päähaaraan main (PR-työtapaa ei ole saatu
pysymään tässä ympäristössä). Älä yritä palauttaa mainia force
pushilla ilman käyttäjän varmistusta. Lue ensin AGENTS.md ja
PROJEKTI.md.

## Tilanne nyt

- Peli kääntyy Open Watcomilla 0 varoituksella: 20 moduulia,
  medium-malli `-mm` (ks. Makefile; älä vaihda small-malliin).
  Linkkauksessa `-k4096` (4 kB pino) ja `main.c`:n testiapurien
  puskurit ovat kekomuistissa, koska 16-bittisen DOS-buildin
  data-alue on täynnä. Uudet testit kannattaa kirjoittaa omaan
  tiedostoon (`src/test23.c` on mallina); main.c alkaa olla
  kooltaan äärirajoilla.
- Kampanja: 7 yötä (`SHIFT_NIGHTS`), 7 tehtäväpaikkaa
  (`SHIFT_TASK_COUNT`), 46 tehtävää (`SHIFT_CAMPAIGN_TASKS`),
  vikatyypit 0–35 (`SHIFT_DEF_COUNT` 36). Paikka 7 (indeksi 6) on
  tyhjä öillä 1–3 (`-1`). Yömallipohjat `shift.c`:
  - yö 1: `0 1 2 3 4 5 -1`
  - yö 2: `6 7 10 3 4 12 -1`
  - yö 3: `0 11 2 13 8 9 -1`
  - yö 4: `14 15 16 17 18 19 20`
  - yö 5: `21 22 23 24 25 26 27`
  - yö 6: `28 29 30 0 10 23 27`
  - yö 7: `31 32 33 34 35 0 23`
- Yön 7 uudet viat (31–35): 31 patterin ilmalukko asunto 3 (LVI
  110 €/45 min, itse ilmaus `ILMAA PATTERI` 4 min; patteri
  ylhäältä kylmä, lämpötila `ROOM_TEMP + (verkon lämpötila -
  ROOM_TEMP) / 2`), 32 palanut porrashuoneen B 1. kerroksen lamppu
  (SAHKOMIES 90 €/30 min, itse `VAIHDA LAMPPU` 5 min + 12 €
  budjetista `shift_spend_fee`), 33 käyttövesikierron pumppu seisoo
  (LVI 110 €/45 min, itse `KAYNNISTA KAYTTOVESIPUMPPU` 5 min), 34
  asunnon 9 sulake palanut (SAHKOMIES 120 €/45 min, itse `PALAUTA
  SULAKE` 5 min), 35 kellarivaloilmoitus, sävy `PUHELIAS` (SAHKOMIES
  90 €/30 min, aiheeton, kirjaus sulkee). Ilmoitusajat siemenellä 0:
  10, 30, 50, 70, 90, 0 ja 40 min.
- Uudet kohteet: `OBJ_DHW_PUMP` KAYTTOVESIKIERON PUMPPU (ROOM_HEAT
  16,2), `OBJ_LAMP` PORRASHUONEEN VALAISIN (ROOM_STAIR_B1 16,1) ja
  `OBJ_APT_FUSE` ASUNTOJEN SULAKEKESKUS (ROOM_ELECTRIC 12,2);
  `WORLD_OBJECT_COUNT` 27, `WorldState` 6 kenttää.
- Heating: `apt_radiator_air` 0–12, `heating_apt_radiator_air`,
  `heating_set_apt_radiator_air`, `heating_bleed_radiator`,
  `heating_dhw_pump_stopped`, `heating_set_dhw_pump_stopped`,
  `heating_restart_dhw_pump`, `heating_has_alarm` (automaation
  paneelin hälytysvalo); `HeatingState` 19 kenttää.
- Työkaveri: `SHIFT_COL_FEE` 90 €, `SHIFT_COL_ARRIVE` 50 min, työ
  5 min (sihti ja IV:n letku 10 min), raja 2/1/1 (rauhallinen /
  tavallinen / kiireellinen). Kelpaavat viat: 0, 10, 18, 19, 21,
  23–27, 31–35. Soitto A:lla huoltokirjassa (T tilaa ammattilaisen).
  Funktiot `shift_colleague_*`, `shift_pending_col_event`,
  `shift_ack_col_event`.
- Päivystyshaasteet: `SHIFT_CH_POOR` KOYHA YO (yö 4, 400 €, 6/7),
  `SHIFT_CH_CLEAN` PUHDAS PÖYTÄ (yö 5, ei lisälaskuja),
  `SHIFT_CH_FULL` KOKO KAMPANJA (7 yötä, 43/46, kulut ≤ 3500 €).
  `shift_set_challenge` ennen `shift_init`; `shift_challenge_passed`
  palauttaa 1/0/-1; `shift_counts_in_stats` (haasteet ja yön 1
  alusta aloitettu tavallinen peli lasketaan, harjoittelu ei).
- Aamun palaute ja yöraportit: `NightReport`, `shift_night_report`,
  `shift_report_grade_text` (HYVÄ YÖ / KOHTALAINEN YÖ / HEIKKO YÖ /
  LISALASKUJA), `shift_report_note_text`, palaute enintään 4
  kommenttia (lisälaskut ensin, sitten avoimet valitukset, sitten
  kiitokset), `shift_satisfaction_text`, `shift_condition_text`,
  `shift_campaign_satisfaction_text`, `shift_campaign_condition_text`.
- Tallennus: `HUOLTO-SAVE 6` (CHALLENGE, NREPORTS/NREPORT,
  COLLEAGUE + 7 COL-riviä, HEAT 19 kenttää, WORLD 6 kenttää); lukee
  v1–v6. Tilastot: `HUOLTO-STATS 3` (vaikeustaso, yöt, päivämäärä,
  haastekoodi); lukee v1–v3.
- Shift view: huoltokirjan työkaveririvit ja `A = TYOKAVERI` -vihje,
  työkaverin valmistumisilmoitus, päiväkirja (`PAIVAKIRJA`, J ja
  Esc-valikko), uusi yhteenveto (tehtävät, aamun kuulumiset,
  huomiot, arviot, arvosana) ja loppuyhteenveto (päiväkirja,
  asukkaat, talon kunto, haasteen tulos).
- Main.c: `GAME_VERSION` 0.23.0; HUD `J = PAIVAKIRJA`; visuaaliset
  vihjeet (`hint_frame`, `draw_hints`, `animate_hints`: pimeä
  porrasvalo, lammikot, pysähtynyt IV-puhallin, tumma IV-suodatin,
  automaation paneelin ja sähkökeskuksen merkkivalot); Esc-valikko
  7 riviä; aloitus-
  valikko 7/6 riviä (HAASTEET koodi 3); haastavalikko; J ja A.
- Testit: `src/test23.c` (`run_test_v23`, rivi `TEST v23=1`; mukana
  myös v5-tallennuksen luku ilman COLLEAGUE-rivejä).
  Aiemmat viat ja säännöt ennallaan: ei satunnaislukuja vioissa
  (vain ilmoitusaikojen siemen), 0.6.0:n päätös verkon paineesta
  pysyy (pelaaja ei nosta painetta itse), seuraukset vain
  vakavista vioista.

## Testaus ja tulokset

- Käännös: `cd HUOLTOMIES && make WATCOM=/tmp/owsnap`
  (Open Watcom: `https://github.com/open-watcom/open-watcom-v2/
  releases/download/Current-build/ow-snapshot.tar.xz`, pura
  hakemistoon `/tmp/owsnap`).
- DOSBox-Staging dummy-ajossa:
  `SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy timeout 160
  /tmp/dbx/.../dosbox -noprimaryconf -nolocalconf -exit
  -c "mount c ." -c "c:" -c "HUOLTO.EXE test > TEST.TXT"`.
  Tulos: 0 varoitusta, `TEST OK` (rivit save=1, nights=1, extra=...
  =1, v23=1).
- `HUOLTO.EXE shots`: 87 kuvaa (SHOT1–SHOT87), kesto noin 25–35
  min dummy-ohjaimella; anna taustalle ja odota `SHOTS OK`.
- `HUOLTO.EXE play SMOKE.TXT`: 25/25 PASS; `LOAD.TXT`: 11/11 PASS
  (`PLAY.LOG`: RESULT OK). Ajo kestää noin 3–4 min; anna timeoutiksi
  vähintään 270 s ja poista vanhat HUOLTO*.SAV/BAK ennen SMOKEa.
  SMOKE avaa myös päiväkirjan (S5D.RAW); Esc-valikossa on nyt 7
  riviä (PAIVAKIRJA välissä 2), joten näppäily on päivitetty.
- Kuvat tarkistettiin silmin 0.23.0:ssa: S5D (päiväkirja, "EI VIELTÄ
  ÖITÄ."), S5 (Esc-valikko 7 riviä), S0B (vaikeustasovalikko).
  Aiemmin tarkistettu mm. SHOT82–SHOT87 ja S2B (0.22.0).
- Aitoja OPL2-ääniä ja vapaata pelaamista ei voi testata tässä
  ympäristössä; kerro se rehellisesti käyttäjälle.

## Seuraavat askeleet

- Pyydä käyttäjää testaamaan 0.23.0 pelaamalla: yö 7 ja viat 31–35,
  työkaveri (A), päivystyshaasteet (HAASTEET-valikko), päiväkirja
  (J) ja aamun palaute, visuaaliset vihjeet sekä tallennuksen
  lataus vanhasta tallennuksesta (v1–v5).
- Jäljellä muistiossa `jatkokehitys.md` osiosta 6: kohta 7 (toinen
  talo tai kausi 2) ja kohdan 8 äänien viilaus (vaatii käyttäjän
  kuuntelua), sekä kohdan 4 verkon paineen itse nosto (vaatii
  käyttäjän varmistuksen, muuttaisi 0.6.0:n päätöstä).
- Paketti `HUOLTOMIES/build/HUOLTOMIES-V0.23.0.ZIP` sisältää
  HUOLTO.EXE, README.TXT, VERSIOHISTORIA.TXT, KAYTTOEHDOT.TXT ja
  LICENSE. Tagi `v0.23.0` (huom: `cloud_git push` ei välttämättä
  pysty puskaamaan tageja; kerro se rehellisesti, jos tagi jäi
  vain paikalliseksi).

## Säännöt ja tavat

- Kysy käyttäjältä varmistus, ennen kuin muutat aiemmin sovittua
  (esim. huoneiden nimiä, tehtävän kulkua, budjettia tai ääniä).
- Päivitä aina: README.TXT (versio), VERSIOHISTORIA.TXT,
  PROJEKTI.md, SEURAAVA_AGENTTI.md ja muistiot (tekniikka.md,
  useampi-yo.md, jatkokehitys.md, ai-testaus.md).
- Testaa: `make WATCOM=...` ilman varoituksia, `HUOLTO.EXE test`
  (TEST OK), `HUOLTO.EXE shots` (SHOTS OK, 87 kuvaa) ja skriptit
  SMOKE.TXT / LOAD.TXT (RESULT OK). Tarkista kuvien ulkoasu silmin
  ja kerro rehellisesti, mitä ei voi testata automaattisesti.
- Commitit suomeksi ilman ääkkösiä, loppuun:
  `🤖 Generated with Freebuff`
  `Co-Authored-By: Freebuff <noreply@freebuff.com>`
- Pushaa heti (cloud_git). Vastaa käyttäjälle lyhyesti ja selkeästi
  suomeksi; käyttäjä osaa koodata vain vähän ja testaa pelaamalla.
- Älä käytä pilvipalveluita; tämä on DOS-projekti.

## Valmis: aiemmat virstanpylväät (lyhyesti)

- 0.15.0 koko talo (24 huonetta, 46 ovilinkkiä, 22 kohdetta).
- 0.16.0 tallennus ja lataus (save.c/h, aloitusvalikko).
- 0.17.0 usean yön kampanja (3 yötä, U1–U8, script.c, SMOKE/LOAD).
- 0.20.0 osion 4 kymmenen ideaa ja yö 4 (vikatyypit 14–20,
  asukassävyt, erikoistyökalut, paheneminen, mykistys, vaikeustasot,
  tallennus v2, kolme tallennuspaikkaa, tilastot, ohjeruutu).
- 0.21.0 osion 5 ideat ja IV:n sähköviat (yö 5, viat 21–27,
  siemenpohjaiset ilmoitusajat, seuraukset, sää, tallennus v3,
  tilastoruutu, harjoittelu, sijaintivihje, äänenvoimakkuus).
- 0.22.0 anturivikojen vaihe 3, yö 6 ja karttanäkymä (viat 28–30,
  floormap.c/h, VISITED, tallennus v4).
- 0.23.0 osion 6 ideat 1–6 ja 8:n ei-ääniosat: yö 7 (viat 31–35),
  työkaveri, päivystyshaasteet, aamun palaute, päiväkirja,
  visuaaliset vihjeet, tallennus v6, tilastot v3, test23.c,
  KAYTTOEHDOT.TXT, README, ZIP, DOSBox-X-ohjeet ja tagi v0.23.0.
  Tarkat kuvaukset: README.TXT, VERSIOHISTORIA.TXT ja muistiot.
