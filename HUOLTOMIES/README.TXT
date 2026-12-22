HUOLTOMIES - YOVUORO
====================

Versio 0.5.0: kaukolampotalon lammanjakokeskuksen mittaristo ja
graafinen mittarinakyma. Nayttotila on VGA Mode 12h (640 x 480,
16 varia). Mukana liikkuminen, interaktiiviset esineet, tehtavalista,
inventaario ja lampojarjestelman simulaatio.
Versiohistoria on tiedostossa VERSIOHISTORIA.TXT.

Ohjaus
------

Nuolinappaimet : liikkuminen
Enter          : tutki esine, jonka edessa seisot
                 (paneelissa: tee korjaustoimenpide, jos sellainen on;
                  mittaritaulu, rakennusautomaatio ja mittarit avaavat
                  yhteisen mittarinakyman)
M              : tehtavalista
I              : inventaario
Esc            : sulje paneeli, mittarinakyma tai valikko
                 (valikossa JATKA / LOPETA)

Testihuoneessa on:
- Ruskeat seinat ja harmaa lattia.
- Oikeassa reunassa: KIERTOVESIPUMPPU, RAKENNUSAUTOMATIO,
  MENOVEDEN LAMPOMITTARI, PALUUVEDEN LAMPOMITTARI, PAINEMITTARI ja
  alimpana MITTARITAULU. Seiso vieressa ja paina Enter.
- Vasemmassa ylakulmassa: PATTERI (ASUNTO 12).
- Vihrea tyokalukarry vasemmassa alakulmassa. Siita saa
  LAMPOMITTARIN inventaarioon.
- Kolme tehtavaa (M).

Mittaristo ja mittarinakyma
---------------------------

Lammanjakokeskus on kaukolampotalon yhteinen laitteisto. Sen
mittarinakyma on jaettu kolmeen osaan:

- KAUKOLAMPO (ENSIO): kaukolammon tulon ja paluun lampomittarit,
  paine-eromittari, lampoenergiamittari (teho, virtaus, energia) ja
  merkinta lamman siirtimesta.
- LAMMITYSVERKKO (TOISIO): menoveden ja paluuveden lampomittarit,
  painemittari (rajat 1.0 ja 1.8 bar) ja saatoventtiilin ohjauksen
  saatoautomatiikan naytto (tavoite, anturalukemat, saatoventtiilin
  asento, ulkolampotila, pumpputila ja halytykset).
- KAYTTOVESI: lampiman kayttoveden lampomittari, tavoitearvo ja oma
  lamman siirrin.

Mittaustieto
------------

- Analogiset mittarit nayttavat jarjestelman todellista tilaa.
  Automaation naytto nayttaa anturien ja logiikan lukemat.
- Pumppu nayttaa vain tilansa (kay/seisoo ja aanen). Siina ei ole
  mittareita.
- Kaikki lukemat johdetaan samasta simulaatiosta. Esimerkiksi
  ulkolampotila ohjaa menoveden tavoiteta. Pumpun pysahtyminen,
  paineen lasku, saatoventtiilin asento ja lamman siirrin vaikuttavat
  lampotiloihin.
- Mittarit nayttavat vain oman lukemansa ja asteikkonsa. Pelaaja
  paattelee itse, onko tilanne kunnossa.

Simulaation esimerkkilukemat terveessa tilassa:
- Kaukolammon tulo 85 C, paluu 45 C, paine-ero 0.8 bar.
- Lammin verkon meno 42 C, paluu 38 C, paine 1.4 bar.
- Kayttovesi 58 C (tavoitearvo 58 C).
- Ulkolampotila -5 C.

Patteriventtiili on kiinni. Avaa se patterin paneelista (Enter).
Silloin patteri alkaa lammeta ja tehtava 1 merkitaan valmiiksi.

Alareunan sininen palkki nayttaa komennot. Kun seisot esineen edessa,
palkki nayttaa myos Enter-komennon.

Tiedostot
---------

src/main.c        ohjelman alku, pelisilmukka ja testit
src/video.c       VGA Mode 12h ja piirtaminen
src/font.c        5 x 7 pikselin kirjasin (skaalaus 1 ja 2)
src/input.c       nappaimiston luku
src/map.c         testihuone ja tormaystarkistus
src/player.c      pelihahmo ja liikkuminen
src/ui.c          kayttoliittymapaneelit
src/world.c       esineet, inventaario ja tehtavat
src/heating.c     lammanjakokeskuksen simulaatio
src/meter_view.c  mittarinakyma ja kiekkomittarit
Makefile          kaannos
build/            kaannoksen tulos (HUOLTO.EXE)

Kaannos (Linux, Open Watcom 2.x)
--------------------------------

Asenna Open Watcom 2.x esimerkiksi hakemistoon /tmp/watcom.
Sitten:

    cd HUOLTOMIES
    make

Valmis ohjelma: build/HUOLTO.EXE.

Jos Watcom on muualla, anna polku:

    make WATCOM=/polku/watcom

Ajo DOSBoxissa
--------------

Kopioi build/HUOLTO.EXE esimerkiksi hakemistoon C:\HUOLTOMIES.
Kaynnista DOSBox (esim. DOSBox-Staging) ja kirjoita:

    HUOLTO.EXE

Jos piirto tuntuu hitaalta, aseta DOSBoxin suoritinsyklit suuriksi
(cycles=max).

Automaattiset testit
--------------------

    HUOLTO.EXE test

Testi kayttaa hahmon seiniin ja esteisiin, tarkistaa esineen
tunnistuksen, tavaroiden poimimisen, mittaritaulun avaamisen ja
lammanjakokeskuksen simulaation (terve tila, pysahtynyt pumppu,
matala paine, jumittunut saatoventtiili). Tulostaa TEST OK tai
TEST FAIL ja kirjoittaa kuvan tiedostoon TESTIMG.RAW (640x480 tavua).

    HUOLTO.EXE shots

Piirtaa yhdeksan nayttokuvaa tiedostoihin SHOT1.RAW - SHOT9.RAW:
pelihuone, tehtavalista, inventaario, pumpun paneeli, patterin paneeli
ennen korjausta ja korjauksen jalkeen, mittarinakyma terveessa
tilassa, mittarinakyma matalalla paineella ja mittarinakyma pysahtyneella
pumpulla.
