# Ohjeet seuraavalle agentille – Huoltomies – Yövuoro

Tila: 2026-12-23, versio 0.17.0 (työhaarassa
`freebuff/07f49c24e966222862f0575a-016`, PR #7). Versio 0.17.0
toteutti usean yön kampanjan (3 yötä), 18 tehtävää, loppuyhteenvedon,
kahdeksan uutta vikaa öille 2 ja 3 (U1–U8) sekä skriptatun
pelitestauksen (script.c, `HUOLTO.EXE play <skripti>`). Versio 0.16.0
toteutti tallennuksen ja latauksen (HUOLTO.SAV, aloitusvalikko,
Esc-valikon TALLENNA PELI, save.c/save.h). Versio 0.15.0 (koko talo)
on yhdistetty päähaaraan (merge-commit 2bf5e60, PR #6). PR #7
pidetään avoinna, kunnes käyttäjä on tyytyväinen. Lue ensin
AGENTS.md ja PROJEKTI.md.

## Tilanne nyt

- Peli kääntyy Open Watcomilla (`make WATCOM=...`, ks. README.TXT).
- Toimii: liikkuminen, törmäykset, tutkiminen (Enter), tehtävälista (M),
  inventaario (I), huoltokirja (K), kuusi vikaa ja kuusi tehtävää,
  yövuoron kello 22:00–06:00, vikailmoitukset puhelimitse (klo 23:00
  asunto 5, 23:30 asunto 8 ja 00:00 asunto 3) ja kiireellisyysluokat,
  ammattilaisen tilaaminen ja huoltobudjetti (1000 €), vuoron
  yhteenveto, lämmönjakohuoneen mittarinäkymä, koko talo (24
  huonetta: piha, porrashuoneet A ja B, asunnot 1–12, kellari,
  lämmönjakohuone, ilmanvaihtokonehuone, sähköpääkeskus ja varasto),
  ovet huoneiden välillä,
  AdLib/OPL2-äänet, huoneen nimi peliruudun yläreunassa, lämpömittarin
  käyttö tutkimisessa (L esineen paneelissa) ja mittarinäkymässä
  (L mittaa meno- ja paluuputken), kolme anturivikaa: menoveden
  (jumissa 45 C), ulkolämpötilan (jumissa +10 C) ja käyttöveden
  (jumissa 58 C) lämpötila-anturit, uudet valmistellut tilat
  (paluuveden anturi 45 C, ulkoanturi -25 C ja käyttövesianturi
  22 C / vesi 75 C) sekä testinopeutus (Shift + nuoli liikuttaa 4x,
  F kytkee 8x nopean ajan; HUD:ssa "F = NOPEA AIKA x8").
  Peli käynnistyy aloitusvalikkoon, ja Esc-valikosta voi tallentaa
  (HUOLTO.SAV). Uusi peli tallentaa automaattisesti yön alussa.
- Pelissä on 24 huonetta (20 x 12 ruutua kukin). Hahmo liikkuu
  2 pikselin askelin.
- Usean yön kampanja (0.17.0): yönumero, siirtyvät tehtävät ja
  budjetti, loppuyhteenveto, 14 vikatyyppiä (0–13) ja öiden 2–3
  mallipohjat `6 7 10 3 4 12` ja `0 11 2 13 8 9`. U5:n pumppu
  käynnistetään paneelista; muut U1–U8 korjataan tarkalla
  kirjauksella ja ammattilaisella. Tarkat luvut: useampi-yo.md.
- Hahmon piirto: `player_draw` (player.c) rakentaa vanhan ja uuden
  spriten alueen muistiin ja kirjoittaa sen kerralla `video_save_block`
  / `video_restore_block` -funktioilla. Älä riko tätä: hahmon kuva ei
  saa välissä kadota eikä vanhoja palasia saa jäädä.
- Huoneen vaihto: main.c:n `enter_door` kutsuu map_set_room,
  player_init, player_set_dir ja player_forget; sen jälkeen draw_room
  piirtää huoneen, hahmon ja alapalkin. Älä riko tätä.
- Ovi on törmäyseste (TILE_DOOR). Oven kohdalla Enter siirtyy toiseen
  huoneeseen oven luo; alapalkki kertoo, minne ovi johtaa. Ovet ja
  niiden kohdehuoneet ovat taulukossa map.c:ssä (46 linkkiä, kaikki
  kaksisuuntaisia). Asuntojen ovissa näkyy asunnon numero 1–12.
- Kohdetieto: world.c:ssä on 22 kohdetta. Kohteet 0–7 ovat entiset
  (työkalukärry on nyt (4,10)), 8–18 muiden asuntojen patterit
  PATTERI (ASUNTO n), 19 ILMANVAIHTOKONE (VENT), 20 SAHKOPAAKESKUS
  (ELECTRIC) ja 21 VARASTON HYLLYT (STORAGE). Saman tilan kaikki
  koneet, kaapit ja hyllyt palauttavat saman kohteen. Muiden patterien lämpötila tulee funktiosta
  heating_network_radiator_temp() (meno- ja paluuveden
  keskilämpötila). Piha piirretään map.c:n draw_outside_tile-
  funktiolla ruutu kerrallaan.
- Huoneen nimi piirretään map_draw-funktiossa yläseinän päälle
  (draw_room_label, map.c). Hahmo ei pääse kilven päälle.
- Äänet: audio.c/audio.h kirjoittaa AdLib/OPL2-rekisterit suoraan
  portteihin 0x388/0x389 (ei DMA:ta eikä keskeytyksiä). main.c:n
  pelisilmukka ja ui.c:n ui_wait_key kutsuvat audio_refresh()-funktiota
  joka ruudulla. Äänien voimakkuudet ja sävyt ovat audio.c:n
  vakioissa. Testi- ja kuvatiloissa ääntä ei alusteta.
- Lämpömittari: työkalukärrystä saa LAMPOMITTARIN. world.c:ssä ovat
  world_has_thermometer, world_object_can_measure (patteri ja
  kiertovesipumppu), world_measure_object ja world_measure_pipes
  (meno- ja paluuputki mittarinäkymää varten). Mittaus luetaan
  todellisesta tilasta, ei automaation anturakerroksesta. main.c:n
  show_object_panel käsittelee L-näppäimen, meter_view_show käsittelee
  L-näppäimen mittarinäkymässä (meter_view_draw_with_result).
- Automaation säätö (heating.c): heating_update laskee kaksi vaihetta
  kokonaisluvuilla. Ensin perusventtiili (9 %) ja todellinen tila, sitten
  anturalukemat ja venttiilin korjaus (9 + 3 * (tavoite - mitattu
  menovesi), 0–100 %) sekä todellinen tila uudelleen. Venttiilin avaus
  vaikuttaa lämmönsiirtoon (9 % = täysi osuus). Terveen tilan luvut:
  42/38/1.4 bar/50 kW/1.1 m3/h, venttiili 9 %. Matala paine: venttiili
  33 %, siirto 60 % (meno 34, paluu 32).
- Anturiviat (heating.c):
  - menoveden anturi jumissa 45 C (`heating_set_supply_sensor_fault`):
    venttiili 0 %, todellinen meno/paluu 22 C;
  - ulkolämpötila-anturi jumissa +10 C
    (`heating_set_outdoor_sensor_fault`, OUTDOOR_SENSOR_STUCK):
    säätökäyrä laskee tavoitteen 30 C:een, todellinen meno 30 °C,
    paluu 26 °C, venttiili 15 %, patterin pinta 28 °C; matalalla
    paineella meno 26 °C, paluu 24 °C, venttiili 24 %, teho 30 kW;
    yhdessä menoanturivian kanssa tavoite 30 °C, auto 45 °C, venttiili
    0 %, meno 22 °C;
  - käyttöveden anturi jumissa tavoitearvossa 58 C
    (`heating_set_dhw_sensor_fault`): todellinen `heating_dhw_temp()`
    22 °C, automaation `heating_auto_dhw_temp()` 58 °C. Mittarinäkymän
    KAYTTOVESI-laatikon LAMPOTILA-rivi näyttää automaation lukemaa,
    kiekkomittari todellista.
  - `heating_init()` nollaa kaikki viat.
- Testinopeutus (main.c, shift.c, input.c): `input_shift_down()` lukee
  BIOSin shift-tilan (INT 16h AH=02h). `queue_move` ja
  `move_frame_step` hoitavat liikejonon (FAST_FACTOR 4).
  `shift_toggle_time_fast`, `shift_time_fast`, `shift_time_speed` ja
  `shift_tick_seconds` hoitavat nopean kellon (SHIFT_TIME_FAST 8);
  `shift_tick` laskee kuluneet reaaliset sekunnit. `draw_menu(sel,
  message)` piirtää Esc-valikon (JATKA / TALLENNA PELI / LOPETA),
  `run_menu` käsittelee tallennuksen ja näyttää viestin. `draw_start_menu`,
  `run_start_menu`, `start_session`, `confirm_new_game` ja
  `notice_show` hoitavat aloitusvalikon, vahvistuksen ja
  automaattitallennuksen virheilmoituksen.
- Tallennus (save.c/save.h): `save_game`, `save_load`, `save_valid`,
  `save_clear`, `save_set_file` ja `save_error_text`. Tiedosto on
  puhdasta tekstiä (HUOLTO-SAVE 1), kirjoitus HUOLTO.TMP:n kautta.
  Tarkistus tehdään väliaikaiseen rakenteeseen ennen tilan asetusta.
  Tilannekuvat: `ShiftState`/`shift_get_state`/`shift_set_state`,
  `HeatingState`/`heating_get_state`/`heating_set_state`,
  `WorldState`/`world_get_state`/`world_set_state`/`world_reset`,
  `player_place` ja `map_room_is_solid`. Testit käyttävät tiedostoa
  HUOLTO.TST.
- Makefile: 15 moduulia (save.obj ja script.obj) ja medium-malli
  `-mm`; small-malli `-ms` ylitti 64 kt:n koodirajan 0.16.0:ssa.
  Pidä `-mm` molemmissa kohdissa (CFLAGS ja linkitys).
- Päähaarassa `main` ovat versiot 0.1.0–0.15.0. Versio 0.15.0
  yhdistettiin 2026-12-23 (merge-commit 2bf5e60, PR #6). Uusi
  kehitystyö tehdään työhaarassa `freebuff/07f49c24e966222862f0575a-016`
  `main`-haaran päälle, commitit pushattaan heti ja pull request
  avataan ensimmäisen pushin jälkeen. Käyttäjä testasi 0.15.0:n ja
  pyysi yhdistämään sen päähaaraan sekä aloittamaan tallennuksen
  (0.16.0).

## Valmis: lisää anturivikoja (0.13.0)

- Tehtävä 5 (indeksi 4): "5. PATTERIT OVAT HAALEITA (ASUNTO 8)",
  ilmoitus klo 23:30, KIIREELLINEN. AUTOMAATIOASENTAJA 140 EUR /
  60 min (+50 EUR ilman tarkkaa kirjausta).
- Tehtävä 6 (indeksi 5): "6. LAMMIN VESI ON KYLMAA (ASUNTO 3)",
  ilmoitus klo 00:00, VALITON. AUTOMAATIOASENTAJA 110 EUR / 45 min
  (+50 EUR ilman tarkkaa kirjausta).
- Huoltobudjetti 1000 EUR (perushinnat 150 + 190 + 250 + 160 + 140 +
  110 = 1000 EUR). Kuusi vikaa vuoron alussa.
- Kirjaukset: lyhyt 1 min ei kelpaa vianrajaukseksi, tarkka
  luovutuskirjaus 3 min kelpaa. Uudet huomiot: ulkolämpötila-anturi ja
  käyttöveden lämpötila-anturi. Yhteenvedossa näytetään enintään
  12 huomiota.
- Asettelut: tehtävälista (M) 6 riviä, huoltokirja 6 riviä,
  yhteenveto 6 tehtävää ja 12 huomiota.
- Testit: TEST OK (uusi rivi "TEST sensors2=1 task56=1"), SHOTS OK
  (28 kuvaa). Tarkistetut kuvat: SHOT2, SHOT10, SHOT12, SHOT15, SHOT18,
  SHOT24 ja SHOT25–SHOT28.
- L-näppäintä mittarinäkymässä ja koko pelin pelaamista ei voi testata
  automaattisesti; pyydä käyttäjää kokeilemaan pelaamalla.

## Valmis: testinopeutus (0.14.0)

- Shift + nuoli: liike 4x (20 px / painallus, 8 px / ruutu).
- F: nopea aika 8x päälle/pois; HUD-merkintä ja valikon ohjeet.
- Testit: TEST OK (uusi rivi "TEST fast=1"), SHOTS OK (30 kuvaa).
  Kuvat SHOT29 ja SHOT30 tarkistettiin.
- Käyttäjä testasi 0.14.0:n 2026-12-23: nopeutukset (Shift + nuoli
  ja F) toimivat pelatessa hyvin. Automaattisesti näppäimiä ei voi
  testata.

## Valmis: koko talo (0.15.0)

- 24 huonetta: PIHA (0), PORRASH. A 1.–3. KRS (1–3), PORRASH. B
  1.–3. KRS (4–6), ASUNTO 1–12 (7–18), KELLARI (19),
  LAMMONJAKOHUONE (20), ILMANVAIHTOKONEHUONE (21), SAHKOPAAKESKUS (22)
  ja VARASTO (23). Vanha KAYTAVA poistettiin.
- Piha piirretään ruutu kerrallaan (draw_outside_tile): tiilitalon
  julkisivu, sisäänkäynnit A ja B, lumiset polut, puut ja lumiukko.
- Asunnoissa on kolmea pohjaratkaisua (A, B ja C) peilikuvineen sekä
  kalusteet, matot, ikkunat, keittiö ja kylpyhuone. Ovissa numerot
  1–12.
- Kellari yhdistää LAMMONJAKOHUONEEN, VENT:n, ELECTRIC:n, STORAGE:n
  ja porrashuone A1:n. Ovitaulussa on 46 linkkiä (kaikki
  kaksisuuntaisia). LAMMONJAKOHUONEEN ovi on nyt (2,11) ja
  työkalukärry (4,10).
- world.c/world.h: 22 kohdetta. Kohteet 8–18 ovat muiden asuntojen
  pattereita PATTERI (ASUNTO n) (paneeli: PATTERI ON LAMMIN / HAALEA /
  KYLMAA ja EI TOIMENPITEITA / TARKISTA LAMMITYSVERKKO, mitattavissa
  L:llä), 19 ILMANVAIHTOKONE (VENT), 20 SAHKOPAAKESKUS (ELECTRIC) ja
  21 VARASTON HYLLYT (STORAGE). Saman tilan kaikki koneet, kaapit ja
  hyllyt palauttavat saman kohteen (world_object_at).
  heating_network_radiator_temp() antaa muiden patterien lämpötilan
  (meno- ja paluuveden keskilämpötila, terveessä tilassa 40 C).
- Testit: TEST OK (uusi rivi "TEST rooms=1 doors=1 walk=1 objects=1
  tiles=1"), SHOTS OK (43 kuvaa, uudet SHOT31–SHOT43, SHOT19 on nyt
  porrashuone A 1. kerros). Tarkistetut kuvat: SHOT1, SHOT19, SHOT20
  ja SHOT31–SHOT43.
- Pelaamista oikeassa pelisilmukassa (kävely, ovet, tutkiminen) ei voi
  testata automaattisesti; pyydä käyttäjää kokeilemaan pelaamalla.
- Tallennuksen ja usean yön suunnitelma siirrettiin versioihin 0.16.0
  ja 0.17.0 (0.16.0 toteutettu, ks. seuraava osio).

## Valmis: tallennus ja lataus (0.16.0)

- Uusi moduuli save.c/save.h: `save_game`, `save_load`, `save_valid`,
  `save_clear`, `save_set_file` ja `save_error_text`.
- Tiedosto HUOLTO.SAV on puhdasta tekstiä (HUOLTO-SAVE 1). Rivit:
  NIGHT, ELAPSED, PUMP_STOP, BUDGET_LEFT, BUDGET_SPENT, SPENT_TOTAL,
  HANDLED_TOTAL, DEFS, kuusi TASK-riviä, HEAT, WORLD, PLAYER ja END.
  Kirjoitus HUOLTO.TMP:n kautta; virheessä vanha tallennus jää
  paikalleen. Tarkistus tehdään väliaikaiseen rakenteeseen ennen
  tilan asetusta, joten rikkinäinen tallennus ei muuta nykyistä tilaa.
- Formaatti sisältää jo 0.17.0:n kentät (NIGHT 1–3, DEFS, carried,
  HANDLED_TOTAL, SPENT_TOTAL). 0.16.0:ssa yö on 1, DEFS 0 1 2 3 4 5,
  HANDLED_TOTAL 0 ja carried 0. Budjetit ovat long-tyyppisiä
  (16-bittisen intin raja 32767).
- heating.c: paluuveden anturivika (U2) ja anturitilat 0/1/2
  ulkoanturille (+10 / -25 C) ja käyttövesianturille (58 / 22 C ja
  vesi 75 C) sekä HeatingState-get/set. U2/U3/U4-laskenta ja
  testit olivat valmiina 0.16.0:ssa; 0.17.0:n tehtävät ja vikatyypit
  6–13 otettiin käyttöön 0.17.0:ssa.
- main.c: aloitusvalikko (UUSI PELI / JATKA PELIA / LOPETA),
  vahvistus vanhan tallennuksen päälle, automaattitallennus uuden
  pelin alussa, Esc-valikko JATKA / TALLENNA PELI / LOPETA,
  tallennusviesti ja tallennuksen poisto yhteenvedon jälkeen.
- Makefile: build/save.obj ja medium-malli -mm (small-malli -ms
  ylitti 64 kt:n koodirajan). 14 moduulia.
- Testit: TEST OK (uusi rivi "TEST save=1"), SHOTS OK (45 kuvaa,
  uudet SHOT44 ja SHOT45, SHOT30 päivitetty). Tarkistetut kuvat:
  SHOT30, SHOT44 ja SHOT45. Testit käyttävät HUOLTO.TST:tä eivätkä
  koske pelaajan HUOLTO.SAV-tiedostoon.
- Aloitus- ja Esc-valikkojen näppäilyä, LOPETA-valintaa,
  uudelleenkäynnistystä ja tallennuksen syntymistä oikeassa
  pelisilmukassa ei voi testata automaattisesti; pyydä käyttäjää
  kokeilemaan pelaamalla.

## Valmis: usean yön kampanja ja uudet viat (0.17.0)

Toteutettu 2026-12-23 samaan työhaaraan. Käyttäjän valinnat: kolme
yötä, 1000 €/yö siirtyvällä säästöllä, automaattinen tallennus yön
alussa + TALLENNA PELI Esc-valikosta, uusia vikoja öille 2 ja 3
sekä väsymys pois. Käyttäjä pyysi myöhemmin lisää uusia vikoja
uusille öille, joten niitä on nyt kahdeksan (U1–U8, neljä kummallakin
yöllä). Tarkempi kuvaus: [Useampi yö](muistiot/useampi-yo.md).

- Kolme yötä, yönumero näkymissä, `shift_finish_night()` ja
  `shift_next_night()`, siirtyvät tehtävät ja budjetti,
  loppuyhteenveto `URAN YHTEENVETO` ja tallennuksen poisto vasta
  kampanjan lopussa.
- Tuoreet mallipohjat: yö 1 `0 1 2 3 4 5`, yö 2 `6 7 10 3 4 12`,
  yö 3 `0 11 2 13 8 9`. Jokainen laite pysyy omassa paikassaan.
- Uudet viat: U1 säätöventtiili jumissa (150 €/60 min), U2 paluuveden
  anturi 45 C (110 €/45 min, ilmoitus 22:30), U3 ulkoanturi -25 C
  (140 €/60 min), U4 käyttövesianturi 22 C / vesi 75 C (110 €/45 min),
  U5 pumppu pysähtynyt (250 €/90 min, pelaaja voi käynnistää
  paneelista), U6 paluuveden anturi 25 C (150 €/60 min, tavoite 55 C),
  U7 käyttövesianturi 45 C / vesi 75 C (190 €/75 min) ja U8
  menoanturi 60 C (200 €/90 min, venttiili 0 %, verkko kylmä).
- heating.c: anturitilat meno 0–2, paluu 0–2, ulko 0–2, käyttövesi
  0–3. save.c: DEFS 0–13 ja HEAT-validointi.
- script.c/script.h: `HUOLTO.EXE play <skripti>`, komennot WAIT,
  KEY, HOLD, SHIFT, ADVANCE, SHOT, DUMP, CHECK ja QUIT. Skriptit
  scripts/SMOKE.TXT ja scripts/LOAD.TXT. Skriptitilassa seinäkello
  on pysäytetty. Ohjeet: [AI-testaus](muistiot/ai-testaus.md).
- Testit: Open Watcom 15 moduulia (script.obj), 0 varoitusta,
  TEST OK (`TEST nights=1`), SHOTS OK (57 kuvaa, uudet SHOT46–SHOT57
  ja päivitetty SHOT44), SMOKE.TXT 9/9 PASS ja LOAD.TXT 4/4 PASS
  (`RESULT OK`). Kuvat SHOT44, SHOT46–SHOT57 ja skriptikuvat S1–S3
  tarkistettiin silmin.
- Kehitysideat 0.18.0:ta varten (H-ohjeet, äänten mykistys,
  tallennuksen varmuuskopio, lisäviat, vaikeustasot, tilastot) ovat
  muistiossa [Jatkokehitys](muistiot/jatkokehitys.md), osiossa 4.

## Seuraavat askeleet

- Pyydä käyttäjää testaamaan 0.17.0 pelaamalla: yö 1:n jälkeen
  jatkaminen yöhön 2, uudet viat U5–U8, U5:n pumpun käynnistys
  paneelista, tallennus ja lataus kesken kampanjan sekä yö 3 ja
  loppuyhteenveto.
- Pidä PR #7 avoinna:
  https://github.com/Tenuke/Huoltomies-Yovuoro/pull/7
  Kysy käyttäjältä varmistus päähaaraan yhdistämisestä vasta, kun
  käyttäjä on tyytyväinen.
- Kun käyttäjä pyytää lisää, toteuta muistion jatkokehitys.md
  osion 4 tärkeysjärjestystä (arvioitu 2026-12-24: 1. H-ohjeruutu,
  2. "ei vikaa" -ilmoitukset, 3. itse korjattavat viat, 4. uudet
  vikatyypit, 5. erikoistyökalut, 6. laiminlyönnin seuraukset,
  7. äänten mykistys, 8. vaikeustasot, 9. pienet, 10. äänten
  viilaus). Toteuta käyttäjän valitsema järjestys. Älä muuta
  aiemmin sovittua (hintoja, budjettia, ääniä) kysymättä.

## Säännöt ja tavat

- Kysy käyttäjältä varmistus, ennen kuin muutat aiemmin sovittua
  (esim. huoneiden nimiä, tehtävän kulkua, budjettia tai ääniä).
- Päivitä aina: README.TXT (versio), VERSIOHISTORIA.TXT, PROJEKTI.md
  ja muistiot/tekniikka.md (muutosloki).
- Testaa: `make WATCOM=...` ilman varoituksia, DOSBox-Stagingilla
  `HUOLTO.EXE test` (TEST OK), `HUOLTO.EXE shots` (SHOTS OK,
  57 kuvaa) ja skriptit `HUOLTO.EXE play SMOKE.TXT` /
  `HUOLTO.EXE play LOAD.TXT` (PLAY.LOG: RESULT OK; ks.
  muistiot/ai-testaus.md). Tarkista kuvien visuaalinen ulkoasu
  silmin ja kerro rehellisesti, mitä ei voi testata
  automaattisesti (äänet, vapaa pelaaminen).
- Onnistunut testi ei riitä kuvaukseksi: kerro loppuvastauksessa
  mitä muuttui, miten testattiin, mitä ei voitu testata ja anna
  linkki uusimpaan HUOLTO.EXE-tiedostoon.
- Commitit suomeksi ilman ääkkösiä, loppuun:
  `🤖 Generated with Freebuff`
  `Co-Authored-By: Freebuff <noreply@freebuff.com>`
- Pushaa heti (cloud_git). Pidä PR avoinna, kunnes käyttäjä on
  tyytyväinen, ja kysy sitten varmistus päähaaraan yhdistämisestä.
- Vastaa käyttäjälle lyhyesti ja selkeästi suomeksi. Käyttäjä osaa
  koodata vain vähän ja testaa pelaamalla.
- Älä käytä `npx convex`- tai muita pilvipalveluita; tämä on
  DOS-projekti.
