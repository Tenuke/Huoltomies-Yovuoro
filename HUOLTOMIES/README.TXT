HUOLTOMIES - YOVUORO
====================

Vaihe 1: VGA-testi.

Ohjelma vaihtaa VGA Mode 13h -tilaan (320x200, 256 varia),
piirtaa testikuvan ja palaa tekstinayttoon. Se odottaa
napainpainallusta noin 3 sekuntia.

Tiedostot
---------

src/main.c    ohjelman alku
src/video.c   VGA-tila, testikuva ja odotus
src/video.h
Makefile      kaannos
build/        kaannoksen tulos (HUOLTO.EXE)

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

Ruudulle tulee testikuva. Palaa tekstinayttoon painamalla mita
tahansa nappainta tai odottamalla 3 sekuntia.

Kaynnistys DOSBox-Stagingilla komentorivilla:

    dosbox build/HUOLTO.EXE
