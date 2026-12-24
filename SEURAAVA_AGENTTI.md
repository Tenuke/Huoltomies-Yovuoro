# Ohjeet seuraavalle agentille – Huoltomies – Yövuoro

Tila: 2026-12-24, versio 0.21.0 päähaarassa `main` (commit
`3bcb85a`). Versio 0.21.0 toteutti käyttäjän hyväksynnällä kaikki
muistion [Jatkokehitys](muistiot/jatkokehitys.md) osion 5 ideat sekä
käyttäjän toivomat IV-koneen sähköviat (palanut sulake, hajonnut
kontaktori). Aiemmat versiot: 0.20.0 (osion 4 kymmenen ideaa ja yö
4), 0.17.0 (usean yön kampanja, 3 yötä, U1–U8, skriptattu
pelitestaus), 0.16.0 (tallennus ja lataus), 0.15.0 (koko talo). HUOM:
`cloud_git push` työkalun push vei commitin suoraan päähaaraan main
(aiemmin main oli 2bf5e60), jolloin GitHub merkitsi PR #7:n
automaattisesti yhdistetyksi ja sulki sen. PR #7 otsikko ja kuvaus
jäivät 0.20.0:aan, eikä niitä voitu päivittää eikä PR:ää pitää
auki tässä ympäristössä (ei GitHub-tunnuksia eikä työkalua toiseen
haaraan puskaamiseen). Älä yritä palauttaa mainia force pushilla
ilman käyttäjän varmistusta. Lue ensin AGENTS.md ja PROJEKTI.md.

## Tilanne nyt

- Peli kääntyy Open Watcomilla 0 varoituksella: 18 moduulia,
  medium-malli `-mm` (ks. Makefile; älä vaihda small-malliin).
- Kampanja: 5 yötä (`SHIFT_NIGHTS`), 7 tehtäväpaikkaa
  (`SHIFT_TASK_COUNT`), 32 tehtävää (`SHIFT_CAMPAIGN_TASKS`),
  vikatyypit 0–27 (`SHIFT_DEF_COUNT` 28). Paikka 7 (indeksi 6) on
  tyhjä öillä 1–3 (`-1`). Yömallipohjat `shift.c`:
  - yö 1: `0 1 2 3 4 5 -1`
  - yö 2: `6 7 10 3 4 12 -1`
  - yö 3: `0 11 2 13 8 9 -1`
  - yö 4: `14 15 16 17 18 19 20`
  - yö 5: `21 22 23 24 25 26 27`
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
- Tallennus (save.c/save.h): muoto `HUOLTO-SAVE 3` (lukee v1, v2 ja
  v3); tallennuspaikat 1 = HUOLTO.SAV, 2 = HUOLTO1.SAV, 3 =
  HUOLTO2.SAV. Kirjoitus .TMP:hen, vanha kopioidaan .BAK:ksi, sitten
  nimeäminen. `SaveSlotInfo` ja `save_slot_info` antavat valikkoon
  yön, vaikeustason, kellon, budjetin ja harjoittelumerkinnän.
  Rivit: NIGHT, ELAPSED, PUMP_STOP, BUDGET_LEFT, BUDGET_SPENT,
  SPENT_TOTAL, HANDLED_TOTAL, BESTNIGHT, DIFFICULTY, STARTNIGHT,
  SEED, DEFS (7), TASK × 7 (9 kenttää), WORSE (7), REPORT (7),
  CONSEQ (7), HEAT (17), AUDIO (2), WORLD (4), IV (4), PLAYER, END.
- Tilastot: stats.c/stats.h → HUOLTO.REC (`HUOLTO-STATS 2`,
  CAMPAIGNS, BEST_HANDLED, BEST_NIGHT, LOWEST_SPENT, HISTORY ≤ 20,
  CAMPAIGN-rivit; lukee myös v1:n). `stats_view_draw` /
  `stats_view_show` (TILASTOT-valikko). Kirjoitus HUOLTO.STX:n
  kautta. Testit käyttävät HUOLTO.TSR:ää.
- Ilmanvaihto: iv.c/iv.h (suodatin, sulake, kontaktori, letku).
  Heating: sihti, asunnon pääventtiili ja vuoto, sää; aiemmat viat
  paineanturi, virtauskytkin, menoanturin johdinvika, moottorinsuoja
  ja patteriventtiilin vuoto.
- Ohjeruutu: help.c/help.h, päivitetty 0.21.0:lle. H pelissä ja
  OHJEET valikoissa.
- Valikot (main.c): aloitusvalikko UUSI PELI / JATKA PELIA /
  HARJOITTELU / TILASTOT / OHJEET / LOPETA. UUSI PELI → vaikeustaso
  → tallennuspaikka (info) → varmistus → siemen kellosta.
  HARJOITTELU → vaikeustaso → tallennuspaikka → aloitusyö (1–5) →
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

## Testaus ja tulokset 0.21.0:ssa

- `make WATCOM=/tmp/owsnap`: 0 varoitusta, 18 moduulia.
- `HUOLTO.EXE test`: `TEST OK`; rivit `TEST save=1`, `TEST nights=1`,
  `TEST extra=1 tools=1 diff=1 worse=1 save2=1 stats=1`.
  0.21.0:n testit kattavat siemenen, sään, vikatyypit 21–27,
  harjoittelun, seuraukset, äänenvoimakkuuden, v3-tallennuksen,
  tallennuspaikan tiedot, v2-yhteensopivuuden, tilastohistorian ja
  v1-tilastotiedoston. Testit käyttävät tiedostoja HUOLTO.TST,
  HT.SAV/HT1.SAV/HT2.SAV ja HUOLTO.TSR sekä siivoavat ne itse.
- `HUOLTO.EXE shots`: `SHOTS OK`, 81 kuvaa (uudet SHOT69–SHOT81).
  Ajo kestää DOSBox-Stagingilla noin 12–13 minuuttia; aja taustalla
  (esim. nohup) ja anna timeoutiksi vähintään 1700 s.
- `HUOLTO.EXE play SMOKE.TXT`: 24/24 CHECK PASS, `RESULT OK`.
  Valitsee KIIREINEN-tason ja tallennuspaikan 2, tarkistaa
  aloitusarvot (DIFFICULTY 2, BUDGET_LEFT 900, START_NIGHT 1,
  SEED 4242, VOLUME 1), kävelee, avaa tehtävälistan, avaa pelin
  ohjeruudun (H), siirtää kelloa 10 min (ADVANCE 10), kuittaa
  ilmoituksen, avaa huoltokirjan (K) ja tarkistaa ELAPSED 10 ja
  ACTIVE 1, mykistää äänet, säätää voimakkuuden KOVA-tasolle
  (VOLUME 2), avaa ohjeen, tallentaa Esc-valikosta paikkaan 2 ja
  lopettaa. Luo HUOLTO1.SAV ja HUOLTO1.BAK. `ADVANCE`-komennon
  lukuvirhe korjattiin 0.21.0:ssa (script.c).
- `HUOLTO.EXE play LOAD.TXT`: 10/10 CHECK PASS, `RESULT OK` (lataa
  paikan 2 aloitusvalikosta JATKA PELIA -toiminnolla; tarkistaa mm.
  ROOM 19, DIFFICULTY 2, MUTED 1, VOLUME 2, SEED 4242 ja
  BUDGET_LEFT 900).
- Skriptiajo on hidasta dummy-ohjaimella (SMOKE noin 2–3 min); anna
  timeoutiksi vähintään 260 s ja poista vanhat HUOLTO*.SAV/BAK/TMP-
  TIEDOSTOT ennen SMOKEA. Kopioi scripts/SMOKE.TXT ja LOAD.TXT
  build-hakemistoon ennen ajoa.
- Kuvat SHOT69–SHOT81 ja skriptikuvat S0–S6, T0–T1 tarkistettiin
  silmin 0.21.0:ssa (ks. VERSIOHISTORIA.TXT). Aidot OPL2-äänet
  (myös voimakkuus, taustaäänet ja mykistys) ja vapaa pelaaminen
  oikeassa pelisilmukassa jäävät käyttäjän kokeiltaviksi: kerro se
  rehellisesti.
- Onnistunut testi ei riitä kuvaukseksi: kerro loppuvastauksessa
  mitä muuttui, miten testattiin, mitä ei voitu testata ja anna
  linkki uusimpaan HUOLTO.EXE-tiedostoon.

## Seuraavat askeleet

- Pyydä käyttäjää testaamaan 0.21.0 pelaamalla: yö 5 ja viat 21–27
  (IV-sulake, IV-kontaktori, sihti, anturin letku, asunnon vesivuoto,
  asukkaan oma venttiili, naapurin ilmoitus ja soitto takaisin),
  ilmoitusaikojen vaihtelu, vakavien vikojen seuraukset, pakkasen
  kiristyminen, harjoittelutila (aloitusyö 1–5), tilastoruutu ja
  historia, tallennuspaikan tiedot, sijaintivihjeet, äänenvoimakkuus
  ja taustaäänet.
- PR #7 (https://github.com/Tenuke/Huoltomies-Yovuoro/pull/7) on
  suljettu/merkitty yhdistetyksi 0.21.0:n main-pushin yhteydessä,
  vaikka käyttäjä ei ollut vielä vahvistanut yhdistämistä. Kerro
  tämä rehellisesti seuraavalle käyttäjälle. Jos käyttäjä haluaa
  jatkaa PR-työtapaa, seuraava versio kannattaa viedä omaan
  haaraan ja avata uusi PR; älä muuta mainia force pushilla.
- Osion 5 ideat ja IV-koneen sähköviat on nyt toteutettu. Jäljellä
  muistiossa jatkokehitys.md ovat lähinnä äänten viilaus käyttäjän
  palautteen mukaan (aitoja ääniä ei ole kuunneltu) sekä mahdolliset
  uudet ideat (toinen talo, työkaverit/delegointi, lisää vikoja).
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
  81 kuvaa) ja skriptit `HUOLTO.EXE play SMOKE.TXT` /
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
