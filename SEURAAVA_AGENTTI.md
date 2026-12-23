# Ohjeet seuraavalle agentille – Huoltomies – Yövuoro

Tila: 2026-12-23, versio 0.9.0. Lue ensin AGENTS.md ja PROJEKTI.md.

## Tilanne nyt

- Peli kääntyy Open Watcomilla (`make WATCOM=...`, ks. README.TXT).
- Toimii: liikkuminen, törmäykset, tutkiminen (Enter), tehtävälista (M),
  inventaario (I), huoltokirja (K), kolme vikaa, yövuoron kello
  22:00–06:00, vikailmoitukset puhelimitse ja kiireellisyysluokat,
  ammattilaisen tilaaminen ja huoltobudjetti, vuoron yhteenveto,
  lämmönjakohuoneen mittarinäkymä sekä useampi huone
  (lämmönjakohuone, käytävä ja asunto 12) ja ovet huoneiden välillä.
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
- Haara `freebuff/07f49c24e966222862f0575a`, avoin PR #2:
  https://github.com/Tenuke/Huoltomies-Yovuoro/pull/2
  Pidä PR avoinna, pushaa commitit heti samaan haaraan.

## Vaihe 8 valmis (0.9.0)

- Huoneet: LAMMONJAKOHUONE (laitteet, mittaritaulu, työkalukärry),
  KAYTAVA (kaksi ovea, tolpat) ja ASUNTO 12 (PATTERI (ASUNTO 12)).
- Kohteet ovat huonekohtaisia (world.c, kenttä `room`).
- Tehtävät, viat ja mittarinäkymä säilyivät ennallaan.
- MVP:n tavoitelista (muistiot/mvp.md) on nyt täynnä.

## Seuraava vaihe: sovi käyttäjän kanssa

Uutta vaihetta ei ole vielä sovittu. Kysy käyttäjältä, mihin suuntaan
jatketaan, ja ehdota esimerkiksi näitä:

1. Pienet viimeistelyt: huoneen nimi näkyviin ja inventaarion
   lämpömittarin käyttö tutkimisessa.
2. Äänet (AdLib/OPL2): askeleet, ovet, pumppu, hälytykset.
3. Useampi yö ja tallennus (avoimia kysymyksiä PROJEKTI.md:ssä).
4. Anturiviat ja mittausten ristiintarkistus
   (muistiot/jatkokehitys.md).

Kun käyttäjä valitsee suunnan, kirjaa suunnitelma PROJEKTI.md:hen ja
muistioihin ennen toteutusta.

## Säännöt ja tavat

- Kysy käyttäjältä varmistus, ennen kuin muutat aiemmin sovittua
  (esim. huoneiden nimiä tai tehtävän kulkua).
- Päivitä aina: README.TXT (versio), VERSIOHISTORIA.TXT, PROJEKTI.md
  ja muistiot/tekniikka.md (muutosloki). Versio 0.9.0.
- Testaa: `make WATCOM=...` ilman varoituksia, DOSBox-Stagingilla
  `HUOLTO.EXE test` (TEST OK) ja `HUOLTO.EXE shots` (SHOTS OK,
  20 kuvaa).
- Liikkumista ja ovien käyttöä pelisilmukassa ei voi testata
  automaattisesti; kerro se rehellisesti ja pyydä käyttäjää
  kokeilemaan pelaamalla.
- Onnistunut testi ei riitä kuvaukseksi: kerro loppuvastauksessa
  mitä muuttui, miten testattiin, mitä ei voitu testata ja anna
  linkki uusimpaan HUOLTO.EXE-tiedostoon.
- Commitit suomeksi ilman ääkkösiä, loppuun:
  `🤖 Generated with Freebuff`
  `Co-Authored-By: Freebuff <noreply@freebuff.com>`
- Pushaa heti (cloud_git). Jos PR #2 on jo olemassa, älä avaa uutta
  pull requestia; PR #2 päivittyy automaattisesti.
- Vastaa käyttäjälle lyhyesti ja selkeästi suomeksi. Käyttäjä osaa
  koodata vain vähän ja testaa pelaamalla.
- Älä käytä `npx convex`- tai muita pilvipalveluita; tämä on
  DOS-projekti.
