# Ohjeet seuraavalle agentille – Huoltomies – Yövuoro

Tila: 2026-12-24, versio 0.22.0 (anturivikojen vaihe 3, kuudes yö,
karttanäkymä, tallennus v4). Versio 0.22.0 toteutti käyttäjän
valitsemat prioriteettilistan kohdat 2 ja 3: paluuvesianturin
johdinvika, IV:n paine-eroanturi, paineanturin piilottama matala
paine, yö 6 ja karttanäkymä (P). Aiemmat versiot: 0.21.0 (osion 5
ideat, yö 5 ja IV-koneen sähköviat), 0.20.0 (osion 4 kymmenen ideaa
ja yö 4), 0.17.0 (usean yön kampanja, 3 yötä, U1–U8, skriptattu
pelitestaus), 0.16.0 (tallennus ja lataus), 0.15.0 (koko talo). HUOM:
päähaara main on nyt commitissa d7a0d8b (0.22.0). `cloud_git push`
vei 0.22.0:n commitit suoraan päähaaraan main (ac53331..d7a0d8b,
kiinni 2026-12-24), joten 0.22.0:sta ei tehty omaa PR:ää eikä
omaa haaraa pushattu erikseen. Sama työkalu vei 0.21.0:n aiemmin
suoraan mainiin (sitä ennen main oli 2bf5e60), jolloin GitHub
merkitsi PR #7:n automaattisesti yhdistetyksi ja sulki sen. PR #7
otsikko ja kuvaus jäivät 0.20.0:aan, eikä niitä voitu päivittää
eikä PR:ää pitää auki tässä ympäristössä (ei GitHub-tunnuksia eikä
työkalua toiseen haaraan puskaamiseen). Älä yritä palauttaa mainia
force pushilla ilman käyttäjän varmistusta. Lue ensin AGENTS.md ja
PROJEKTI.md.

## Tilanne nyt

- Peli kääntyy Open Watcomilla 0 varoituksella: 19 moduulia,
  medium-malli `-mm` (ks. Makefile; älä vaihda small-malliin).
- Kampanja: 6 yötä (`SHIFT_NIGHTS`), 7 tehtäväpaikkaa
  (`SHIFT_TASK_COUNT`), 39 tehtävää (`SHIFT_CAMPAIGN_TASKS`),
  vikatyypit 0–30 (`SHIFT_DEF_COUNT` 31). Paikka 7 (indeksi 6) on
  tyhjä öillä 1–3 (`-1`). Yömallipohjat `shift.c`:
  - yö 1: `0 1 2 3 4 5 -1`
  - yö 2: `6 7 10 3 4 12 -1`
  - yö 3: `0 11 2 13 8 9 -1`
  - yö 4: `14 15 16 17 18 19 20`
  - yö 5: `21 22 23 24 25 26 27`
  - yö 6: `28 29 30 0 10 23 27`
- Yön 6 uudet viat (28–30, anturivikojen vaihe 3): 28 paluuveden
  anturin johdinvika (asunto 8, AUTOMAATIOASENTAJA 150 €/60 min;
  `return_sensor_mode` 3, auto lukee 0 C, tavoite 80 C, todellinen
  meno 80 / paluu 76 C, venttiili 9 %, teho 50 kW, virtaus 11),
  29 IV:n paine-eroanturi viallinen (asunto 9, LVI 140 €/45 min;
  `iv_pressure_sensor_fault`, todellinen 80 Pa, auto 240 Pa,
  suodatin puhdas ja letku kiinni), 30 paineanturi piilottaa matalan
  paineen (asunto 2, LVI 190 €/90 min; `pressure_sensor_mode` 2,
  todellinen 0.7 bar, auto 1.4 bar ilman hälytystä, meno 34 /
  paluu 32 C, venttiili 33 %, teho 30 kW, virtaus 0.6 m3/h).
  Ilmoitusajat siemenellä 0: 28 = 40, 29 = 80, 30 = 100, 0 = 0,
  10 = 45, 23 = 40, 27 = 120 min. Pro-hinnat yhteensä 480 €.
  Vanhat viat 0, 10, 23 ja 27 ovat yön 6 pohjassa samoina.
- Yön 5 uudet viat (21–27): 21 IV-koneen sulake F1 palanut (asunto 5,
  SAHKOMIES 190 €/60 min, itse vaihto 5 min), 22 IV-koneen kontaktori
  rikki (asunto 11, SAHKOMIES 240 €/75 min, ei itse), 23 lämmityksen
  sihti tukossa (asunto 1, LVI 160 €/45 min, itse puhdistus 10 min,
  teho 50 %), 24 IV:n paine-eroanturin letku irti (asunto 7, LVI
  140 €/45 min, itse kiinnitys 5 min, automaatio 240 Pa / todellinen
  80 Pa), 25 asunnon 4 vesivuoto/pääventtiili (HYSTERINEN, VALITON,
  LVI 200 €/60 min, itse sulku 5 min), 26 asukkaan oma patteriventtiili
  kiinni asunnossa 6 (ASUKAS ITSE, LVI 120 €/45 min, itse avaus 5 min),
  27 naapurin ilmoitus asunnosta 10 (NAAPURI, LVI 130 €/45 min,
  aiheeton, kirjaus sulkee, soitto uudelleen `SHIFT_CALLBACK_DELAY`
  15 min kuluttua; `report_acked` 0..2). Uudet kohteet:
  `OBJ_STRAINER` LAMMITYKSEN SIHTI (ROOM_HEAT 16,1) ja
  `OBJ_APT_LEAK` ASUNNON PAANEVENTTIILI (ROOM_APT4 18,1);
  `WORLD_OBJECT_COUNT` 24.
- IV-sähköviat: `iv.h` `IvState` (filter_clogged, fuse_blown,
  contactor_broken, hose_loose), `iv_fan_running`,
  `iv_auto_pressure_diff_pa` (240 jos letku irti), `iv_set_*`.
  IV-paneelissa toiminnot: sulake 5 min, letku 5 min, suodatin
  10 min; kontaktoria ei voi vaihtaa. Yleismittari (M paneelissa)
  IV-huoneessa kertoo sulakkeen/kontaktorin tilan.
- Vakavat viat ja seuraukset: `severe_def` = 9, 12, 14, 21, 22, 25.
  `shift_task_severe(task)`; pelkkä kirjaus ei riitä (LOGGED + huomio
  VALITON VAARA, KIRJAUS EI RIITA). Yön lopussa hoitamattomasta
  `shift_task_consequence` + `shift_consequence_text`: 14 vesivahinko
  150 €, 9/12 palovamma 80 €, 21/22 ilmanvaihtokatko 60 €, 25 asunnon
  vesivuoto 200 €. Veloitus budjetista (budget_left/budget_spent),
  `consequence[7]` ja CONSEQ-rivi tallennuksessa.
- Ilmoitusajat: siemenpohjainen LCG (`shift_set_seed`, `shift_seed`,
  `SHIFT_SEED_MAX` 1000000). Siemen 0 = entiset kiinteät ajat; siemen
  > 0: ensimmäinen 0–20 min, välit 12–41 min, viimeisin ≤ 266 min
  (n. klo 02:26). KIIREINEN puolittaa. Ajat `report_min[7]` ja
  REPORT-rivi. Uusi peli valitsee siemenen kellosta, skriptitila
  käyttää kiinteää `SCRIPT_SEED` 4242.
- Sää: `SHIFT_WEATHER_START_MIN` 240, `SHIFT_WEATHER_START_C` -5,
  `SHIFT_WEATHER_END_C` -18; `update_weather` laskee lineaarisesti
  klo 02:00–06:00, `heating_set_outdoor_temp`; menoveden tavoite
  nousee 42 → 52 C. `shift_init` asettaa `next_pump_stop` vain jos
  pumppu kolisee ja käy.
- Heating: `strainer_clogged` (teho 50 %), `apt_valve_closed` 0..12,
  `apartment_leak`, `heating_close_apartment_valve`,
  `heating_apartment_radiator_temp`, `heating_set_outdoor_temp`;
  `HeatingState` 17 kenttää.
- Asukassävyt: `shift_report_tone(task)` → HYSTERINEN,
  VALINPITAMATON, TEKNINEN, IKAANTYNYT, JARJESTELMA, ASUKAS ITSE,
  NAAPURI. Näkyy ilmoitusnäkymässä ja listoissa (ILMOITTAJA-rivi).
- Itse korjattavat: `world_object_action_label` / `world_do_action`
  (patteriventtiilin avaus/sulku 5 min, pumpun käynnistys 5 min,
  IV-suodattimen vaihto 10 min, moottorisuojan palautus 5 min,
  IV-sulake 5 min, IV-letku 5 min, sihti 10 min, asunnon pääventtiili
  5 min, asukkaan patteriventtiili 5 min). `task_self_fixed`:
  def 0 = patteri lämpiää, 10 = pumppu käy, 14 = ei vuotoa,
  18 = kirjaus tehty, 19 = suodatin vaihdettu, 20 = suoja palautettu
  ja pumppu käy, 21 = `!iv_fuse_blown()`, 22 = `!iv_contactor_broken()`,
  23 = `!strainer_clogged()`, 24 = `!iv_hose_loose()`, 25 = ei
  vuotoa/pääventtiili suljettu, 26 = asunnon 6 venttiili auki.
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
- Harjoittelutila: `shift_set_start_night(1..5)` ennen `shift_init`,
  `shift_start_night`, `shift_campaign_tasks`, `shift_nights_played`.
  `night_end_flow` tilastoi (`stats_record`) vain, jos
  `shift_start_night() == 1`; harjoitus ei mene tilastoihin.
- Erikoistyökalut: LAMPOKAMERA 300 EUR, YLEISMITTARI 200 EUR.
  `world_buy_tool`, `world_tool_owned`, `world_multimeter_test`;
  ostot veloitetaan `shift_spend_tools`. Molemmat tallentuvat
  WORLD-riville ja toimivat L-mittauksessa (kamera ilman kosketusta).
- Äänet: `audio_set_muted` / `audio_is_muted`, voimakkuus
  `AUDIO_VOL_QUIET/NORMAL/LOUD` (`audio_set_volume`, `audio_volume`,
  `audio_volume_text`, `audio_adjust_volume`), taustaäänet
  `audio_set_ambient` (IV-hurina konehuoneessa, tuuli pihalla).
  AUDIO-rivi tallentaa kaksi kenttää (muted volume).
- Tallennus (save.c/save.h): muoto `HUOLTO-SAVE 4` (lukee v1–v4);
  tallennuspaikat 1 = HUOLTO.SAV, 2 = HUOLTO1.SAV, 3 = HUOLTO2.SAV.
  Kirjoitus .TMP:hen, vanha kopioidaan .BAK:ksi, sitten nimeäminen.
  `SaveSlotInfo` ja `save_slot_info` antavat valikkoon yön,
  vaikeustason, kellon, budjetin ja harjoittelumerkinnän. Rivit:
  NIGHT, ELAPSED, PUMP_STOP, BUDGET_LEFT, BUDGET_SPENT, SPENT_TOTAL,
  HANDLED_TOTAL, BESTNIGHT, DIFFICULTY, STARTNIGHT, SEED, DEFS (7),
  TASK × 7 (9 kenttää), WORSE (7), REPORT (7), CONSEQ (7), HEAT (17),
  AUDIO (2), WORLD (4), IV (5: filter_clogged fuse_blown
  contactor_broken hose_loose pressure_sensor_fault), PLAYER,
  VISITED (maski), END. HEAT-rivillä paluuanturin tila 0–3 ja
  paineanturin tila 0–2; IV-rivi v2:ssa 1 kenttä, v3:ssa 4 ja
  v4:ssä 5 (puuttuvat kentät saavat 0).
- Karttanäkymä (0.22.0): floormap.c/floormap.h `floormap_draw` ja
  `floormap_show`; P avaa/sulkee (myös Enter ja Esc), HUD:n rivillä
  `P = KARTTA` (x = 76, F-teksti x = 220). Kartan käydyt huoneet:
  map.c/h `map_reset_visited`, `map_visit_room`, `map_room_visited`,
  `map_visited_count`, `map_visited_mask`, `map_set_visited_mask`.
  main.c merkitsee käydyt huoneet: uusi peli (nollaus + aloitus-
  huone), `enter_door`, `night_end_flow` (ROOM_HEAT) ja tallennuksen
  lataus (maski, huone ja käyty-merkintä). `map_set_room` ei merkitse
  käydyksi. Kartan ruudukko: `boxes[]` ja `short_names[24]`
  (indeksi 0 PIHA, 1–3 PORRAS A, 4–6 PORRAS B, 7–18 ASUNTO 1–12,
  19 KELLARI, 20 LAMMONJAKOHUONE, 21 IV-KONEHUONE, 22 SAHKOPAAKESKUS,
  23 VARASTO) – tarkista map.h:stä, jos huoneita muutetaan.
- Karttaa varten `shift_task_room(task)` (shift.c:n `defect_room[]`:
  0→asunto 12, 1–13→LJ-huone, 14→asunto 12, 15–17→LJ-huone,
  18→asunto 9, 19→IV-huone, 20→sähköpääkeskus, 21→IV-huone,
  22→IV-huone, 23→LJ-huone, 24→IV-huone, 25→asunto 4, 26→asunto 6,
  27→asunto 10, 28→LJ-huone, 29→IV-huone, 30→LJ-huone; -1 tyhjälle
  tai tuntemattomalle).
- Tilastot: stats.c/stats.h → HUOLTO.REC (`HUOLTO-STATS 2`,
  CAMPAIGNS, BEST_HANDLED, BEST_NIGHT, LOWEST_SPENT, HISTORY ≤ 20,
  CAMPAIGN-rivit; lukee myös v1:n). `stats_view_draw` /
  `stats_view_show` (TILASTOT-valikko). Kirjoitus HUOLTO.STX:n
  kautta. Testit käyttävät HUOLTO.TSR:ää.
- Ilmanvaihto: iv.c/iv.h (suodatin, sulake, kontaktori, letku,
  paine-eroanturi `pressure_sensor_fault` 0.22.0:ssa;
  `iv_pressure_sensor_fault` / `iv_set_pressure_sensor_fault`,
  `iv_auto_pressure_diff_pa` 240 myös anturivian aikana).
  Heating: sihti, asunnon pääventtiili ja vuoto, sää, paluuanturin
  johdinvika (`return_sensor_mode` 3) ja paineanturin tila 0–2
  (`pressure_sensor_mode`, `heating_return_wire_fault`,
  `heating_pressure_sensor_mode`, `heating_set_pressure_sensor_mode`);
  aiemmat viat paineanturi, virtauskytkin, menoanturin johdinvika,
  moottorinsuoja ja patteriventtiilin vuoto. Uusi `world.c`:n
  yleismittari ja IV-paneelin tekstit anturivioille.
- Itse korjattavat 0.22.0: `task_self_fixed` 28 = paluuanturin
  johdin korjattu (`!heating_return_wire_fault()`), 29 = IV:n
  paine-eroanturi kunnossa, 30 = paineanturi kunnossa (tila ei 2).
- Ohjeruutu: help.c/help.h, päivitetty 0.22.0:lle (P = KARTTA).
  H pelissä ja OHJEET valikoissa.
- Valikot (main.c): aloitusvalikko UUSI PELI / JATKA PELIA /
  HARJOITTELU / TILASTOT / OHJEET / LOPETA. UUSI PELI → vaikeustaso
  → tallennuspaikka (info) → varmistus → siemen kellosta.
  HARJOITTELU → vaikeustaso → tallennuspaikka → aloitusyö (1–6) →
  siemen. Esc-valikko (6 riviä): JATKA / TALLENNA PELI / AANET:
  PAALLA tai POIS / VOIMAKKUUS: HILJAINEN, NORMAALI tai KOVA /
  OHJEET / LOPETA. Yleismittari avautuu paneelissa M-näppäimellä.
- Sijaintivihje: `shift_report_location` ja `defect_where`;
  tehtävälistassa, huoltokirjassa, ilmoituksessa ja lokissa.
- Aiemmat toiminnallisuudet ennallaan: liikkuminen (Shift 4x),
  nopea aika (F, 8x), 24 huonetta ja 46 ovilinkkiä, 24 kohdetta,
  mittarinäkymä, L-mittaus, anturiviat, ilmoitukset ja
  kiireellisyysluokat, huoltokirja, ammattilaiset, budjetti,
  yönvaihto ja loppuyhteenveto (YOT PALVELTU dynaaminen).
- Hahmon piirto: `player_draw` (player.c) rakentaa vanhan ja uuden
  spriten alueen muistiin ja kirjoittaa kerralla
  `video_save_block` / `video_restore_block`. Älä riko tätä.
  Huoneen vaihto: main.c:n `enter_door` (map_set_room, player_init,
  player_set_dir, player_forget) ja sen jälkeen `draw_room`.

## Testaus ja tulokset 0.22.0:ssa

- `make WATCOM=/tmp/owsnap`: 0 varoitusta, 19 moduulia.
- `HUOLTO.EXE test`: `TEST OK`; rivit `TEST save=1`, `TEST nights=1`
  (yöt 1–6, 39 tehtävää), `TEST extra=1 tools=1 diff=1 worse=1
  save2=1 stats=1`. 0.22.0:n testit kattavat paluuanturin
  johdinvian (80/76 C), paineanturin tilan 2 (34/32 C) ja tilan 1,
  IV:n paine-eroanturin (80/240 Pa), yleismittarin tekstit,
  `shift_task_room`:n, kartan käyty-API:n, yön 6 läpipelaamisen
  (kaikki 7 tehtävää, 39/39, kulut 3680, budjetti 2320, arvosana
  KAMPANJA HOIDETTU ERINOMAISESTI), yön 4 ja 5 loppuarvosanat,
  tallennuksen v4, v3- ja v2-yhteensopivuuden ja kielteiset
  tallennustestit. Testit käyttävät tiedostoja HUOLTO.TST,
  HT.SAV/HT1.SAV/HT2.SAV ja HUOLTO.TSR sekä siivoavat ne itse.
- `HUOLTO.EXE shots`: `SHOTS OK`, 87 kuvaa (uudet SHOT82–SHOT87;
  SHOT81 on nyt yö 5 ja SHOT69/71 käyttävät 6 yön harjoittelua).
  Ajo kestää DOSBox-Stagingilla noin 20–25 minuuttia; aja taustalla
  (esim. nohup) ja anna timeoutiksi vähintään 1800 s.
- `HUOLTO.EXE play SMOKE.TXT`: 25/25 CHECK PASS, `RESULT OK`.
  Valitsee KIIREINEN-tason ja tallennuspaikan 2, tarkistaa
  aloitusarvot (DIFFICULTY 2, BUDGET_LEFT 900, START_NIGHT 1,
  SEED 4242, VOLUME 1), kävelee, tarkistaa VISITED 2, avaa
  karttanäkymän (P, S2B.RAW) ja sulkee sen (Esc), avaa
  tehtävälistan, avaa pelin ohjeruudun (H), siirtää kelloa 10 min
  (ADVANCE 10), kuittaa ilmoituksen, avaa huoltokirjan (K) ja
  tarkistaa ELAPSED 10 ja ACTIVE 1, mykistää äänet, säätää
  voimakkuuden KOVA-tasolle (VOLUME 2), avaa ohjeen, tallentaa
  Esc-valikosta paikkaan 2 ja lopettaa. Luo HUOLTO1.SAV ja
  HUOLTO1.BAK.
- `HUOLTO.EXE play LOAD.TXT`: 11/11 CHECK PASS, `RESULT OK` (lataa
  paikan 2 aloitusvalikosta JATKA PELIA -toiminnolla; tarkistaa mm.
  ROOM 19, VISITED 2, DIFFICULTY 2, MUTED 1, VOLUME 2, SEED 4242 ja
  BUDGET_LEFT 900).
- Skriptiajo on hidasta dummy-ohjaimella (SMOKE noin 2–3 min); anna
  timeoutiksi vähintään 260 s ja poista vanhat HUOLTO*.SAV/BAK/TMP-
  TIEDOSTOT ennen SMOKEA. Kopioi scripts/SMOKE.TXT ja LOAD.TXT
  build-hakemistoon ennen ajoa.
- Kuvat SHOT82–SHOT87 (kartta, paluuvesianturi, piilotettu paine,
  IV-anturivika, yö 6 tehtävälista ja yhteenveto) sekä
  skriptikuvat S2B (kartta pelissä), S4 ja S4B tarkistettiin silmin
  0.22.0:ssa (ks. VERSIOHISTORIA.TXT). Aiemmin 0.21.0:ssa
  tarkistettiin SHOT69–SHOT81 ja S0–S6, T0–T1. Aidot OPL2-äänet
  (myös voimakkuus, taustaäänet ja mykistys) ja vapaa pelaaminen
  oikeassa pelisilmukassa jäävät käyttäjän kokeiltaviksi: kerro se
  rehellisesti.
- Onnistunut testi ei riitä kuvaukseksi: kerro loppuvastauksessa
  mitä muuttui, miten testattiin, mitä ei voitu testata ja anna
  linkki uusimpaan HUOLTO.EXE-tiedostoon.

## Seuraavat askeleet

- Pyydä käyttäjää testaamaan 0.22.0 pelaamalla: yö 6 ja viat 28–30
  (paluuveden anturin johdinvika, IV:n paine-eroanturi viallinen,
  paineanturi piilottaa matalan paineen), karttanäkymä (P),
  harjoittelutila (aloitusyö 1–6) ja tallennuksen lataus vanhasta
  v3-tallennuksesta.
- Päähaara main on commitissa d7a0d8b (0.22.0), ja myös 0.22.0:n
  push meni suoraan mainiin cloud_git push -työkalulla. PR #7
  (https://github.com/Tenuke/Huoltomies-Yovuoro/pull/7) on
  suljettu/merkitty yhdistetyksi 0.21.0:n main-pushin yhteydessä,
  vaikka käyttäjä ei ollut vielä vahvistanut yhdistämistä. Kerro
  tämä rehellisesti seuraavalle käyttäjälle. Jos käyttäjä haluaa
  jatkaa PR-työtapaa, seuraava versio kannattaa viedä omaan
  haaraan ja avata uusi PR; älä muuta mainia force pushilla.
- Anturivikojen vaihe 3, kuudes yö ja karttanäkymä on nyt
  toteutettu. Jäljellä muistiossa jatkokehitys.md ovat lähinnä äänten
  viilaus käyttäjän palautteen mukaan (aitoja ääniä ei ole kuunneltu)
  sekä mahdolliset uudet ideat. Uudet ideat 0.22.0:n pohjalta on
  koottu muistion jatkokehitys.md osioon 6 (arvio 2026-12-24:
  asukaspalaute, yöraportit, visuaaliset vihjeet, arjen pienet
  huoltotyöt, työkaveri/delegointi, päivystyshaasteet, toinen talo,
  äänet ja 1.0-valmistelu). Käyttäjä ei ole vielä valinnut niistä;
  mitään koodia ei muutettu.
  Älä muuta aiemmin sovittua (hintoja, budjettia, ääniä, öiden 1–3
  sisältöä, 6 tehtävää/yö) kysymättä. Vioissa ja mittauksissa ei ole
  satunnaislukuja; vain ilmoitusajat käyttävät tallennettua siementä.

## Säännöt ja tavat

- Kysy käyttäjältä varmistus, ennen kuin muutat aiemmin sovittua
  (esim. huoneiden nimiä, tehtävän kulkua, budjettia tai ääniä).
- Päivitä aina: README.TXT (versio), VERSIOHISTORIA.TXT,
  PROJEKTI.md ja muistiot (tekniikka.md, useampi-yo.md,
  jatkokehitys.md, ai-testaus.md).
- Testaa: `make WATCOM=...` ilman varoituksia, DOSBox-Stagingilla
  `HUOLTO.EXE test` (TEST OK), `HUOLTO.EXE shots` (SHOTS OK,
  87 kuvaa) ja skriptit `HUOLTO.EXE play SMOKE.TXT` /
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
- 0.20.0 (osion 4 kymmenen ideaa ja yö 4): vikatyypit 14–20, yö 4,
  asukassävyt, erikoistyökalut (lämpökamera, yleismittari),
  pahentuminen (+50 €), äänten mykistys, vaikeustasot, tallennus
  HUOLTO-SAVE 2, kolme tallennuspaikkaa ja varmuuskopio, tilastot
  HUOLTO.REC ja ohjeruutu. Tarkat kuvaukset: README.TXT,
  VERSIOHISTORIA.TXT ja muistiot/useampi-yo.md.
- 0.21.0 (osion 5 ideat, yö 5 ja IV-koneen sähköviat): vikatyypit
  21–27, siemenpohjaiset ilmoitusajat, vakavien vikojen seuraukset,
  sää, tallennus HUOLTO-SAVE 3, tallennuspaikan tiedot, tilastoruutu
  ja historia (HUOLTO-STATS 2), harjoittelutila, sijaintivihje,
  äänenvoimakkuus ja taustaäänet.
- 0.22.0 (anturivikojen vaihe 3, yö 6 ja karttanäkymä): vikatyypit
  28–30 (paluuveden anturin johdinvika, IV:n paine-eroanturi,
  paineanturin piilottama matala paine), kuudes yö (39 tehtävää),
  karttanäkymä (P, floormap.c/h, VISITED), tallennus HUOLTO-SAVE 4,
  uudet CHECK/DUMP-kentät ja testit.
