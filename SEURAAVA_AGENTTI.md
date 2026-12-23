# Ohjeet seuraavalle agentille – Huoltomies – Yövuoro

Tila: 2026-12-23, versio 0.15.0 (työhaarassa
`freebuff/07f49c24e966222862f0575a`, PR #6). Versio 0.15.0 toteutti
koko talon: piha ja julkisivu, porrashuoneet A ja B, asunnot 1–12,
kellari, ilmanvaihtokonehuone, sähköpääkeskus ja varasto. Seuraava
vaihe (0.16.0–0.17.0: tallennus ja useampi yö) on suunniteltu, ja
käyttäjän valinnat on kirjattu (muistiot/useampi-yo.md). Öiden 2–3
uusien vikojen ehdotus odottaa käyttäjän vahvistusta ennen
toteutusta. Lue ensin AGENTS.md ja PROJEKTI.md.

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
  (jumissa 58 C) lämpötila-anturit sekä testinopeutus (Shift + nuoli
  liikuttaa 4x, F kytkee 8x nopean ajan; HUD:ssa "F = NOPEA AIKA
  x8").
- Pelissä on 24 huonetta (20 x 12 ruutua kukin). Hahmo liikkuu
  2 pikselin askelin.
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
  `shift_tick` laskee kuluneet reaaliset sekunnit. `draw_menu` piirtää
  valikon (myös kuvaa SHOT30 varten).
- Päähaarassa `main` ovat nyt kaikki versiot 0.1.0–0.14.0. Versiot
  0.13.0 ja 0.14.0 yhdistettiin 2026-12-23 (merge-commit ace2a77,
  PR #5 suljettu). Uusi kehitystyö tehdään työhaarassa `main`-haaran
  päälle, commitit pushattaan heti ja pull request avataan
  ensimmäisen pushin jälkeen.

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
  ja 0.17.0.

## Seuraava vaihe: tallennus ja useampi yö (0.16.0–0.17.0)

Versio 0.15.0 käytettiin koko talon rakentamiseen, joten tallennus ja
useampi yö toteutetaan vasta seuraavissa versioissa. Käyttäjä valitsi
seuraavaksi vaiheeksi tallennuksen ja usean yön. Suunnitelma on
tiedostossa muistiot/useampi-yo.md. Käyttäjän valinnat (2026-12-23):
kolme yötä, 1000 €/yö siirtyvällä säästöllä, automaattinen tallennus
yön alussa + TALLENNA PELI Esc-valikosta, uusia vikoja öille 2 ja 3
sekä väsymys pois. Suunnitelman pääkohdat:

- 0.16.0 Tallennus ja lataus: tiedosto HUOLTO.SAV (yksi tallennus),
  aloitusvalikko (UUSI PELI / JATKA PELIA / LOPETA), Esc-valikkoon
  TALLENNA PELI ja automaattinen tallennus yön alussa. Uusi moduuli
  save.c/save.h sekä tilannekuvat shift-, heating-, world- ja
  player-moduuleihin. Tallennus sisältää myös DEFS-rivin
  (tehtäväpaikkojen vikatyypit 0–9) ja yhdeksän HEAT-arvoa.
- 0.17.0 Useampi yö: kolme yötä samassa talossa, yönumero ja
  yhteenveto, budjetin ja hoitamattomien tehtävien siirto
  seuraavalle yölle, yön päättäminen shift_finish_night()- ja
  yönvaihto shift_next_night()-funktioilla, loppuyhteenveto ja
  tallennuksen poisto kampanjan lopussa. Öillä 2 ja 3 on uudet
  tehtäväpaikkakohtaiset mallipohjat ja neljä uutta vikaa (U1–U4,
  ks. suunnitelma).
- Uusien vikojen ehdotus (U1 säätöventtiili jumissa, U2 paluuveden
  anturi 45 C, U3 ulkoanturi -25 C, U4 käyttövesianturi 22 C /
  vesi 75 C) odottaa käyttäjän vahvistusta. Jos käyttäjä muuttaa
  ehdotusta, päivitä suunnitelma ennen toteutusta.

Kun käyttäjä on vahvistanut uusien vikojen ehdotuksen, toteuta ensin
0.16.0 (tallennus ja lataus) ja sitten 0.17.0 (useampi yö). Testaa
(make, HUOLTO.EXE test, HUOLTO.EXE shots), committaa ja
pushaa samaan työhaaraan (freebuff/07f49c24e966222862f0575a).
PR #6 on avoinna:
https://github.com/Tenuke/Huoltomies-Yovuoro/pull/6
Pidä PR #6 avoinna, kunnes käyttäjä on tyytyväinen, ja kysy sitten
varmistus päähaaraan yhdistämisestä.

Muut kehityssuunnat (äänten viilaus ja anturiviat vaihe 3) jäävät
odottamaan myöhempää vaihetta (muistiot/jatkokehitys.md).

## Säännöt ja tavat

- Kysy käyttäjältä varmistus, ennen kuin muutat aiemmin sovittua
  (esim. huoneiden nimiä, tehtävän kulkua, budjettia tai ääniä).
- Päivitä aina: README.TXT (versio), VERSIOHISTORIA.TXT, PROJEKTI.md
  ja muistiot/tekniikka.md (muutosloki).
- Testaa: `make WATCOM=...` ilman varoituksia, DOSBox-Stagingilla
  `HUOLTO.EXE test` (TEST OK) ja `HUOLTO.EXE shots` (SHOTS OK,
  43 kuvaa).
- Liikkumista, ovien käyttöä, mittarinäkymän L-näppäintä, paneelien
  toimintoja ja ääniä ei voi testata automaattisesti kunnolla; kerro se
  rehellisesti ja pyydä käyttäjää kokeilemaan pelaamalla.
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
