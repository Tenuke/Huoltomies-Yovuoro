# Ohjeet seuraavalle agentille – Huoltomies – Yövuoro

Tila: 2026-12-23, versio 0.10.1. Lue ensin AGENTS.md ja PROJEKTI.md.

## Tilanne nyt

- Peli kääntyy Open Watcomilla (`make WATCOM=...`, ks. README.TXT).
- Toimii: liikkuminen, törmäykset, tutkiminen (Enter), tehtävälista (M),
  inventaario (I), huoltokirja (K), kolme vikaa, yövuoron kello
  22:00–06:00, vikailmoitukset puhelimitse ja kiireellisyysluokat,
  ammattilaisen tilaaminen ja huoltobudjetti, vuoron yhteenveto,
  lämmönjakohuoneen mittarinäkymä, useampi huone (lämmönjakohuone,
  käytävä ja asunto 12), ovet huoneiden välillä sekä AdLib/OPL2-äänet.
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
- Äänet: audio.c/audio.h kirjoittaa AdLib/OPL2-rekisterit suoraan
  portteihin 0x388/0x389 (ei DMA:ta eikä keskeytyksiä). main.c:n
  pelisilmukka ja ui.c:n ui_wait_key kutsuvat audio_refresh()-funktiota
  joka ruudulla. Äänien voimakkuudet ja sävyt ovat audio.c:n
  vakioissa. Testi- ja kuvatiloissa ääntä ei alusteta.
- Haara `freebuff/07f49c24e966222862f0575a`, avoin PR #3:
  https://github.com/Tenuke/Huoltomies-Yovuoro/pull/3
  Pidä PR avoinna, pushaa commitit heti samaan haaraan.

## Vaihe 9 valmis (0.10.0)

- AdLib/OPL2-äänet: askeleet, oven ääni (tumahdus + klikahdus), pumpun
  hurina (64 Hz + 128 Hz) ja kolina (68/86 Hz) vain
  lämmönjakohuoneessa, puhelinilmoituksen kaksisävelinen hälytys
  (880 Hz -> 659 Hz) ja asentajan valmistumisen kilahdus (1047 Hz).
- Taustamusiikkia ei ole.
- 0.10.1 (pelaajapalaute): äänet olivat todella hiljaiset, joten
  OPL2:n TL-arvot (kantajaoperaattorien voimakkuus) pienennettiin.
  Äänet ovat nyt noin 3–13 kertaa kovemmat kuin 0.10.0:ssa.
- HUOLTO.EXE testissä on äänien savutesti; OPL2-rekisterit tarkistettiin
  erillisellä testiajolla. Ääniä ei voitu kuunnella kehitysympäristössä,
  joten käyttäjän palaute äänistä on tärkeää.

## Seuraava vaihe: sovi käyttäjän kanssa

Uutta vaihetta ei ole vielä sovittu. Kysy käyttäjältä, mihin suuntaan
jatketaan, ja ehdota esimerkiksi näitä:

1. Äänten viilaus käyttäjän palautteen mukaan (voimakkuudet, sävyt,
   esim. taustamusiikki tai lisää efektejä).
2. Pienet viimeistelyt: huoneen nimi näkyviin ja inventaarion
   lämpömittarin käyttö tutkimisessa.
3. Useampi yö ja tallennus (avoimia kysymyksiä PROJEKTI.md:ssä).
4. Anturiviat ja mittausten ristiintarkistus
   (muistiot/jatkokehitys.md).

Kun käyttäjä valitsee suunnan, kirjaa suunnitelma PROJEKTI.md:hen ja
muistioihin ennen toteutusta.

## Säännöt ja tavat

- Kysy käyttäjältä varmistus, ennen kuin muutat aiemmin sovittua
  (esim. huoneiden nimiä, tehtävän kulkua tai ääniä).
- Päivitä aina: README.TXT (versio), VERSIOHISTORIA.TXT, PROJEKTI.md
  ja muistiot/tekniikka.md (muutosloki).
- Testaa: `make WATCOM=...` ilman varoituksia, DOSBox-Stagingilla
  `HUOLTO.EXE test` (TEST OK) ja `HUOLTO.EXE shots` (SHOTS OK,
  20 kuvaa).
- Liikkumista, ovien käyttöä ja ääniä ei voi testata automaattisesti
  kunnolla; kerro se rehellisesti ja pyydä käyttäjää kokeilemaan
  pelaamalla.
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
