HUOLTOMIES - YOVUORO
====================

Versio 0.3.0: testihuone, pelihahmo, liikkuminen, tormaykset,
interaktiiviset esineet, tehtavalista ja inventaario.
Versiohistoria on tiedostossa VERSIOHISTORIA.TXT.

Ohjaus
------

Nuolinappaimet : liikkuminen
Enter          : tutki esine, jonka edessa seisot
M              : tehtavalista
I              : inventaario
Esc            : valikko (JATKA / LOPETA)

Testihuoneessa on:
- Ruskeat seinat ja harmaa lattia.
- Kaksi konetta oikeassa ylakulmassa:
  LAMMONJAKOPUMPPU ja SAATOAUTOMATIIKKA. Seiso vieressa ja paina Enter.
- Vihrea tyokaluvaunu vasemmassa alakulmassa. Siita saa
  LAMPOTILAMITTARIN inventaarioon.
- Kolme avointa tehtavaa (M).

Alareunan sininen palkki nayttaa komennot. Kun seisot esineen edessa,
palkki nayttaa myos Enter-komennon.

Tiedostot
---------

src/main.c     ohjelman alku, pelisilmukka ja testit
src/video.c    VGA-tila ja piirtaminen
src/font.c     5 x 7 pikselin kirjasin
src/input.c    nappaimiston luku
src/map.c      testihuone ja tormaystarkistus
src/player.c   pelihahmo ja liikkuminen
src/ui.c       kayttoliittymapaneelit
src/world.c    esineet, inventaario ja tehtavat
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

Automaattiset testit
--------------------

    HUOLTO.EXE test

Testi kayttaa hahmon seiniin, tarkistaa esineen tunnistuksen ja
tavaroiden poimimisen. Tulostaa TEST OK tai TEST FAIL ja kirjoittaa
kuvan tiedostoon TESTIMG.RAW (320x200 tavua).

    HUOLTO.EXE shots

Piirtaa nelja nayttokuvaa tiedostoihin SHOT1.RAW - SHOT4.RAW:
pelihuone, tehtavalista, inventaario ja esinepaneeli.
