# Ohjeet seuraavalle agentille – Huoltomies – Yövuoro

Tila: 2026-12-24, versio 0.20.0 (työhaarassa
`freebuff/07f49c24e966222862f0575a-016`, PR #7). Versio 0.20.0
toteutti käyttäjän valinnalla "Toteuta kaikki" kaikki kymmenen
muistion [Jatkokehitys](muistiot/jatkokehitys.md) osion 4 ideaa sekä
neljännen yön. Aiemmat versiot: 0.17.0 (usean yön kampanja, 3 yötä,
U1–U8, skriptattu pelitestaus), 0.16.0 (tallennus ja lataus), 0.15.0
(koko talo, yhdistetty päähaaraan, PR #6). PR #7 pidetään avoinna,
kunnes käyttäjä on tyytyväinen. Lue ensin AGENTS.md ja PROJEKTI.md.

## Tilanne nyt

- Peli kääntyy Open Watcomilla 0 varoituksella: 18 moduulia,
  medium-malli `-mm` (ks. Makefile; älä vaihda small-malliin).
- Kampanja: 4 yötä (`SHIFT_NIGHTS`), 7 tehtäväpaikkaa
  (`SHIFT_TASK_COUNT`), 25 tehtävää (`SHIFT_CAMPAIGN_TASKS`),
  vikatyypit 0–20 (`SHIFT_DEF_COUNT` 21). Paikka 7 (indeksi 6) on
  tyhjä öillä 1–3 (`-1`). Yömallipohjat `shift.c`:
  - yö 1: `0 1 2 3 4 5 -1`
  - yö 2: `6 7 10 3 4 12 -1`
  - yö 3: `0 11 2 13 8 9 -1`
  - yö 4: `14 15 16 17 18 19 20`
- Yön 4 uudet viat (14–20): 14 patteriventtiili vuotaa (asunto 12,
  itse suljettava), 15 paineanturin vika (asunto 7; automaatio
  0.7 bar + hälytys, mittari 1.4 bar), 16 virtauskytkimen vika
  (etävalvonta; pumppu käy, automaatio valittaa), 17 menoanturin
  johdinvika (asunto 3; automaatio 0 C, mittari 22 C), 18 aiheeton
  ilmoitus (asunto 9; ei vikaa, kirjaus sulkee), 19 IV-suodatin
  tukossa (asunto 6, itse vaihto), 20 moottorinsuoja lauennut
  (asunto 2, itse palautus). Hinnat ja työajat: `shift.c` defects.
- Asukassävyt: `shift_report_tone(task)` → HYSTERINEN,
  VALINPITAMATON, TEKNINEN, IKAANTYNYT tai JARJESTELMA (etävalvonta).
  Näkyy ilmoitusnäkymässä ja listoissa (ILMOITTAJA-rivi).
- Itse korjattavat: `world_object_action_label` / `world_do_action`
  (patteriventtiilin avaus/sulku 5 min, pumpun käynnistys 5 min,
  IV-suodattimen vaihto 10 min, moottorisuojan palautus 5 min).
  Tehtävän tila lasketaan laitetilasta `task_self_fixed` (shift.c):
  def 0 = patteri lämpiää, 10 = pumppu käy, 14 = ei vuotoa,
  18 = kirjaus tehty, 19 = suodatin vaihdettu, 20 = suoja palautettu
  ja pumppu käy.
- Pahentuminen: `shift_next_night` merkitsee siirtyvät tehtävät
  (worsened = 1). `shift_pro_price_now` lisää +50 EUR
  (`SHIFT_WORSENED_FEE`); huomiot ja kirjatekstit kertovat
  PAHENTUNUT. WORSE-rivi tallennuksessa.
- Vaikeustasot: `SHIFT_DIFF_CALM` 0 (RAUHALLINEN, 1200 EUR/yö,
  asentaja 45 min), `SHIFT_DIFF_NORMAL` 1 (TAVALLINEN, 1000 EUR,
  60 min), `SHIFT_DIFF_BUSY` 2 (KIIREINEN, 900 EUR, 90 min,
  ilmoitusajat puoliksi). `shift_set_difficulty` ennen `shift_init`.
  Näytön järjestys on TAVALLINEN, RAUHALLINEN, KIIREINEN
  (`difficulty_order` main.c:ssä).
- Erikoistyökalut: LAMPOKAMERA 300 EUR, YLEISMITTARI 200 EUR.
  `world_buy_tool`, `world_tool_owned`, `world_multimeter_test`;
  ostot veloitetaan `shift_spend_tools`. Molemmat tallentuvat
  WORLD-riville ja toimivat L-mittauksessa (kamera ilman kosketusta).
- Äänten mykistys: `audio_set_muted` / `audio_is_muted` (pysyy yli
  `audio_init`-kutsun). AUDIO-rivi tallennuksessa. Uusia efektejä:
  `audio_paper`, `audio_order` (ks. audio.c).
- Tallennus (save.c/save.h): muoto `HUOLTO-SAVE 2`;
  tallennuspaikat 1 = HUOLTO.SAV, 2 = HUOLTO1.SAV, 3 = HUOLTO2.SAV.
  Kirjoitus .TMP:hen, vanha kopioidaan .BAK:ksi, sitten nimeäminen.
  Vanha `HUOLTO-SAVE 1` luetaan (oletusarvot uusille kentille).
  API: `save_select_slot`, `save_current_slot`, `save_slot_valid`,
  `save_slot_night`, `save_slot_clear`; testit `save_set_file`,
  `save_set_slot_base`. Rivit: NIGHT, ELAPSED, PUMP_STOP,
  BUDGET_LEFT, BUDGET_SPENT, SPENT_TOTAL, HANDLED_TOTAL, BESTNIGHT,
  DIFFICULTY, DEFS (7), TASK × 7 (9 kenttää), WORSE (7), HEAT (14),
  AUDIO, WORLD (4), IV, PLAYER, END.
- Tilastot: stats.c/stats.h → HUOLTO.REC (`HUOLTO-STATS 1`,
  CAMPAIGNS, BEST_HANDLED, BEST_NIGHT, LOWEST_SPENT, kirjoitus
  HUOLTO.STX:n kautta). Aloitusvalikko näyttää tilastot;
  `stats_record` kutsutaan, kun loppuyhteenveto suljetaan
  (`night_end_flow`). Testit käyttävät HUOLTO.TSR:ää.
- Ilmanvaihto: iv.c/iv.h (`iv_filter_clogged`, `iv_set_filter_clogged`,
  `iv_pressure_diff_pa` 80/240 Pa, `IvState`). Heating: uudet viat
  paineanturi, virtauskytkin, menoanturin johdinvika, moottorinsuoja
  ja patteriventtiilin vuoto; tilat myös `HeatingState`issa.
- Ohjeruutu: help.c/help.h (`help_view_draw`, `help_view_show`).
  H pelisilmukassa ja OHJEET aloitus- ja Esc-valikoissa.
- Valikot (main.c): aloitusvalikko UUSI PELI / JATKA PELIA /
  OHJEET / LOPETA (oletus JATKA, jos tallennus on). UUSI PELI →
  vaikeustaso → tallennuspaikka (`run_slot_menu(2)`, otsikko
  "UUSI PELI") → varmistus jos paikassa on tallennus. Esc-valikko:
  JATKA / TALLENNA PELI / AANET: PAALLA tai POIS / OHJEET / LOPETA.
  `run_menu` piirtää huoneen uudelleen (`redraw`) slot-valikon ja
  ohjeen jälkeen, ettei taustalle jää vanhaa paneelia.
- Työkalukärryn paneeli: 1 = osta LAMPOKAMERA, 2 = osta YLEISMITTARI
  (vain jos budjetissa on rahaa). HUD-teksti ei mainitse H-näppäintä
  (mahtuu juuri ja juuri); H lukee silti pelisilmukassa.
- Aiemmat toiminnallisuudet ennallaan: liikkuminen (Shift 4x),
  nopea aika (F, 8x), 24 huonetta ja 46 ovilinkkiä, 22 kohdetta,
  mittarinäkymä, L-mittaus, anturiviat, ilmoitukset ja
  kiireellisyysluokat, huoltokirja, ammattilaiset, budjetti,
  yönvaihto ja loppuyhteenveto.
- Hahmon piirto: `player_draw` (player.c) rakentaa vanhan ja uuden
  spriten alueen muistiin ja kirjoittaa kerralla
  `video_save_block` / `video_restore_block`. Älä riko tätä.
  Huoneen vaihto: main.c:n `enter_door` (map_set_room, player_init,
  player_set_dir, player_forget) ja sen jälkeen `draw_room`.

## Testaus ja tulokset 0.20.0:ssa

- `make WATCOM=/tmp/owsnap`: 0 varoitusta, 18 moduulia.
- `HUOLTO.EXE test`: `TEST OK`; uudet rivit `TEST nights=1` ja
  `TEST extra=1 tools=1 diff=1 worse=1 save2=1 stats=1`.
  Testit käyttävät tiedostoja HUOLTO.TST, HT.SAV/HT1.SAV/HT2.SAV ja
  HUOLTO.TSR sekä siivoavat ne itse.
- `HUOLTO.EXE shots`: `SHOTS OK`, 68 kuvaa (uudet SHOT58–SHOT68).
  Ajo kestää DOSBox-Stagingilla noin 12 minuuttia; aja taustalla
  (esim. nohup) ja anna timeoutiksi vähintään 1700 s.
- `HUOLTO.EXE play SMOKE.TXT`: 16/16 CHECK PASS, `RESULT OK`.
  Valitsee KIIREINEN-tason ja tallennuspaikan 2, avaa ohjeen (H),
  mykistää äänet, tallentaa Esc-valikosta paikkaan 2 ja lopettaa.
  Luo HUOLTO1.SAV ja HUOLTO1.BAK.
- `HUOLTO.EXE play LOAD.TXT`: 8/8 CHECK PASS, `RESULT OK` (lataa
  paikan 2 aloitusvalikosta JATKA PELIA -toiminnolla).
- Skriptiajo on hidasta dummy-ohjaimella (SMOKE noin 2 min 12 s);
  anna timeoutiksi vähintään 220 s ja poista vanhat
  HUOLTO*.SAV/BAK/TMP-TIEDOSTOT ennen SMOKEA.
- Kuvat SHOT58–SHOT68 ja skriptikuvat S0–S6, T0–T1 tarkistettiin
  silmin 0.20.0:ssa (ks. VERSIOHISTORIA.TXT). Aidot OPL2-äänet
  (myös mykistys) ja vapaa pelaaminen oikeassa pelisilmukassa
  jäävät käyttäjän kokeiltaviksi: kerro se rehellisesti.
- Onnistunut testi ei riitä kuvaukseksi: kerro loppuvastauksessa
  mitä muuttui, miten testattiin, mitä ei voitu testata ja anna
  linkki uusimpaan HUOLTO.EXE-tiedostoon.

## Seuraavat askeleet

- Pyydä käyttäjää testaamaan 0.20.0 pelaamalla: uusi peli
  (vaikeustaso + tallennuspaikka), ohjeruutu H, yö 4 ja viat 14–20,
  itse korjattavat kohteet (venttiilin sulku, IV-suodatin,
  moottorinsuoja, aiheettoman ilmoituksen kirjaus), työkalukärryn
  ostot (1/2), pahentuminen seuraavalla yöllä, äänten mykistys,
  tallennus kolmeen paikkaan ja lataus sekä tilastot.
- Pidä PR #7 avoinna:
  https://github.com/Tenuke/Huoltomies-Yovuoro/pull/7
  Kysy käyttäjältä varmistus päähaaraan yhdistämisestä vasta, kun
  käyttäjä on tyytyväinen.
- Jäljellä muistiossa jatkokehitys.md ovat äänten viilaus käyttäjän
  palautteen mukaan (uudet efektit lisättiin 0.20.0:ssa, mutta niitä
  ei ole kuunneltu) sekä osion 5 uudet ideat (kirjattu 2026-12-24):
  ilmoitusaikojen vaihtelu, vakavien vikojen seuraukset, uudet itse
  korjattavat viat, sää, pienet parannukset sekä äänet ja asukkaat.
  Käyttäjä ei ole vielä valinnut seuraavaa versiota. Ilmoitusaikojen
  vaihtelu (käyttäjän idea) odottaa päätöstä; siemenpohjainen tapa
  muuttaisi periaatetta "peli ei käytä satunnaislukuja". Älä muuta
  aiemmin sovittua (hintoja, budjettia, ääniä, öiden 1–3 sisältöä)
  kysymättä.

## Säännöt ja tavat

- Kysy käyttäjältä varmistus, ennen kuin muutat aiemmin sovittua
  (esim. huoneiden nimiä, tehtävän kulkua, budjettia tai ääniä).
- Päivitä aina: README.TXT (versio), VERSIOHISTORIA.TXT,
  PROJEKTI.md ja muistiot (tekniikka.md, useampi-yo.md,
  jatkokehitys.md, ai-testaus.md).
- Testaa: `make WATCOM=...` ilman varoituksia, DOSBox-Stagingilla
  `HUOLTO.EXE test` (TEST OK), `HUOLTO.EXE shots` (SHOTS OK,
  68 kuvaa) ja skriptit `HUOLTO.EXE play SMOKE.TXT` /
  `HUOLTO.EXE play LOAD.TXT` (PLAY.LOG: RESULT OK; ks.
  muistiot/ai-testaus.md). Tarkista kuvien visuaalinen ulkoasu
  silmin ja kerro rehellisesti, mitä ei voi testata
  automaattisesti (äänet, vapaa pelaaminen).
- Commitit suomeksi ilman ääkkösiä, loppuun:
  `🤖 Generated with Freebuff`
  `Co-Authored-By: Freebuff <noreply@freebuff.com>`
- Pushaa heti (cloud_git). Pidä PR avoinna, kunnes käyttäjä on
  tyytyväinen, ja kysy sitten varmistus päähaaraan yhdistämisestä.
- Vastaa käyttäjälle lyhyesti ja selkeästi suomeksi. Käyttäjä osaa
  koodata vain vähän ja testaa pelaamalla.
- Älä käytä `npx convex`- tai muita pilvipalveluita; tämä on
  DOS-projekti.

## Valmis: aiemmat virstanpylväät (lyhyesti)

- 0.15.0 (koko talo): 24 huonetta (piha, porrashuoneet A ja B 3
  kerroksessa, asunnot 1–12, kellari, lämmönjakohuone,
  ilmanvaihtokonehuone, sähköpääkeskus, varasto), 46 ovilinkkiä,
  22 kohdetta. Yhdistetty päähaaraan (PR #6).
- 0.16.0 (tallennus ja lataus): save.c/save.h, aloitusvalikko,
  Esc-valikon TALLENNA PELI, automaattitallennus, tilannekuvat.
- 0.17.0 (usean yön kampanja): 3 yötä, yönvaihto, siirtyvät tehtävät
  ja budjetti, loppuyhteenveto URAN YHTEENVETO, vikatyypit 6–13
  (U1–U8), script.c/script.h ja `HUOLTO.EXE play <skripti>`.
  Tarkat kuvaukset: README.TXT, VERSIOHISTORIA.TXT ja
  muistiot/useampi-yo.md.
