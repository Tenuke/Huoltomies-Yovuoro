HUOLTOMIES - YOVUORO
====================

Versio 0.4.1: lammitysjärjestelman simulaatio ja ensimmainen vika
(patteri ei lampene). Mukana liikkuminen, interaktiiviset esineet,
tehtavalista ja inventaario.
Versiohistoria on tiedostossa VERSIOHISTORIA.TXT.

Ohjaus
------

Nuolinappaimet : liikkuminen
Enter          : tutki esine, jonka edessa seisot
                 (esinepaneelissa: tee korjaustoimenpide, jos sellainen on)
M              : tehtavalista
I              : inventaario
Esc            : sulje paneeli / valikko (JATKA / LOPETA)

Testihuoneessa on:
- Ruskeat seinat ja harmaa lattia.
- Oikeassa reunassa: LAMMONJAKOPUMPPU, SAATOAUTOMATIIKKA,
  MENOVEDEN LAMPOMITTARI, PALUUVEDEN LAMPOMITTARI ja PAINEMITTARI.
  Seiso vieressa ja paina Enter.
- Vasemmassa ylakulmassa: PATTERI (ASUNTO 12).
- Vihrea tyokaluvaunu vasemmassa alakulmassa. Siita saa
  LAMPOTILAMITTARIN inventaarioon.
- Kolme tehtavaa (M).

Mittaustieto
------------

- Pumppu nayttaa vain tilansa (kay/seisoo ja aanen). Siina ei ole
  mittareita.
- Meno- ja paluuveden lampotilat luetaan putkien analogisista
  lampomittareista (asteikko 0-100 C). Paluumittari nayttaa vain oman
  lampotilansa; eron menoveteen paattelee pelaaja itse.
- Paine luetaan analogisesta painemittarista. Mittarissa on viisari
  ja pienet viisarit ala- ja ylarajalle (1.0 bar ja 1.8 bar).
- SAATOAUTOMATIIKAN naytto nayttaa anturien ja logiikan lukemat.
- Patterin termostaattiventtiili on kiinni. Avaa se patterin
  paneelista (Enter). Silloin patteri alkaa lammeta ja tehtava 1
  merkitään valmiiksi.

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
src/heating.c  lammitysjärjestelman simulaatio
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

Testi kayttaa hahmon seiniin, tarkistaa esineen tunnistuksen,
tavaroiden poimimisen ja lammitysjärjestelman tilan ja patterin
korjaamisen. Tulostaa TEST OK tai TEST FAIL ja kirjoittaa kuvan
tiedostoon TESTIMG.RAW (320x200 tavua).

    HUOLTO.EXE shots

Piirtaa kuusi nayttokuvaa tiedostoihin SHOT1.RAW - SHOT6.RAW:
pelihuone, tehtavalista, inventaario, pumpun paneeli, patterin paneeli
ennen korjausta ja patterin paneeli korjauksen jalkeen.
