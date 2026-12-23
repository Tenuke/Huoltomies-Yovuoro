# Ohjeet seuraavalle agentille – Huoltomies – Yövuoro

Tila: 2026-12-23, versio 0.8.5. Lue ensin AGENTS.md ja PROJEKTI.md.

## Tilanne nyt

- Peli kääntyy Open Watcomilla (`make WATCOM=...`, ks. README.TXT).
- Toimii: liikkuminen, törmäykset, tutkiminen (Enter), tehtävälista (M),
  inventaario (I), huoltokirja (K), kolme vikaa, yövuoron kello
  22:00–06:00, vikailmoitukset puhelimitse ja kiireellisyysluokat,
  ammattilaisen tilaaminen ja huoltobudjetti, vuoron yhteenveto,
  lämmönjakohuoneen mittarinäkymä.
- Peli on yhdessä testihuoneessa. Hahmo liikkuu 2 pikselin askelin.
- Hahmon piirto: `player_draw` (player.c) rakentaa vanhan ja uuden
  spriten alueen muistiin ja kirjoittaa sen kerralla `video_save_block`
  / `video_restore_block` -funktioilla. Älä riko tätä: hahmon kuva ei
  saa välissä kadota eikä vanhoja palasia saa jäädä.
- Haara `freebuff/99157db78283311773ef0e78`, avoin PR #1:
  https://github.com/Tenuke/Huoltomies-Yovuoro/pull/1
  Pidä PR avoinna, pushaa commitit heti samaan haaraan.

## Seuraava vaihe: vaihe 8 – useampi huone ja käytävä (0.9.0)

MVP:n checklistasta (muistiot/mvp.md) puuttuu vielä:
- useampi huone ja käytävä,
- yksi tekninen tila oikeana huoneena (nykyinen testihuone on
  lämmönjakohuone, mutta kartta on yksi ruutu),
- ovi/siirtyminen huoneiden välillä.

Ehdotettu sisältö (toteuta pieni ja testattava kokonaisuus):
1. Rakenna karttatuki usealle huoneelle (esim. map.c/map.h:
   huonetunnus, huoneen karttadata ja piirto huoneen mukaan).
2. Huoneet:
   - LAMMONJAKOHUONE: nykyinen huone sellaisenaan (kaikki laitteet
     ja mittaritaulu).
   - KAYTAVA: käytävä, josta on ovi lämmönjakohuoneeseen ja ovi
     asuntoon 12.
   - ASUNTO 12: pieni eteinen/huone, jossa PATTERI (asunto 12).
3. Siirtyminen: kun pelaaja seisoo oven kohdalla ja painaa Enter,
   hahmo siirtyy toiseen huoneeseen oven luo. Kerro näkymässä
   (alapalkin vihje), mitä Enter tekee oven kohdalla.
4. Kohteet (world.c): anna kohteille huonetunnus tai hoida kohteet
   huonekohtaisesti. Muista invalidoida hahmon tausta
   (`player_forget`), kun huone vaihtuu ja piirrä huone + hahmo +
   alapalkki ensimmäisestä liikkeestä (kuten draw_room nyt tekee).
5. Tehtävät, viat ja mittarinäkymä säilyvät ennallaan. Asunto 12:n
   patteri on edelleen sama tehtävä.

Älä tee tässä vaiheessa: ääniä, tallennusta, uusia vikoja,
monimutkaisempia anturivikoja, taiteellista grafiikkaa.

## Säännöt ja tavat

- Kysy käyttäjältä varmistus, ennen kuin muutat aiemmin sovittua
  (esim. huoneiden nimia tai tehtävän kulkua).
- Päivitä aina: README.TXT (versio), VERSIOHISTORIA.TXT, PROJEKTI.md
  ja muistiot/tekniikka.md (muutosloki). Versio 0.9.0.
- Testaa: `make WATCOM=...` ilman varoituksia, DOSBox-Stagingilla
  `HUOLTO.EXE test` (TEST OK) ja `HUOLTO.EXE shots` (SHOTS OK).
  Lisää shots-kuviin uudet huoneet, jos mahdollista. Liikkumista ja
  oven toimintaa ei voi testata automaattisesti; kerro se rehellisesti.
- Onnistunut testi ei riitä kuvaukseksi: kerro loppuvastauksessa
  mitä muuttui, miten testattiin, mitä ei voitu testata ja anna
  linkki uusimpaan HUOLTO.EXE-tiedostoon.
- Commitit suomeksi ilman ääkkösiä, loppuun:
  `🤖 Generated with Freebuff`
  `Co-Authored-By: Freebuff <noreply@freebuff.com>`
- Pushaa heti (cloud_git), älä avaa uutta pull requestia; PR #1
  päivittyy automaattisesti.
- Vastaa käyttäjälle lyhyesti ja selkeästi suomeksi. Käyttäjä osaa
  koodata vain vähän ja testaa pelaamalla.
- Älä käytä `npx convex`- tai muita pilvipalveluita; tämä on
  DOS-projekti.
