HUOLTOMIES - YOVUORO
====================

Versio 0.2.0: testihuone, pelihahmo, liikkuminen ja tormaykset.
Versiohistoria on tiedostossa VERSIOHISTORIA.TXT.

Ohjaus
------

Nuolinappaimet : liikkuminen
Esc            : lopettaa ja palaa tekstinayttoon

Peli nayttaa yhden testihuoneen:
- Harmaa lattia.
- Ruskeat seinat.
- Kaksi konetta (sininen laatikko) oikeassa ylakulmassa.
- Pelihahmo, joka ei voi kayda seinien eika koneiden paalla.

Tiedostot
---------

src/main.c     ohjelman alku, pelisilmukka ja testiajo
src/video.c    VGA-tila ja piirtaminen
src/input.c    nappaimiston luku
src/map.c      testihuone ja tormaystarkistus
src/player.c   pelihahmo ja liikkuminen
Makefile       kaannos
build/         kaannoksen tulos (HUOLTO.EXE)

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
Kaynnista DOSBox-X ja kirjoita:

    HUOLTO.EXE

Liiku nuolinappaimilla. Esc palauttaa tekstinayton.

Automaattinen testi
-------------------

    HUOLTO.EXE test

Testi kayttaa hahmoa seinaa pain ja tarkistaa, etta hahmo pysahtyy
oikeaan kohtaan. Se tulostaa TEST OK tai TEST FAIL ja kirjoittaa
kuvan tiedostoon TESTIMG.RAW (320x200 tavua).
