# Ohjeet seuraavalle agentille – Huoltomies – Yövuoro

Tila: 2026-12-23, versio 0.11.0 (`main`-haarassa). Seuraava vaihe
0.12.0 on suunniteltu (muistiot/anturiviat.md) ja odottaa käyttäjän
vahvistusta. Lue ensin AGENTS.md ja PROJEKTI.md.

## Tilanne nyt

- Peli kääntyy Open Watcomilla (`make WATCOM=...`, ks. README.TXT).
- Toimii: liikkuminen, törmäykset, tutkiminen (Enter), tehtävälista (M),
  inventaario (I), huoltokirja (K), kolme vikaa, yövuoron kello
  22:00–06:00, vikailmoitukset puhelimitse ja kiireellisyysluokat,
  ammattilaisen tilaaminen ja huoltobudjetti, vuoron yhteenveto,
  lämmönjakohuoneen mittarinäkymä, useampi huone (lämmönjakohuone,
  käytävä ja asunto 12), ovet huoneiden välillä, AdLib/OPL2-äänet,
  huoneen nimi peliruudun yläreunassa ja lämpömittarin käyttö
  tutkimisessa (L esineen paneelissa).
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
  kiertovesipumppu) ja world_measure_object. Mittaus luetaan
  todellisesta tilasta (heating_radiator_temp, heating_pump_temp), ei
  automaation anturakerroksesta. main.c:n show_object_panel käsittelee
  L-näppäimen ja draw_object_panel piirtää vihjeen.
- Versio 0.11.0 on yhdistetty päähaaraan `main` (merge-commit
  317ffe4, PR #3 suljettu). Kaikki aiemmat versiot 0.1.0–0.11.0 ovat
  nyt `main`-haarassa.
- Uusi kehitystyö aloitetaan uudesta haarasta `main`-haaran päälle,
  commitit pushattaan heti ja pull request avataan ensimmäisen pushin
  jälkeen.

## Valmis: pienet viimeistelyt (0.11.0)

- Huoneen nimi näkyy peliruudun yläreunassa (LAMMONJAKOHUONE,
  KAYTAVA, ASUNTO 12).
- Lämpömittari: kun LAMPOMITTARI on inventaariossa ja pelaaja avaa
  patterin tai kiertovesipumpun paneelin, L mittaa pintalämpötilan.
  Patteri: venttiili kiinni 22 C, auki 40 C (matala paine 33 C,
  pumppu seisoo 22 C). Pumppu: runko 38 C, seisoo 22 C.
- Testi tarkistaa lampomittarin saannin, mitattavat kohteet ja
  mittaukset (patteri 22 C -> 40 C, pumppu 38 C -> 22 C). TEST OK ja
  SHOTS OK (20 kuvaa). Kuvat: SHOT1, SHOT3, SHOT4, SHOT5, SHOT19 ja
  SHOT20 tarkistettu (huoneen nimi, inventaarion ohje ja paneelien
  L-vihjeet). L-näppäimen toimintaa paneelissa ei voi testata
  automaattisesti, joten pyydä käyttäjää kokeilemaan pelaamalla.

## Seuraava vaihe: anturiviat ja mittausten ristiintarkistus (0.12.0)

Käyttäjä valitsi kehityssuunnaksi 3. Suunnitelma on tiedostossa
muistiot/anturiviat.md; se odottaa käyttäjän vahvistusta ennen
toteutusta. Suunnitelman pääkohdat:

- Uusi vika: menoveden lämpötila-anturi jumissa 45 C:ssa. Automaatio
  säätää jatkossa venttiiliä mitatun menoveden perusteella ja sulkee
  venttiilin, joten todellinen menovesi ja paluuvesi jäähtyvät 22
  C:een. Analogiset mittarit ja kosketusmittari näyttävät 22 C,
  automaatio 45 C.
- Uusi tehtävä 4: puhelinilmoitus klo 23:00 asunnosta 5
  (KIIREELLINEN). Korjaa ammattilainen AUTOMAATIOASENTAJA
  (160 EUR, 60 min). Huoltobudjetti 750 EUR (perushinnat 150 + 190
  + 250 + 160). Kirjaukset kuten muillakin tehtävillä.
- Kosketusmittari: mittarinäkymässä L mittaa meno- ja paluuputken
  (world_measure_pipes).
- Testit ja kuvat: ks. suunnitelma (test, shots 20 -> 24 kuvaa).

Jos käyttäjä hyväksyy suunnitelman (tai hyväksyy sen muutoksilla),
kirjaa päätökset PROJEKTI.md:hen ja muistioihin ja toteuta 0.12.0
suunnitelman mukaan. Testaa, committaa ja pushaa samaan haaraan
(freebuff/07f49c24e966222862f0575a) ja avaa uusi pull request, koska
PR #3 on jo yhdistetty. Kysy varmistus ennen päähaaraan yhdistämistä.

Muut kehityssuunnat (äänten viilaus ja useampi yö ja tallennus) ovat
yhä muistiossa muistiot/jatkokehitys.md.

## Säännöt ja tavat

- Kysy käyttäjältä varmistus, ennen kuin muutat aiemmin sovittua
  (esim. huoneiden nimiä, tehtävän kulkua tai ääniä).
- Päivitä aina: README.TXT (versio), VERSIOHISTORIA.TXT, PROJEKTI.md
  ja muistiot/tekniikka.md (muutosloki).
- Testaa: `make WATCOM=...` ilman varoituksia, DOSBox-Stagingilla
  `HUOLTO.EXE test` (TEST OK) ja `HUOLTO.EXE shots` (SHOTS OK,
  20 kuvaa).
- Liikkumista, ovien käyttöä, paneelien L-näppäintä ja ääniä ei voi
  testata automaattisesti kunnolla; kerro se rehellisesti ja pyydä
  käyttäjää kokeilemaan pelaamalla.
- Onnistunut testi ei riitä kuvaukseksi: kerro loppuvastauksessa
  mitä muuttui, miten testattiin, mitä ei voitu testata ja anna
  linkki uusimpaan HUOLTO.EXE-tiedostoon.
- Commitit suomeksi ilman ääkkösiä, loppuun:
  `🤖 Generated with Freebuff`
  `Co-Authored-By: Freebuff <noreply@freebuff.com>`
- Pushaa heti (cloud_git). Jos PR #3 on jo olemassa, älä avaa uutta
  pull requestia; PR #3 päivittyy automaattisesti.
- Vastaa käyttäjälle lyhyesti ja selkeästi suomeksi. Käyttäjä osaa
  koodata vain vähän ja testaa pelaamalla.
- Älä käytä `npx convex`- tai muita pilvipalveluita; tämä on
  DOS-projekti.
