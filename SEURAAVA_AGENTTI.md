# Ohjeet seuraavalle agentille – Huoltomies – Yövuoro

Tila: 2026-12-23, versio 0.12.0 (haarassa
freebuff/07f49c24e966222862f0575a, PR #4 avoinna). Lue ensin AGENTS.md
ja PROJEKTI.md.

## Tilanne nyt

- Peli kääntyy Open Watcomilla (`make WATCOM=...`, ks. README.TXT).
- Toimii: liikkuminen, törmäykset, tutkiminen (Enter), tehtävälista (M),
  inventaario (I), huoltokirja (K), neljä vikaa ja neljä tehtävää,
  yövuoron kello 22:00–06:00, vikailmoitukset puhelimitse (klo 23:00
  asunto 5) ja kiireellisyysluokat, ammattilaisen tilaaminen ja
  huoltobudjetti (750 €), vuoron yhteenveto, lämmönjakohuoneen
  mittarinäkymä, useampi huone (lämmönjakohuone, käytävä ja asunto
  12), ovet huoneiden välillä, AdLib/OPL2-äänet, huoneen nimi
  peliruudun yläreunassa, lämpömittarin käyttö tutkimisessa (L
  esineen paneelissa) ja mittarinäkymässä (L mittaa meno- ja
  paluuputken) sekä menoveden lämpötila-anturin vika
  (automaatio säätää venttiiliä mitatusta menovedestä).
- Peli on kolmessa huoneessa (20 x 12 ruutua kukin). Hahmo liikkuu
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
  niiden kohdehuoneet ovat taulukossa map.c:ssä.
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
- Anturivika: heating_set_supply_sensor_fault(1) jumittaa menoveden
  anturin 45 C:een; heating_supply_sensor_fault() kertoo tilan.
  Automaatio sulkee venttiilin (0 %) ja todellinen meno/paluu ovat
  22 C. Tehtävän 4 valmistuminen (AUTOMAATIOASENTAJA) poistaa vian.
- Päähaarassa `main` ovat versiot 0.1.0–0.11.0 (0.11.0 merge-commit
  317ffe4, PR #3 suljettu). Versio 0.12.0 on haarassa
  freebuff/07f49c24e966222862f0575a; PR #4:
  https://github.com/Tenuke/Huoltomies-Yovuoro/pull/4
  Pidä PR #4 avoinna, pushaa commitit heti samaan haaraan. Yhdistä
  päähaaraan vasta, kun käyttäjä on tyytyväinen ja vahvistaa.

## Valmis: anturiviat ja mittausten ristiintarkistus (0.12.0)

- Menoveden lämpötila-anturi jumissa 45 C:ssa: automaation näyttö
  MENOVESI 45 C, VENTTIILI 0 %; analogiset mittarit MENOVESI 22 C,
  PALUUVESI 22 C, 0 kW; kosketusmittarilla putket 22 C.
- Tehtävä 4 (indeksi 3): "4. PATTERIT OVAT KYLMIA (ASUNTO 5)",
  ilmoitus klo 23:00, KIIREELLINEN. AUTOMAATIOASENTAJA 160 EUR /
  60 min (+50 EUR ilman tarkkaa kirjausta). Huoltobudjetti 750 EUR
  (perushinnat 150 + 190 + 250 + 160 = 750 EUR).
- Kirjaukset: lyhyt 1 min ei kelpaa vianrajaukseksi, tarkka
  luovutuskirjaus 3 min kelpaa. Huomiot: uusi rivi, jos anturivika on
  voimassa.
- Testit: TEST OK (uusi rivi "TEST sensor=1 pipes=1 task4=1"), SHOTS OK
  (24 kuvaa). Tarkistetut kuvat: SHOT2, SHOT3, SHOT7, SHOT8, SHOT10,
  SHOT12, SHOT15, SHOT18 ja SHOT21–SHOT24.
- L-näppäintä mittarinäkymässä ja koko pelin pelaamista ei voi testata
  automaattisesti; pyydä käyttäjää kokeilemaan pelaamalla.

## Seuraava vaihe: sovi käyttäjän kanssa

Kun käyttäjä on tyytyväinen 0.12.0:aan, kysy varmistus PR #4:n
yhdistämisestä päähaaraan. Sen jälkeen mahdollisia suuntia ovat:

1. Anturiviat vaihe 2 (0.13.x): painemittarin tai automaation
   paineanturin vika, paluuveden lämpötila-anturi. Tarkennetaan omana
   suunnitelmanaan (ks. muistiot/anturiviat.md, vaihe 2).
2. Äänten viilaus (muistiot/jatkokehitys.md).
3. Useampi yö ja tallennus (muistiot/jatkokehitys.md).

Kun käyttäjä valitsee suunnan, kirjaa suunnitelma PROJEKTI.md:hen ja
muistioihin ennen toteutusta.

## Säännöt ja tavat

- Kysy käyttäjältä varmistus, ennen kuin muutat aiemmin sovittua
  (esim. huoneiden nimiä, tehtävän kulkua, budjettia tai ääniä).
- Päivitä aina: README.TXT (versio), VERSIOHISTORIA.TXT, PROJEKTI.md
  ja muistiot/tekniikka.md (muutosloki).
- Testaa: `make WATCOM=...` ilman varoituksia, DOSBox-Stagingilla
  `HUOLTO.EXE test` (TEST OK) ja `HUOLTO.EXE shots` (SHOTS OK,
  24 kuvaa).
- Liikkumista, ovien käyttöä, mittarinäkymän L-näppäintä, paneelien
  toimintoja ja ääniä ei voi testata automaattisesti kunnolla; kerro se
  rehellisesti ja pyydä käyttäjää kokeilemaan pelaamalla.
- Onnistunut testi ei riitä kuvaukseksi: kerro loppuvastauksessa
  mitä muuttui, miten testattiin, mitä ei voitu testata ja anna
  linkki uusimpaan HUOLTO.EXE-tiedostoon.
- Commitit suomeksi ilman ääkkösiä, loppuun:
  `🤖 Generated with Freebuff`
  `Co-Authored-By: Freebuff <noreply@freebuff.com>`
- Pushaa heti (cloud_git). Tämän vaiheen PR on #4; älä avaa uutta pull
  requestia, vaan pushaa samaan haaraan. Kun uusi vaihe aloitetaan
  päähaarasta, avaa uusi PR ensimmäisen pushin jälkeen.
- Vastaa käyttäjälle lyhyesti ja selkeästi suomeksi. Käyttäjä osaa
  koodata vain vähän ja testaa pelaamalla.
- Älä käytä `npx convex`- tai muita pilvipalveluita; tämä on
  DOS-projekti.
