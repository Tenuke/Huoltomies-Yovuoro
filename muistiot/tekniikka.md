# Tekniset lähtökohdat – Huoltomies – Yövuoro

Tila: päätetty (2026-12-22), perustuu suunnittelussa auttaneen
AI-agentin yhteenvetoon.

## Kohdealusta

Kohdealusta on MS-DOS. Peli ei ole Windows-peli, joka vain näyttää
DOS-peliltä. Tavoite on mahdollisimman yhteensopiva DOS-toteutus. Peliä
ei rakenneta SDL:n, Windowsin tai modernin grafiikkakirjaston varaan.

| Asia | Valinta |
| --- | --- |
| Kieli | C |
| Kääntäjä | Open Watcom 2.x |
| Kohde | 16-bittinen DOS-ohjelma |
| Suoritettava tiedosto | `HUOLTO.EXE` |
| Grafiikka | VGA Mode 12h |
| Resoluutio | 640 × 480 pikseliä |
| Värit | 16 väriä kerrallaan 256 värin paletista |
| Äänet | AdLib / OPL2 |
| Testaus | DOSBox-X |
| Ohjaus | Näppäimistö |

## Pelin tyyppi ja näkymä

- Ylhäältä kuvattu 2D-pikseligrafiikka.
- Aikakauden DOS-pelien tyyli.
- Pelaaja liikkuu rakennuksen tiloissa: käytäviä, asuntoja, teknisiä
  tiloja ja kellari.
- Laitteita ja esineitä voidaan tutkia ja käyttää.
- Teknisen laitteen tutkiminen avaa oman käyttöliittymänsä.
- Laitteiden käyttöliittymien pitää näyttää laitteen toimintaa
  havainnollistavia graafisia elementtejä. Kaikki laitteet eivät saa
  olla pelkkiä tekstivalikoita.

Esimerkki: lämmönjakohuoneessa pelaaja voi tutkia painemittareita,
lämpötilamittareita, pumppuja, venttiileitä ja säätöautomatiikkaa.

## Yövuoron kulku

1. Lukea huoltopyyntö.
2. Arvioida kiireellisyys.
3. Mennä tutkimaan tilannetta.
4. Tehdä havaintoja ja mittauksia.
5. Selvittää vian syy.
6. Korjata vika, jos se kuuluu omaan osaamiseen ja toimivaltuuksiin.
7. Tarvittaessa tehdä tilanne turvalliseksi ja kutsua ammattilainen.
8. Kirjata tehdyt toimenpiteet ja keskeneräiset työt.

## Ohjaus (alustava)

| Näppäin | Toiminto |
| --- | --- |
| Nuolinäppäimet | Liikkuminen |
| Enter | Vuorovaikutus |
| I | Inventaario |
| M | Tehtävälista |
| Esc | Valikko / poistuminen |

Ohjauksen pitää olla yksinkertainen ja toimia DOS-ympäristössä.

## Äänet

- Tavoite: AdLib / OPL2.
- Mahdollisia ääniä: askeläänet, ovien äänet, pumppujen ja koneiden
  äänet, hälytykset, valikoiden äänet ja taustamusiikki.
- Äänet eivät ole ensimmäisen prototyypin tärkein asia. Ne lisätään
  vasta, kun grafiikka, liikkuminen ja pelin perusrakenne toimivat.

## Ohjelmiston rakenne

- Koodi on modulaarista. Pelilogiikka ja grafiikka erotetaan.
- Ei tarpeettoman monimutkaista pelimoottoria.
- Järjestelmälogiikan pitää olla simuloitavissa ilman grafiikkakoodia.

Ehdotettu hakemistorakenne:

```
HUOLTOMIES/
  src/
    main.c
    video.c / video.h
    input.c / input.h
    player.c / player.h
    map.c / map.h
    world.c / world.h
    interact.c
    ui.c / ui.h
    time.c / time.h
    audio.c / audio.h
    heating.c / heating.h
  data/
    graphics/
    maps/
    fonts/
    music/
  build/
  Makefile
  README.TXT
```

## Kehitysjärjestys

Toteutus pienissä, testattavissa vaiheissa.

1. **Vaihe 1:** DOS EXE kääntyy. VGA Mode 13h toimii. Testikuvio
   näytölle. Tekstinäyttö palautuu poistuessa.
2. **Vaihe 2:** Pelihahmo, liikkuminen, törmäykset ja yksi
   testihuone.
3. **Vaihe 3:** Interaktiiviset esineet, käyttöliittymä, tehtävälista
   ja inventaario.
4. **Vaihe 4:** Lämmitysjärjestelmän simulaatio, ensimmäinen oikea
   vikatilanne, vian tutkiminen ja korjaaminen.
5. **Vaihe 5:** Kolme vikatilannetta, ajan kuluminen, kirjaaminen ja
   vuoron yhteenveto.
6. **Vaihe 6:** Vikailmoitukset puhelimitse, kiireellisyysluokat ja
   ilmoitusnäkymä.

## Agentin toimintaperiaatteet

- Agentti toimii apusuunnittelijana. Se saa käyttää kaikkea omaa
  tietoaan ja hakea uutta tietoa saatavilla olevista lähteistä,
  esimerkiksi internetistä.
- Älä rakenna kaikkea kerralla.
- Älä tee ennenaikaista optimointia.
- Älä lisää tarpeettomia riippuvuuksia.
- Testaa jokainen vaihe DOSBox-X:ssä.
- Varmista, että tuloksena syntyy oikea DOS EXE.
- Dokumentoi käännös- ja käynnistysohjeet.
- Älä korvaa toimivaa ratkaisua tarpeettomasti uudella.
- Pidä lähdekoodi ymmärrettävänä ja modulaarisena.
- Kerro rehellisesti, jos jokin ominaisuus ei ole vielä toteutettu.

## Näyttötila ja grafiikka

- Päätös 2026-12-22: VGA Mode 12h, 640 × 480, 16 väriä kerrallaan
  256 värin paletista. (Aiempi suunnitelma oli Mode 13h 320 × 200.)
- Mode 12h on tasomuisti: 4 bittitasoa, yksi bitti väriä kohden.
  Piirtorutiinit (suorakaide, sprite, kirjain, tyhjennys) kirjoitetaan
  uudelleen VGA:n tasorekistereiden kautta.
- Muistin määrä ei ole rajoite.
- Graafiset mittarit: yksi mittaritaulu lämmönjakohuoneessa,
  laitekohteet säilyvät ja avaavat yhteisen näkymän. Näkymä on
  jaettu kolmeen osaan: kaukolämpö (ensiö), lämmitysverkko (toisio)
  ja käyttövesi. Mittarit piirretään kiekkomittareina (viisari,
  asteikko, rajat).

## Suunnitelma: Mode 12h ja lämmönjakokeskuksen mittaristo (0.5.0)

Tila: toteutettu 2026-12-22 (versio 0.5.0). Suunnitelma kirjoitettiin
ja päivitettiin 2026-12-22. Toteutettiin ennen kehitysvaihetta 5.

### Lähtökohta

- Kohde on suomalainen kerrostalo, jossa on useita asuntoja ja
  porrashuoneet. Rakennuksessa on yhteinen lämmönjakohuone, jossa on
  kaukolämmön alajakokeskus eli lämmönjakokeskus: lämmönsiirtimet,
  kiertovesipumppu, säätöventtiili, mittarit ja säätöautomatiikka.
  Rakennuksessa ei ole omaa lämmityskattilaa.
- Lämmönjakokeskus palvelee koko rakennusta. Pelikenttä on
  toistaiseksi yksi testihuone, ja asunnon 12 patteri on siinä yhden
  asunnon edustaja. Kerrostalon tilarakenne (useat asunnot,
  porrashuoneet, kellari) on kirjattu konseptiin ja rakennetaan
  myöhemmissä vaiheissa.
- Periaate: jokainen mittari ja laite kuvaa samaa simuloitua
  järjestelmää. Lukema johdetaan järjestelmän tilasta (heating.c),
  ei erillisistä kovakoodatuista vakioista.
- Mittari näyttää vain oman lukemansa ja asteikkonsa. Automaation
  näyttö on erillinen kerros (anturit ja logiikka). Pelaaja tekee
  päätelmät itse; laite tai mittari ei anna valmiita tulkintoja.
- Luvut ovat tämän pelikohteen esimerkkilukemia, eivät yleispäteviä
  suunnitteluarvoja. Verkoston paineen rajat ovat rakennuskohtaiset
  (tässä 1.0 ja 1.8 bar).

### Järjestelmän osat ja mittausarvot

**Ensiöpuoli – kaukolämpö**

| Suure | Esimerkkiarvo | Näyttö |
| --- | --- | --- |
| Kaukolämmön tulon lämpötila | 85 °C | kiekkomittari 0–120 °C |
| Kaukolämmön paluun lämpötila | 45 °C | kiekkomittari 0–120 °C |
| Kaukolämmön paine-ero | 0.8 bar | kiekkomittari 0–2.0 bar |
| Lämpöenergiamittari: teho | 50 kW | digitaalinen näyttö |
| Lämpöenergiamittari: energia | 12450 kWh | digitaalinen näyttö |
| Lämpöenergiamittari: virtaus | 1.1 m³/h | digitaalinen näyttö |
| Lämmönsiirrin | – | merkintä kaaviossa; toiminta näkyy lämpötiloissa |

Lämpöenergiamittari on kokonaisuus: virtausanturi, lämpötila-anturit
ja laskin. Se mittaa ensiöpuolen energiaa ja virtausta.

**Toisiopuoli – rakennuksen lämmitysverkko**

| Suure | Esimerkkiarvo | Näyttö |
| --- | --- | --- |
| Menoveden lämpötila | 42 °C | kiekkomittari 0–120 °C |
| Paluuveden lämpötila | 38 °C | kiekkomittari 0–120 °C |
| Verkoston paine | 1.4 bar | kiekkomittari 0–2.0 bar, rajat 1.0 ja 1.8 bar |
| Kiertovesipumppu | käy | oma kohde: käy/seisoo ja ääni; käyntitieto myös automaation näytöllä |
| Säätöventtiili | asento % | automaation näytöllä |
| Säätöautomatiikka | – | digitaalinen näyttö (anturit, tavoite, tila, hälytykset) |

**Käyttövesi**

| Suure | Esimerkkiarvo | Näyttö |
| --- | --- | --- |
| Lämpimän käyttöveden lämpötila | 58 °C | kiekkomittari 0–120 °C |
| Käyttöveden tavoitearvo | 58 °C | automaation näytöllä |
| Käyttöveden lämmönsiirrin | – | merkintä kaaviossa |

**Ulkolämpötila** on -5 °C. Ulkolämpötila-anturin lukema näkyy
säätöautomatiikan näytöllä, ja se ohjaa menoveden tavoitelämpötilaa.

### Simulaatiomalli (heating.c)

- heating.c laajennetaan kolmiosaiseksi: ensiö (kaukolämpö), toisio
  (lämmitysverkko) ja käyttövesi. Nykyiset toiminnot
  (heating_supply_temp, heating_return_temp, heating_pressure_dbar,
  heating_pump_running, heating_pump_noise, heating_radiator_*,
  heating_auto_*) säilyvät, joten nykyinen peli ja testit toimivat
  ennallaan.
- Laskenta kokonaisluvuilla kymmenesosatarkkuudella (esim. 420 =
  42.0 °C, 14 = 1.4 bar) kuten nyt. Ei liukulukuja.
- Kytkennät samaan järjestelmään:
  - Ulkolämpötila → säätökäyrä → menoveden tavoitelämpötila
    (esim. -5 °C → 42 °C). Yksinkertainen paloittain lineaarinen
    käyrä kokonaisluvuilla.
  - Säätöautomatiikka vertaa anturalukemaa tavoitteeseen ja
    säätelee säätöventtiilin asentoa.
  - Säätöventtiilin asento, lämmönsiirrin, pumpun käynti ja paine
    → lämmönsiirto → toisiopuolen meno- ja paluulämpötilat sekä
    ensiöpuolen paluulämpötila.
  - Kiertovesipumpun pysähtyminen: vesi ei kierrä, toisiopuolen
    menolämpötila putoaa, lämmönsiirto pienenee ja ensiöpuolen
    paluulämpötila nousee.
  - Verkoston paineen lasku: paine laskee alle alarajan →
    automaation painehälytys; virtaus ja lämmönsiirto heikkenevät.
    Normaali paine ei takaa kiertoa: myös pysähtynyt pumppu ja kiinni
    oleva säätöventtiili pysäyttävät lämmönsiirron.
  - Patteriventtiilin sulkeutuminen (asunto 12) vaikuttaa asunnon 12
    patteriin. Yhden patterin vaikutusta koko verkkoon ei mallinneta
    tässä vaiheessa.
  - Käyttövesi: oma lämmönsiirrin pitää käyttöveden tavoitearvossa
    (58 °C), kun lämpöä riittää. Käyttövedellä ei ole vielä omaa vikaa.
- Vian asetustoiminnot testikäyttöön ja vaihetta 5 varten:
  pumpun pysäytys, pumpun poikkeava ääni (on jo), verkoston paineen
  lasku ja säätöventtiilin jumittuminen. 0.5.0:ssa niitä käytetään
  testissä ja kuvissa; aikapohjainen vikojen eteneminen tulee
  vaiheessa 5.
- Kerrokset pysyvät erillään: todellinen tila (heating_*),
  anturakerros ja automaation tila (heating_auto_*) sekä pelaajan
  havainnot (mittaritaulu). 0.5.0:ssa anturat näyttävät oikein,
  mutta rakenne sallii anturiviat myöhemmin (ks. Jatkokehitys).
- heating_update() laskee johdetut arvot, kun tila muuttuu (alustus,
  korjaus, vika-asetus). Omaa ajastinta ei ole vielä.

### Mittarinäkymä

- Koko ruudun näkymä 640 × 480, tumma tausta. Ylhäällä otsikko
  "LAMMONJAKOKESKUS", alhaalla vihje "ESC = SULJE".
- Kolme pystysuoraa, kehystettyä osiota:
  - vasen: KAUKOLAMPO (ENSIO)
  - keskellä: LAMMITYSVERKKO (TOISIO)
  - oikea: KAYTTOVESI
- Mittarit ovat kiekkomittareita: 270° asteikko, viisari,
  asteikkoviivat ja numerot skaalalla 1. Pienet mittarit, säde
  noin 28–34 px. Lukema näkyy myös tekstinä mittarin alla (esim.
  "MENOVESI 42 C"). Osioiden otsikot skaalalla 2.
- Ensiö: kaksi lämpömittaria (tulo, paluu) ja paine-eromittari.
  Alla digitaalinen lämpöenergiamittarin näyttö (teho, energia,
  virtaus) ja merkintä lämmönsiirtimestä.
- Toisio: kolme kiekkomittaria (meno, paluu, paine rajoineen).
  Alla digitaalinen säätöautomatiikan näyttö: menoveden tavoite,
  säätöventtiilin asento, pumpputila, ulkolämpötila, anturalukemat
  ja hälytykset ("EI HALYTYKSIA" tai "PAINEHALYTYS"). Automaation
  anturalukemat luetaan anturakerroksesta, analogiset mittarit
  todellisesta tilasta.
- Käyttövesi: lämpimän käyttöveden kiekkomittari sekä tavoitelämpö-
  tila automaation näytöllä ja merkintä käyttöveden lämmönsiirtimestä.
- Trigonometria: pieni kokonaislukutaulukko (cos/sin 0–90°).
- Toteutuksessa asteikkonumerot piirretään harvakseltaan (lämpömittarit
  0, 60, 120; painemittarit 0, 1.0, 2.0), jotta numerot mahtuvat
  pieneen kiekkoon. Tarkka lukema on viisarin alla tekstinä.

### Näyttötila ja muisti

- VGA Mode 12h: 640 × 480, 16 väriä kerrallaan 256 värin
  paletista. Käytetään värejä 0–15 kuten nyt; oma paletti ei ole
  pakollinen. Paletti voidaan ladata myöhemmin (DAC 0x3C8/0x3C9).
- Tasomuisti: 4 tasoa, yksi bitti väriä kohden. Tavu kattaa 8
  pikseliä, rivi on 80 tavua tasoa kohden (y * 80 + x / 8).
- Piirto VGA-rekisterien kautta (GC):
  - Suorakaide ja tyhjennys: write mode 0, set/reset käytössä
    (väri = set/reset), koko karttamaski 0x0F, reunatavut
    bittimaskilla (GC 8).
  - Piste ja sprite: write mode 2, karttamaski = värin bitti,
    bittimaski = pikselin bitti (0x80 >> (x & 7)).
  - Läpinäkyvä väri spritessä ohitetaan kuten nyt.
- Uudet piirtorutiinit: video_put_pixel, video_draw_line,
  video_draw_circle, video_fill_circle. video_fill_rect,
  video_draw_sprite, video_clear ja video_wait_vsync säilyvät.
- video_save_raw tallentaa 640 × 480 tavua, yksi tavu pikseliltä
  (0–15). Tallennus lukee tasot GC:n kautta. Testien PNG-muunnin
  päivitetään vastaavasti.
- Paluu tekstimoodiin 0x03 kuten nyt.
- Nopeus: täysi piirto vain, kun kuva tai tila muuttuu. Liikkuminen
  käyttää edelleen osittaispiirtoa. Kirjain piirretään vaakajuovina
  (fill_rect), ei jokaisena erillisenä pikselinä.

### Kirjasin ja asettelu

- Kirjasin säilyy 5 × 7 -pikselinä. Pääasiassa käytetään
  skaalausta 2 (10 × 14 px, askel 12 px). Pienet asteikkonumerot
  ja viivat saavat käyttää skaalausta 1 (5 × 7 px).
- Ruutu 32 × 32 px, kartta 20 × 12 ruutua = 640 × 384 px.
- Alapalkki y = 384–480. HUD-teksti skaalalla 2.
- Pelaajan sprite 24 × 24 px, nopeus 4 px painallusta kohden
  (sama suhde kuin ennen).
- Paneelit skaalataan: tehtävät ja inventaario 608 px leveitä,
  riviväli 28 px. Valikko keskitetään.
- Kaikki piirto- ja törmäyskoodi käyttää edelleen TILE_SIZE- ja
  VGA_WIDTH/VGA_HEIGHT-vakioita; kovakoodatut 320/200/192/16
  korvataan.

### Kartta ja kohteet

- Uusi ruututyyppi TILE_BOARD ja kohde MITTARITAULU lämmönjako-
  huoneen seinällä (kartassa kohta 17,6). Piirretään tauluksi, jossa
  on kolme pientä kiekkomittaria.
- Kohteet säilyvät: kiertovesipumppu, rakennusautomaatio,
  menoveden lämpömittari, paluuveden lämpömittari, painemittari,
  patteri, työkalukärry. Uusi kohde: mittaritaulu (8 kohdetta).
- Kiertovesipumppu: paneeli kuten nyt (käy/seisoo ja ääni).
- Patteri ja työkalukärry: paneelit kuten nyt.
- Rakennusautomaatio, kolme mittaria ja mittaritaulu: Enter avaa
  suoraan yhteisen mittarinäkymän. Välipaneelia ei tarvita, koska
  lukemat näkyvät mittarinäkymässä.
- Vanhat tekstirivit mittareille ja automaatiolle poistetaan
  käytöstä. Näin lukema on vain yhdessä paikassa (mittarinäkymä).
- Säätöventtiili ja lämmönsiirtimet näkyvät mittarinäkymässä; niille
  ei lisätä omia karttakohteita tässä vaiheessa.

### Toteutusjärjestys

1. video.c/video.h: Mode 12h, uudet piirtorutiinit (piste, viiva,
   ympyrä, täytetty ympyrä), tallennus 640 × 480.
   Testi: värit, suorakaide, viiva, ympyrä, kuva DOSBoxissa.
2. font.c, ui.c, player.c, map.c, main.c: asettelu 640 × 480.
   Testi: liikkuminen, törmäykset, paneelit, kuvat.
3. heating.c/heating.h: kolmiosainen malli, kytkennät, uudet
   getterit ja vika-asetukset. Testi: oletusarvot, pumpun pysäytys,
   paineen lasku, säätöventtiilin asento.
4. world.c/world.h: mittaritaulu-kohde ja suora avaus
   mittarinäkymään.
5. meter_view.c/meter_view.h: mittarinäkymä ja kiekkomittarit.
   Piirto erillään simulaatiosta; lukee heating.c:n funktioita.
6. Testit: testi (törmäykset, toiminnot, simulaation kytkennät),
   kuvat (myös mittarinäkymä ja vikatilanteet) ja automaattiajo.
   README, VERSIOHISTORIA, PROJEKTI ja muistiot ajan tasalle.

### Vaikutus nykyiseen koodiin

- heating.h/heating.c: laajennus, ei uudelleenkirjoitus. Nykyiset
  funktiot ja niiden arvot säilyvät.
- video.c/video.h: uusiksi Mode 12h:lle (jo päätetty). Suora
  muistikirjoitus (video_mem) poistuu; kirjasin piirretään
  video_fill_rect-juovilla.
- font.c/font.h ja ui.c/ui.h: kirjasimen skaala (1 ja 2) sekä
  640 × 480 -mitat ja HUD-palkki.
- map.h/map.c: TILE_SIZE 32, uusi TILE_BOARD ja sen piirto.
- player.h/player.c: PLAYER_SIZE 24, sprite 24 × 24 (voidaan piirtää
  12 × 12 -data kaksinkertaisena). Nopeus 4 px (main.c:ssä).
- world.h/world.c: uusi kohde (8 kohdetta), apufunktio, joka kertoo,
  avaako kohde mittarinäkymän; vanhat mittari- ja automaatiolinjat
  pois.
- meter_view.c/meter_view.h: uusi tiedosto; lisätään Makefileen
  (build/meter_view.obj).
- main.c: Mode 12h, asettelut, Enter-logiikka (mittarinäkymä tai
  paneeli), versio 0.5.0, testit ja kuvat.
- input.c: ei muutoksia.
- Muut: README.TXT, VERSIOHISTORIA.TXT, PROJEKTI.md ja muistiot.

### Myöhempiin versioihin (ei 0.5.0:ssa)

- Vialliset lämpötila- ja paineanturit sekä virheelliset
  mittarilukemat.
- Mittaustietojen vertailu eri mittausvälineillä (esim.
  kosketusmittari).
- Säätöautomatiikan monimutkaisemmat viat sekä anturien johdotus- ja
  liitosviat.
- Aikapohjainen vikojen eteneminen (vaihe 5).
- Patterin ja käyttöveden omat viat.

### Riskit ja huomiot

- Tasomuistin rekisterit pitää testata sekä DOSBox-Stagingissa
  että oikealla VGA-laitteella. Yksi virheellinen maski näkyy
  heti kuvassa.
- 16 väriä riittää; jos sävyt eivät riitä, ladataan oma paletti.
- Täysi uudelleenpiirto voi hidastua 16-bittisellä koneella.
  Siksi paneelit piirretään vain tarvittaessa, kuten nytkin.
- Testikuvien koko kasvaa (640 × 480); PNG-muunnin päivitetään.

## Toteutettu: vaihe 5 – yövuoro, viat, kirjaus ja yhteenveto (0.6.0)

Tila: toteutettu 2026-12-23 (versio 0.6.0).

### Yövuoro ja aika

- Vuoro alkaa klo 22:00 ja päättyy klo 06:00 (480 peliminuuttia).
  Yksi reaalisekunti on yksi peliminuutti, joten vuoro kestää noin
  8 minuuttia. Aika luetaan DOSin kellosta (time), joten se ei riipu
  suorittimen nopeudesta.
- Kello näkyy alapalkin vasemmassa reunassa. Tehtävälista (M) näyttää
  kunkin tehtävän tilan.
- shift_tick() päivittää kellon pelisilmukassa. Paneelien ja
  näkymien aikana kello ja viat jatkavat taustalla, koska aika
  lasketaan kellosta.

### Kolme vikaa ja niiden kulku

| Vika | Alussa | Pelaajan toimenpide | Aika | Seuraus |
| --- | --- | --- | --- | --- |
| 1. Patteri ei lämpene (asunto 12) | venttiili kiinni | AVAA PATTERIVENTTIILI | 5 min | – (vakaa) |
| 2. Verkon paine laskenut | 0.7 bar, painehälytys | ei korjattavissa itse; kirjaus | – | lämmönsiirto 60 % koko yön |
| 3. Pumppu pitää kolinaa | käy, kolisee | KAYNNISTA PUMPPU (jos pysähtynyt) | 5 min | pysähtyy klo 02:00; uudelleenkäynnistyksen jälkeen 120 min kuluttua |

- Vian eteneminen on kiinni viasta, ei kirjauksesta. Kirjaus tai muu
  työ ei pysäytä pumpun pysähtymistä.
- Pumppu näyttää vain tilansa (käy/seisoo ja ääni). Pysähtymisen
  huomaa paneelista tai mittareista.
- heating_restart_pump() käynnistää pysähtyneen pumpun uudelleen.

### Huoltokirja (K)

- Näkymä 1: kolme tehtävää ja tila: AVOIN, VALMIS (korjattu),
  KIRJATTU (lyhyt kirjaus) tai LUOVUTETTU (tarkka
  luovutuskirjaus).
- Näkymä 2: valitun tehtävän kirjausvaihtoehdot:
  - lyhyt kirjaus, 1 min,
  - tarkka luovutuskirjaus, 3 min (havainto, toimenpide ja
    jatkotoimenpide).
- Kirjausten tekstit on kirjoitettu valmiiksi (ei vapaa tekstinsyöttöä).
  Patteritehtävässä teksti on eri sen mukaan, onko venttiili jo avattu.
- Pitkä kirjaus ja lyhyt kirjaus kestävät eri ajan, joten pelaaja
  valitsee ajan ja kirjauksen laadun välillä.
- Kirjaus tallentuu tehtävälle; uusi kirjaus korvaa vanhan.

### Yhteenveto

- Kun kello on 06:00, peli näyttää YOVUORON YHTEENVETO -näkymän:
  tehtävien tilat, HUOMIOT-listan ja sanallisen arvion.
- Huomiot johdetaan tilasta: avoimet ja puutteellisesti kirjatut
  tehtävät, pumpun tila (seisoo / kolisee / normaali) ja verkon
  paine.
- Arvio: YOVUORO HOIDETTU HYVIN (kaikki tehtävät valmiita tai
  luovutettuja, pumppu käy), TEHTAVAT HOIDETTU. HUOMIOI JALJELLA
  OLEVAT VIAT tai OSA TEHTAVISTA JAETTUI AVOIMEEKSI.
- Uusia pistemenetyksiä ei ole. Enter lopettaa vuoron ja palaa
  tekstinäyttöön.

### Moduulit

- shift.c/shift.h: kello, vikojen eteneminen, tehtävien tilat,
  kirjaukset, huomiot ja arvio. Ei grafiikkaa.
- shift_view.c/shift_view.h: huoltokirjanäkymä ja yhteenvetonäkymä.
- world.c: pumpun paneelin toimenpide KAYNNISTA PUMPPU; tehtävät
  siirretty shift.c:hen.
- ui.c: ui_draw_hud(clock, text) piirtää kellon ja vihjetekstin.
- main.c: K avaa huoltokirjan, silmukka päivittää kellon ja näyttää
  yhteenvedon vuoron päätyttyä. Testi ja kuvatesti (12 kuvaa).

## Toteutettu: vaihe 6 – vikailmoitukset ja kiireellisyys (0.7.0)

Tila: toteutettu 2026-12-23 (versio 0.7.0).

### Ilmoitukset

- Kolme vikailmoitusta tulevat vuoron aikana: 22:00 (patteri,
  asunto 12), 22:10 (patterit viileitä, asunto 7) ja 22:30 (kolinaa
  seinän takana, asunto 9). Ajat ovat peliminuutteja vuoron alusta.
- Ilmoituksessa on asunto, asukkaan oma kuvaus (kaksi riviä) ja
  asukkaan alustava kiireellisyysluokka: VALITON, KIIREELLINEN,
  NORMAALI tai EI KIIREELLINEN. Luokka näytetään tekstinä ja värinä.
- Ilmoituksen kiireellisyys on asukkaan arvio, ei vian todellinen
  vakavuus. Asunto 7 vähättelee (NORMAALI, todellisuudessa verkon
  paine on alhaalla) ja asunto 9 liioittelee (VALITON,
  todellisuudessa koliseva pumppu). Pelaaja päättelee tilanteen
  mittareista ja laitteista.
- Tehtävä syntyy vasta, kun ilmoitus on tullut. Tehtävän nimi tulee
  ilmoituksesta eikä paljasta diagnoosia. Tehtävien kokonaismäärä on
  edelleen kolme; saapuneet tehtävät haetaan järjestyksessä
  (shift_active_count / shift_active_task).
- Ilmoitus avaa puhelinilmoitusnäkymän (report_view_show). Enter
  kuittaa sen. Käsittelemättömät ilmoitukset (shift_pending_report)
  näytetään ennen seuraavaa piirtoa.
- Tehtäväpaneeli (M) ja huoltokirjan tehtävälista (K) näyttävät
  kiireellisyysluokan värillisenä tekstinä, ilmoitusajan ja asukkaan
  kuvauksen. Huoltokirja listaa vain saapuneet tehtävät.

### Moduulit

- shift.c/shift.h: ilmoitusten tiedot, saapuminen, kuittaus ja
  saapuneiden tehtävien järjestys. Ei grafiikkaa.
- shift_view.c/shift_view.h: report_view_draw / report_view_show,
  huoltokirjan tehtävälista saapuneilla tehtävillä.
- main.c: tehtäväpaneeli, ilmoitusten näyttö pelisilmukassa, testit
  ja kuvatesti (15 kuvaa).

## Toteutettu: vaihe 7 – ammattilaisen tilaaminen ja huoltobudjetti (0.8.0)

Tila: toteutettu 2026-12-23 (versio 0.8.0).

### Ammattilaiset

- Jokaisella tehtävällä on yksi sopiva ammattilainen (LVI-asentaja).
  Perushinnat: patteri 150 € (työ 60 min), verkon paine 190 €
  (työ 120 min), pumppu 250 € (työ 150 min). Luvut ovat
  pelitasapainotusta.
- Vianrajaus: tarkka luovutuskirjaus (tai korjatun patterin lyhyt
  kirjaus) ennen tilausta pitää perushinnan. Ilman sitä hinta on
  perushinta + 50 € selvityslisä.
- Huoltobudjetti on 600 €. Hinta vähennetään tilattaessa. Jos budjetti
  ei riitä, tilausta ei voi tehdä (BUDJETTI EI RIITA).
- Asentaja saapuu 60 min kuluttua tilauksesta ja valmistuu työn
  keston jälkeen. Tilauksen voi perua ennen saapumista (C); maksu
  palautetaan. Saapumisen jälkeen peruutus ei ole mahdollinen.
- Pelaajan ei tarvitse odottaa: työ valmistuu taustalla
  shift_tick/update_faults-kutsussa ja peli näyttää ASENTAJA KAYNYT
  -ilmoituksen (kuten puhelinilmoitus).
- Valmistuminen korjaa vian: patteriventtiili avataan,
  heating_set_pressure_fault(0) (paine lisätty ja vuoto etsitty) tai
  heating_set_pump_noise(0) + heating_set_pump_stopped(0) ja
  next_pump_stop = NO_MORE_STOP (pumppu korjattu).

### Tehtävien tilat ja yhteenveto

- Uudet tilat: TILATTU (asentaja tilattu, työ kesken) ja HOIDETTU
  (asentaja korjasi vian). Tilat näytetään väreinä ja tekstinä.
- Yhteenveto kelpuuttaa tilatut ja hoidetut tehtävät hoidetuiksi
  (oikea apu on onnistuminen). Huomioihin tulee kesken oleva tilaus,
  ammattilaiskulut ja jäljellä oleva budjetti.

### Moduulit

- shift.c/shift.h: ammattilaisten tiedot, tilauksen tila, aikataulu,
  hinnat, budjetti, peruutus, valmistuminen, ilmoitus ja huomiot.
- shift_view.c/shift_view.h: order_view_draw/order_view_show
  (tilausnäkymä, avataan T:llä huoltokirjan tehtävälistasta),
  pro_event_view_draw/pro_event_view_show (ASENTAJA KAYNYT) sekä
  asentajatiedot huoltokirjan tehtävälistassa.
- main.c: ammattilaisilmoitukset pelisilmukassa, tehtävälistan
  värit, testit ja kuvatesti (18 kuvaa).

## Toteutettu: vaihe 8 – useampi huone ja käytävä (0.9.0)

Tila: toteutettu 2026-12-23 (versio 0.9.0).

### Huoneet

- Rakennuksessa on kolme huonetta, jotka kaikki ovat 20 x 12 ruutua
  (640 x 384 pikseliä): LAMMONJAKOHUONE, KAYTAVA ja ASUNTO 12.
- LAMMONJAKOHUONE on vanha testihuone sellaisenaan: kiertovesipumppu,
  rakennusautomaatio, menoveden ja paluuveden lämpömittarit,
  painemittari, mittaritaulu ja työkalukärry. Patteri siirrettiin
  asuntoon 12. Alaseinässä on ovi käytävään.
- KAYTAVA: käytävä, jonka alaseinässä on ovi vasemmalla
  lämmönjakohuoneeseen ja oikealla asuntoon 12. Käytävässä on kaksi
  väliseinätolppaa.
- ASUNTO 12: pieni eteinen ja huone. PATTERI (ASUNTO 12) on vasemmassa
  yläkulmassa ja ovi käytävään yläseinässä. Väliseinä erottaa eteisen
  ja huoneen.
- Uusi ruututyyppi TILE_DOOR. Ovi piirretään karmilla, ruskealla
  ovilehdellä ja kahvalla. Ovi on törmäyseste.

### Ovet ja siirtyminen

- Ovi avataan Enterillä, kun hahmo seisoo oven edessä ja katsoo sitä.
  Alapalkin vihje kertoo oven kohdalla, minne ovi johtaa
  (esim. "ENTER = SIIRRY: KAYTAVA").
- map.c:ssä on ovitaulukko: jokaisella ovella on huone, sijainti,
  kohdehuone, saapumisruutu ja suunta, johon hahmo jää katsomaan.
  Hahmo saapuu kohdehuoneessa vastaavan oven eteen ja kääntyy
  huoneeseen päin.
- Huoneen vaihtuessa main.c kutsuu enter_door-funktiota: map_set_room,
  player_init, player_set_dir ja player_forget. Tämän jälkeen
  draw_room piirtää uuden huoneen, hahmon ja alapalkin kerralla.
- Huone säilyy ennallaan, kun paneelit, mittarinäkymä, huoltokirja,
  ilmoitukset ja yhteenveto avautuvat ja sulkeutuvat.

### Kohteet

- world.c: jokaisella kohteella on huonetunnus (room). world_object_at
  palauttaa kohteen vain nykyisestä huoneesta. Patteri on asunnossa
  12 (2,1), muut seitsemän kohdetta lämmönjakohuoneessa.
- Tehtävät, viat ja mittarinäkymä ovat ennallaan. Patterin avaaminen
  asunnossa 12 vaikuttaa edelleen samaan tehtävään 1.

### Moduulit

- map.h/map.c: huonetunnukset (ROOM_HEAT, ROOM_CORRIDOR, ROOM_APT12),
  huoneiden kartat, huonenimet, map_set_room, map_room,
  map_room_name, map_door_target, TILE_DOOR ja oven piirto.
- world.c/world.h: kohteen huonetunnus ja huonekohtainen haku.
- main.c: front_tile, front_door ja enter_door, alapalkin ovivihje,
  Enter-käsittely, testit (huoneet, ovet, siirtyminen) ja kuvatesti
  (20 kuvaa, SHOT19 käytävä ja SHOT20 asunto 12).
- player.c, heating.c, shift.c, meter_view.c: ei muutoksia.

### Testaus ja rajoitukset

- HUOLTO.EXE test: huoneet ja huonekohtaiset kohteet, ovien
  kohdehuoneet ja saapumisruudut, oven törmäys (oveen ei kävellä
  läpi) ja siirtyminen huoneesta toiseen enter_door-funktiolla.
  TEST OK DOSBox-Stagingissa.
- HUOLTO.EXE shots: 20 kuvaa, SHOTS OK. Tarkistetut kuvat: SHOT1
  (lämmönjakohuone ja ovi), SHOT5 ja SHOT6 (asunto 12 ja patterin
  paneeli), SHOT19 (käytävä ja ovivihje), SHOT20 (asunto 12 ja
  patterivihje) sekä TESTIMG (lämmönjakohuone, ovi ja ovivihje).
- Liikkumista ja ovien käyttöä varsinaisessa pelisilmukassa ei voi
  testata automaattisesti; ne pitää kokeilla pelaamalla.

## Toteutettu: vaihe 9 – äänet (AdLib/OPL2) (0.10.0)

Tila: toteutettu 2026-12-23 (versio 0.10.0).

### Periaate

- Äänet syntetisoidaan suoraan AdLib-yhteensopivalle OPL2-piirille
  (YM3812). Käytetään portteja 0x388 (osoite ja status) ja 0x389
  (data). Ei äänitiedostoja, ei DMA:ta eikä keskeytyksiä.
- Kortin puuttuminen ei haittaa: porttikirjoitukset jäävät
  huomiotta. Peli ei yritä tunnistaa korttia.
- Kirjoitusviiveet: vähintään 6 lukua 0x388-portista osoite- ja
  datakirjoituksen välissä ja 35 lukua datakirjoituksen jälkeen.
- Uusi moduuli: audio.c/audio.h. Makefileen build/audio.obj.
- Kaikki äänet ovat pieniä efektejä; taustamusiikkia ei ole.

### Kanavat ja äänet

| Kanava | Käyttö | Taajuus ja vaimeneminen | Kantajan TL |
| --- | --- | --- | --- |
| 0 | askel | 96 / 78 Hz vuorotellen, nopea vaimeneminen (DR 12); uusi askel noin 0.25 s välein | 10 |
| 1 | oven matala tumahdus | 62 Hz, vaimenee noin 0.2–0.3 s | 4 |
| 2 | oven salvan klikahdus | 480 Hz, nopea vaimeneminen | 10 |
| 3 | hälytyksen 1. sävel | 880 Hz, vaimeneminen DR 9 | 0 |
| 4 | hälytyksen 2. sävel | 659 Hz, soitetaan 14 ruudun kuluttua, DR 9 | 0 |
| 5 | pumpun hurina | 64 Hz, jatkuva (EGT = 1) | 14 |
| 6 | pumpun kolina | 68 / 86 Hz vuorotellen, FM-moduloitu ja feedback; noin 1.1 s välein | 8 / 10 |
| 7 | kilahdus | 1047 Hz | 2 |
| 8 | pumpun hurinan 2. sävel | 128 Hz, hiljaisempi | 28 |

- TL on OPL2:n operaattorin voimakkuus: 0 = kovin, 63 = hiljaisin,
  askel 0.75 dB. Kantajan TL on yllä olevassa taulukossa.
  Kertakäyttöäänissa moduloiva operaattori on mykkä (TL 63);
  kolinassa moduloivan operaattorin TL on 10 (0.10.1).
- 0.10.0:ssa kantajien TL-arvot olivat 18–50 (13.5–37.5 dB
  vaimennus), joten äänet jäivät hyvin hiljaisiksi. 0.10.1:ssä
  pelaajapalautteen mukaan TL-arvot pienennettiin taulukon
  mukaisiksi (noin 3–13 kertaa kovemmat äänet).

- OPL2:n operaattoripaikat: kanavan moduloiva operaattori on
  offsetissa (ch / 3) * 8 + (ch % 3) ja kantoaalto +3.
- F-numero lasketaan kokonaisluvuilla kaavasta
  fnum = freq * 2^(20 - block) / 49716 ja pyöristetään; valitaan
  pienin block, jolla fnum mahtuu 10 bitin alueelle.
- Kertakäyttöäänet ovat perkussiivisia (EGT = 0, SL = 15, nopea DR):
  ääni vaimenee itsestään ilman ajastettua key-offia.
- Pumpun hurina on jatkuva (EGT = 1, SL = 0, DR = 0, AR = 6, RR = 8):
  key-on aloittaa pehmeän sisäänfadauksen ja key-off saa aikaan
  hitaan vaimenemisen.
- Hälytyksen toinen sävel ajastetaan ruutulaskurilla
  (ALARM_DELAY = 14). Samoin askelten väli (STEP_PERIOD = 15) ja
  kolinan väli (KNOCK_PERIOD = 66) lasketaan ruuduissa.

### Kytkentä peliin

- main.c: audio_init() heti näyttötilan ja näppäimistön alustuksen
  jälkeen. Joka ruudulla kutsutaan audio_refresh(), joka lukee
  pumpun tilan (heating.c) ja huoneen (map.c): hurina ja kolina
  kuuluvat vain ROOM_HEAT-huoneessa ja vain pumpun käydessä.
- Ääni soitetaan, kun hahmo liikkuu (askel) ja kun enter_door
  onnistuu (ovi). Hälytys soitetaan ennen puhelinilmoitusnäkymää ja
  kilahdus ennen ASENTAJA KAYNYT -ilmoitusta.
- ui_wait_key() kutsuu myös audio_refresh()-funktiota, joten
  paneelien ja näkymien aikana hälytyksen 2. sävel ja pumpun kolina
  jatkuvat.
- Vuoron päättyessä audio_shutdown() hiljentää kanavat ennen
  yhteenvetoa ja lopetuksessa ennen paluuta tekstinäyttöön.
  Testi- ja kuvatiloissa ääntä ei alusteta.

### Testaus ja rajoitukset

- HUOLTO.EXE test: äänien savutesti (audio_init, audio_refresh x20,
  askel, ovi, hälytys, audio_refresh x20, kilahdus, audio_shutdown).
  TEST OK DOSBox-Stagingissa, ei jumittumisia.
- Erillinen testiajo (host-koneella, ei mukana pelissä): audio.c
  käännettiin väärennetyllä conio.h:llä, joka tallensi kaikki
  OPL2-rekisterikirjoitukset. Tarkistettiin alustus (WSE, rytmitila
  pois, kaikki kanavat key-off, operaattorit hiljaisiksi), kanavien
  ja taajuuksien oikeellisuus, key-on/key-off-tilat, hälytyksen
  kahden sävelen järjestys, askelten ja kolinoitten väli sekä
  shutdownin hiljennys. Kaikki tarkistukset menivät läpi.
- Ääniä ei voitu kuunnella eikä äänen laatua arvioida tässä
  ympäristössä (ei äänilaitetta eikä DOSBoxin nauhoitushotkeyta).
  Käyttäjän pitää kokeilla ääniä pelaamalla; voimakkuudet ja sävyt
  ovat helposti säädettävissä audio.c:n vakioista.

## Toteutettu: pienet viimeistelyt (0.11.0)

Tila: toteutettu 2026-12-23 (versio 0.11.0).

### Huoneen nimi

- Huoneen nimi piirretään map_draw-funktiossa yläseinän päälle
  keskelle pieneen mustaan kilpeen (keltaista tekstiä skaalalla 2,
  harmaa reunus, draw_room_label map.c:ssä). Nimi tulee map.c:n
  room_names-taulukosta, joten se vaihtuu huoneen vaihtuessa.
- Kilpi on y-akselilla 5–26. Yläseinä on törmäyseste, joten hahmo ei
  koskaan peitä kilpeä.

### Lämpömittari tutkimisessa

- Työkalukärrystä saatava LAMPOMITTARI on kosketusmittari.
  Pelaajan havainnot luetaan todellisesta tilasta
  (heating_radiator_temp, heating_pump_temp), ei automaation
  anturakerroksesta.
- Patterin pintalämpötila: venttiili kiinni -> 22 °C (huoneenlämpö);
  venttiili auki -> meno- ja paluuveden keskilämpötila (terveessä
  tilassa 40 °C, matalalla paineella 33 °C, pumppu seis -> 22 °C).
- Pumpun runko seuraa paluuvettä: terve 38 °C, pumppu seis -> 22 °C.
- world.c: world_has_thermometer, world_object_can_measure
  (patteri ja kiertovesipumppu) ja world_measure_object. Mittaus
  vaatii lampomittarin inventaarioon ja on ilmainen eikä vie aikaa.
- main.c: esineen paneelissa vihje "L = MITTAA LAMPOTILA", kun
  mittari on mukana ja kohde on mitattavissa. Tulos näytetään
  paneelin tulosrivillä. Inventaariopaneeli kertoo lampomittarin
  käytön.
- Testi: lampomittarin saanti, mitattavat kohteet, patterin mittaus
  ennen ja jälkeen venttiilin avaamisen, pumpun mittaus käydessä ja
  seistessä sekä mittauksen esto ilman lampomittaria.

## Toteutettu: anturiviat ja mittausten ristiintarkistus (0.12.0)

Tila: toteutettu 2026-12-23 (versio 0.12.0). Suunnitelma ja päätökset
ovat muistiossa [Anturiviat](anturiviat.md).

- heating.c/heating.h: automaatio säätää säätöventtiiliä mitatun
  menoveden ja tavoitteen perusteella (perusasento 9 %, säätö 3 %/C,
  rajattu 0–100 %). Venttiilin avaus vaikuttaa lämmönsiirtoon: 9 %
  antaa täyden osuuden. Terveen tilan lukemat ennallaan.
- Uusi vika: menoveden lämpötila-anturi jumissa 45 °C:ssa
  (heating_set_supply_sensor_fault, heating_supply_sensor_fault).
  Automaatio sulkee venttiilin ja todellinen meno ja paluu ovat 22 °C.
- shift.c/shift.h: neljäs tehtävä (ASUNTO 5, ilmoitus klo 23:00),
  AUTOMAATIOASENTAJA 160 € / 60 min, budjetti 750 €, uusi huomio ja
  kirjaustekstit. Valmistuminen poistaa anturivian.
- world.c/world.h: world_measure_pipes (meno- ja paluuputken
  kosketusmittaus true-tilasta). meter_view.c: L-vihje ja tulosrivi.
- shift_view.c ja main.c: neljän tehtävän asettelut.
- Testattu: Open Watcom -käännös 0 varoitusta, TEST OK, SHOTS OK
  (24 kuvaa). L-näppäintä mittarinäkymässä ei voitu testata
  automaattisesti.

## Toteutettu: lisää anturivikoja (0.13.0)

Tila: toteutettu 2026-12-23 (versio 0.13.0). Suunnitelma ja päätökset
ovat muistiossa [Anturiviat](anturiviat.md).

- heating.c/heating.h: ulkolämpötila-anturin vika
  (heating_set_outdoor_sensor_fault, heating_outdoor_sensor_fault):
  anturi jumissa +10 °C:ssa (OUTDOOR_SENSOR_STUCK). Automaatio valitsee
  säätökäyrän mitatusta ulkolämpötilasta: tavoite 30 °C (terveellä
  anturilla 42 °C). Todellinen meno 30 °C, paluu 26 °C, venttiili 15 %,
  teho 50 kW, virtaus 1.1 m3/h, patterin pinta 28 °C. Matala paine +
  ulkoanturivika: meno 26 °C, paluu 24 °C, venttiili 24 %, teho 30 kW,
  virtaus 0.6 m3/h. Menoanturivika + ulkoanturivika: tavoite 30 °C,
  auto 45 °C, venttiili 0 %, meno 22 °C.
- heating.c/heating.h: käyttöveden lämpötila-anturin vika
  (heating_set_dhw_sensor_fault, heating_dhw_sensor_fault): anturi
  jumissa tavoitearvossa 58 °C:ssa. Todellinen käyttövesi
  (heating_dhw_temp) on 22 °C ja automaation lukema
  (heating_auto_dhw_temp) 58 °C. heating_init nollaa molemmat viat.
- meter_view.c: KAYTTOVESI-laatikon LAMPOTILA-rivi näyttää automaation
  lukemaa heating_auto_dhw_temp; kiekkomittari näyttää todellista
  lämpötilaa.
- shift.c/shift.h: kuusi tehtävää (SHIFT_TASK_COUNT 6), budjetti
  1000 EUR. Tehtävä 5: "5. PATTERIT OVAT HAALEITA (ASUNTO 8)",
  ilmoitus 23:30, KIIREELLINEN, AUTOMAATIOASENTAJA 140 € / 60 min.
  Tehtävä 6: "6. LAMMIN VESI ON KYLMAA (ASUNTO 3)", ilmoitus 00:00,
  VALITON, AUTOMAATIOASENTAJA 110 € / 45 min. Valmistuminen kutsuu
  heating_set_outdoor_sensor_fault(0) / heating_set_dhw_sensor_fault(0).
  Kirjaustekstit, pro-tapahtumien rivit ja kaksi uutta huomioriviä.
- shift_view.c ja main.c: kuuden tehtävän asettelut (tehtävälista M,
  huoltokirja, yhteenveto enintään 12 huomiolla). Uudet kuvat
  SHOT25-SHOT28.
- Testattu: Open Watcom -käännös 0 varoitusta, TEST OK, SHOTS OK
  (28 kuvaa). Kuvat SHOT2, SHOT10, SHOT12, SHOT15, SHOT18, SHOT24 ja
  SHOT25-SHOT28 tarkistettu. L-näppäintä ja pelaamista ei voitu
  testata automaattisesti.

## Toteutettu: testinopeutus (0.14.0)

Tila: toteutettu 2026-12-23 (versio 0.14.0).

- input.c/input.h: input_shift_down() lukee BIOSin näppäimistön
  shift-tilan (INT 16h AH=02h; AL:n bitit 0–1 = oikea/vasen Shift).
- main.c: FAST_FACTOR 4. queue_move lisää liikejonoon 20 px
  (enintään 40 px) ja move_frame_step liikuttaa 8 px ruudussa
  normaalin 5/10/2 px sijaan. F kytkee nopean ajan päälle/pois ja
  piirtää HUD:n uudelleen; nopean ajan merkintä "F = NOPEA AIKA x8"
  alapalkissa (x=76, y=452, skaala 1). ESC-valikon ohjeet piirtää
  draw_menu, jota käyttävät myös kuvat.
- shift.c/shift.h: SHIFT_TIME_FAST 8, time_fast, last_real.
  shift_tick_seconds lisää peliminuutteja real_seconds * (1 tai 8)
  ja rajaa vuoron loppuun; shift_tick laskee time(0)-erotuksen.
  shift_toggle_time_fast, shift_time_fast, shift_time_speed.
  shift_advance_minutes lisää edelleen omat peliminuutit.
  shift_init nollaa nopean ajan ja last_real-ajan.
- Testit: "TEST fast=1" (liikejonon askelten koot, nopea kello
  1x/8x, manuaaliset minuutit, vuoron loppuun rajaaminen, tilan
  nollaus). Uudet kuvat SHOT29 (HUD-merkintä) ja SHOT30 (valikko);
  kuvia yhteensä 30.
- Testattu: Open Watcom 0 varoitusta, TEST OK, SHOTS OK (30 kuvaa).
  Kuvat SHOT29 ja SHOT30 tarkistettiin. Käyttäjä testasi 0.14.0:n
  2026-12-23: nopeutukset (Shift + nuoli ja F) toimivat pelatessa
  hyvin. Automaattisesti näppäimiä ei voitu testata.

## Terminologia

- Pelissä käytetään vakiintuneita ammattitermejä, ei puhekieltä.
  Puhekieli on sallittua keskustelussa, ei pelin teksteissä.
- Termit varmistetaan lähteistä, kun on pienikin epäilys: esimerkiksi
  Rakennetun ympäristön pääsanasto (sanastot.suomi.fi), laitevalmistajien
  (Danfoss, Grundfos, Wilo) ja alan oppaiden tekstit.
- Valitut termit:
  - kiertovesipumppu (lämmitysverkon pumppu; ei "lämmönjakopumppu"
    eikä "lämpöpumppu", joka on eri laite)
  - rakennusautomaatio (suositettava termi; synonyymit
    kiinteistöautomaatio ja taloautomaatio)
  - patteri, patteriventtiili (termostaattinen patteriventtiili)
  - menovesi, paluuvesi, lämmitysverkko
  - painemittari, lämpömittari (ei "lämpötilamittari")
  - työkalukärry
- Osa termeistä voi olla pelin kontekstissa hyväksyttäviä
  (esim. säätöautomatiikka rakennusautomaation sijaan). Valittu
  termilista tarkistetaan pelin valmistuttua, ja silloin päätetään,
  tarvitseeko nimiä muuttaa.

## Mittaustiedon lähteet ja näyttölaitteet

- Periaate koskee kaikkia suureita, ei vain lämpötilaa: paine,
  virtaus, sähkövirta, jännite, pinnankorkeus, käyntiaika, kierrosluku,
  kosteus ja niin edelleen.
- Mittaustiedon lähde ja näyttötapa ovat erillisiä asioita. Laitteen
  tutkiminen näyttää vain sen, mitä laitteesta itsestään voi havaita
  (tila, ääni, tärinä, asento, merkkivalo).
- Mittausarvo luetaan aina erillisestä mittarista tai näytöstä:
  - analoginen mittari (viisari, luetaan silmällä),
  - erillinen mittalaite tai anturi,
  - automaation tai ohjauslogiikan näyttö, jossa näkyy anturin ja
    logiikan ilmoittama arvo.
- Esimerkkejä:
  - Pumppu näyttää käy/seisoo-tilan ja äänen. Paine luetaan
    painemittarista ja virtaus virtausmittarista, ei pumpusta.
  - Automaation näytön painelukema ei ole sama asia kuin putkiston
    todellinen paine. Ero tulee anturista, johdotuksesta ja logiikasta.
  - Moottorin virta luetaan virtamittarista tai moottorinsuojakytkimen
    asetuksesta, ei moottorin kyljestä.
  - Säiliön pinnankorkeus luetaan pinnankorkeusmittarista tai
    katsomalla säiliöön, ei pumpusta.
- Automaation näyttämä luku ei ole sama asia kuin järjestelmän
  todellinen tila. Tämä pätee kaikkiin suureisiin.
- Villaisin: testiversiossa 0.3.0 pumppu ja automaatio näyttivät
  lämpötiloja suoraan. Tämä korjataan vaiheessa 4.

## Mittaustiedon luotettavuus ja arkkitehtuuri

- Kaikkea mittaustietoa ei pidä olettaa oikeaksi.
- Myöhemmin voidaan toteuttaa viallisia lämpötila-antureita,
  virheellisiä painemittareita, paine-eroanturin tai sen letkujen
  vikoja, johdotus- ja liitosvikoja sekä automatiikan ja todellisten
  olosuhteiden ristiriitoja.
- Pelaajalla pitää olla mahdollisuus havaita ristiriita riippumattomilla
  mittauksilla.
- Ominaisuutta ei tarvitse toteuttaa ensimmäisessä prototyypissä, mutta
  arkkitehtuurin pitää mahdollistaa se myöhemmin (ks.
  [Jatkokehitys](jatkokehitys.md)).
- Kehityssuunnan 3 suunnitelma on muistiossa
  [Anturiviat](anturiviat.md). Siinä anturakerros ohjaa
  säätöventtiiliä mitatun menoveden perusteella, jotta anturivika
  vaikuttaa todelliseen tilaan ja ristiriita on havaittavissa
  analogisista mittareista ja kosketusmittarilla.
- Tallennus ja lataus (0.16.0) on toteutettu: uusi moduuli
  save.c/save.h, tiedosto HUOLTO.SAV pelin kansiossa (tekstimuoto
  HUOLTO-SAVE 1, kirjoitus HUOLTO.TMP:n kautta), tilannekuvat
  shift-, heating-, world- ja player-moduuleihin sekä
  map_room_is_solid-tarkistus tallennetulle hahmon sijainnille.
- Usean yön kampanja (0.17.0) on toteutettu: kolme yötä, yönumero,
  siirtyvät tehtävät ja budjetti, loppuyhteenveto, automaattinen
  tallennus yön alussa ja tallennuksen poisto vasta kampanjan
  lopussa. Öiden 2 ja 3 tuoreet mallipohjat ovat `6 7 10 3 4 12` ja
  `0 11 2 13 8 9` (U1–U8, neljä uutta vikaa kummallakin yöllä).
  heating.c:n anturitilat: menoanturi 0/1(45 C)/2(60 C), paluuvesi
  0/1(45 C)/2(25 C), ulkoanturi 0/1(+10 C)/2(-25 C) ja käyttövesi
  0/1(58 C)/2(22 C)/3(45 C). Tallennus (HUOLTO-SAVE 1) sisältää
  NIGHT 1–3, DEFS 0–13 ja HEAT-rivin nämä tilat; 0.16.0:n tallennus
  luetaan yön 1 tilana. U5 (pumppu pysähtynyt) korjautuu pelaajan
  käynnistyksellä paneelista tai LVI-asentajalla.
- Skriptattu pelitestaus: uusi moduuli script.c/script.h ja tila
  `HUOLTO.EXE play <skripti>` (SMOKE.TXT, LOAD.TXT). Skriptitilassa
  seinäkello ei juokse; aikaa siirretään `ADVANCE`-komennolla ja
  toimilla. CHECK-kentät kattavat yön, kellon, huoneen, pelaajan
  sijainnin, tehtävät, budjetin, tallennuksen, pumpputilan, anturit,
  tilaukset ja kirjaukset. Tulokset kirjoitetaan PLAY.LOG-tiedostoon
  (CHECKS n FAILED m, RESULT OK/FAIL, exit-koodi 0/1). Ohjeet:
  [AI-testaus](ai-testaus.md).
- Koonnissa siirryttiin 0.16.0:ssa medium-malliin (`-mm`), koska
  koodi ylitti small-mallin (`-ms`) 64 kt:n koodirajan. Data pysyy
  near-muistissa; `-mm` on sekä CFLAGS- että linkitysasetuksissa.
  Moduuleja on 18 (myös iv.obj, help.obj, stats.obj ja script.obj).
  Testit ja kuvatiloja ajetaan komennoilla `HUOLTO.EXE test`,
  `HUOLTO.EXE shots` ja `HUOLTO.EXE play <skripti>`.
- Versio 0.20.0 (kymmenen kehitysideaa ja neljäs yö) on toteutettu:
  uudet moduulit iv.c/iv.h (IV-suodatin, paine-ero 80/240 Pa),
  help.c/help.h (pikahyje) ja stats.c/stats.h (HUOLTO.REC,
  HUOLTO-STATS 1: CAMPAIGNS, BEST_HANDLED, BEST_NIGHT,
  LOWEST_SPENT, kirjoitus HUOLTO.STX:n kautta). shift.c: vikatyypit
  14–20, yö 4:n mallipohja `14 15 16 17 18 19 20`, 7 tehtäväpaikkaa
  (paikka 7 tyhjä öillä 1–3), 25 tehtävää, asukkaiden sävyt (tone),
  paheneminen (worsened, +50 €), vaikeustasot (RAUHALLINEN 1200 €/
  yö ja 45 min, TAVALLINEN 1000 €/60 min, KIIREINEN 900 €/90 min ja
  ilmoitusajat puoliksi), shift_spend_tools ja self-fix-tilat
  (patteriventtiilin sulku, IV-suodatin, moottorinsuoja, aiheeton
  ilmoitus). heating.c: paineanturin vika, virtauskytkimen vika,
  menoanturin johdinvika, moottorinsuoja ja patteriventtiilin vuoto.
  world.c: LAMPOKAMERA 300 € ja YLEISMITTARI 200 € työkalukärrystä,
  itse tehtävät toimenpiteet (venttiilin avaus/sulku, pumpun
  käynnistys, suodattimen vaihto, moottorinsuojan palautus).
  audio.c: mykistys (audio_set_muted/audio_is_muted). save.c:
  HUOLTO-SAVE 2, kolme tallennuspaikkaa (HUOLTO.SAV, HUOLTO1.SAV,
  HUOLTO2.SAV), varmuuskopio *.BAK, v1-tallennusten luku; uudet rivit
  BESTNIGHT, DIFFICULTY, WORSE, AUDIO, IV; TASK-rivejä 7.
  main.c: vaikeustaso- ja tallennuspaikkavalinnat, OHJEET ja AANET
  valikoissa, H-ohje, työkalukärryn ostot (1/2), 7 rivin paneelit.
  Testattu: 18 moduulia, 0 varoitusta, TEST OK (`TEST nights=1`,
  `TEST extra=1 tools=1 diff=1 worse=1 save2=1 stats=1`), SHOTS OK
  (68 kuvaa, uudet SHOT58–SHOT68), SMOKE.TXT 16/16 ja LOAD.TXT 8/8
  RESULT OK.

- Versio 0.21.0 (osion 5 ideat, viides yö ja IV-koneen sähköviat) on
  toteutettu: iv.c: IvState (suodatin, sulake, kontaktori, letku),
  iv_fan_running ja iv_auto_pressure_diff_pa; heating.c: sihti
  (teho 50 %), asunnon pääventtiili (apt_valve_closed 0..12),
  asunnon vesivuoto ja heating_set_outdoor_temp; HeatingState 17
  kenttää. shift.c: yö 5 (21 22 23 24 25 26 27), vikatyypit 21-27,
  severe_def/consequence (9, 12, 14, 21, 22, 25; lisälasku 60-200 €),
  siemenpohjaiset ilmoitusajat (seed_next LCG, shift_set_seed,
  siemen 0 = kiinteät ajat, REPORT-rivi), sää (-5 -> -18 C,
  tavoite 42 -> 52 C), harjoittelun aloitusyö (shift_set_start_night,
  shift_campaign_tasks, shift_nights_played), naapurin soitto
  uudelleen (SHIFT_CALLBACK_DELAY 15 min, report_acked 0..2).
  world.c: LAMMITYKSEN SIHTI ja ASUNNON PAANEVENTTIILI (24 kohdetta),
  IV- ja yleismittaritoiminnot. audio.c: voimakkuus (HILJAINEN/
  NORMAALI/KOVA) ja taustaäänet (IV-hurina, tuuli). stats.c:
  HUOLTO-STATS 2 ja 20 kampanjan historia, tilastoruutu. save.c:
  HUOLTO-SAVE 3 (STARTNIGHT, SEED, REPORT, CONSEQ, HEAT 17, AUDIO 2,
  IV 4; lukee v1/v2/v3) ja save_slot_info. main.c: HARJOITTELU ja
  TILASTOT aloitusvalikkoon, aloitusyön valinta, Esc-valikon
  VOIMAKKUUS, tallennuspaikan tiedot, yleismittari M-näppäimellä ja
  sijaintivihje. script.c: uudet CHECK-kentät ja VOLUME/SEED.
  Testattu: 18 moduulia, 0 varoitusta, TEST OK, SHOTS OK (81 kuvaa,
  uudet SHOT69-SHOT81), SMOKE.TXT 24/24 ja LOAD.TXT 10/10 RESULT OK.

- Versio 0.22.0 (anturivikojen vaihe 3, kuudes yö ja karttanäkymä) on
  toteutettu: heating.c: return_sensor_mode 0-3 (3 = johdinvika,
  auto lukee 0 C, tavoite 80 C) ja pressure_sensor_mode 0-2 (2 =
  piilottaa matalan paineen, todellinen 0.7 bar / auto 1.4 bar),
  heating_return_wire_fault, heating_pressure_sensor_mode ja
  heating_set_pressure_sensor_mode. iv.c: pressure_sensor_fault,
  iv_pressure_sensor_fault ja iv_set_pressure_sensor_fault
  (todellinen 80 Pa, auto 240 Pa). shift.c: vikatyypit 28-30, yö 6
  (28 29 30 0 10 23 27), SHIFT_NIGHTS 6, SHIFT_DEF_COUNT 31,
  SHIFT_CAMPAIGN_TASKS 39, shift_task_room (defect_room-taulukko) ja
  itse korjausten tunnistus 28-30. map.c: kayty-API (map_visit_room,
  map_room_visited, map_visited_count, map_visited_mask,
  map_set_visited_mask, map_reset_visited); map_set_room ei merkitse
  kaydyksi. Uusi moduuli floormap.c/floormap.h (19. moduuli):
  floormap_draw ja floormap_show, kerrospiirros (3./2./1. krs,
  kellarikerros, ulkona), boxes[] ja short_names[24], kaydyt huoneet
  sinisina nimineen, kaymattomat ?-laatikoina, oma huone keltaisella
  reunalla ja OLET TASSA, porrashuoneissa PORTAAT, avoimien
  tehtavien numerot (task paikka 0-6 -> shift_task_room -> huone).
  main.c: P avaa/sulkee kartan (myos Enter ja Esc), HUD-rivilla
  P = KARTTA (x=76) ja F-teksti (x=220), Esc-valikon vihje ja
  help.c:n P = KARTTA. save.c: HUOLTO-SAVE 4 (IV 5 kenttaa,
  VISITED-rivi PLAYER-rivin jalkeen; lukee v1-v4, versioittain
  IV-rivin kentat 1/4/5). world.c: IV-paneelin ja yleismittarin
  uudet tekstit. script.c: CHECK RETURN_WIRE, PRESSURE_SENSOR_MODE,
  IV_PRESSURE_SENSOR, VISITED, TASKROOM0-TASKROOM6; DUMP-rivit HEAT
  SENSORS2 (RETURN_WIRE, PRESSURE_SENSOR_MODE), IV PRESSURE_SENSOR
  ja MAP VISITED n MASK m ROOM_VISITED 0/1. Testattu: 19 moduulia,
  0 varoitusta, TEST OK, SHOTS OK (87 kuvaa, uudet SHOT82-SHOT87),
  SMOKE.TXT 25/25 ja LOAD.TXT 11/11 RESULT OK.

## Avoimet kysymykset (tekniikka)

- Tallennuspaikat: kolme tallennuspaikkaa (HUOLTO.SAV, HUOLTO1.SAV,
  HUOLTO2.SAV) ja varmuuskopio *.BAK (0.20.0).
- Kuka tekee grafiikan ja äänet?
- Miten peli jaetaan? (ladattava tiedosto GitHubissa)

## Muutosloki

- 2026-12-22: Tekniset lähtökohdat kirjattu: C, Open Watcom 2.x,
  16-bittinen DOS, HUOLTO.EXE, VGA Mode 13h, 320 × 200, 256 väriä,
  AdLib/OPL2, DOSBox-X, näppäimistö. Pelin tyyppi ja yövuoron kulku
  kirjattu.
- 2026-12-22: Lisätty ohjaus, äänet, hakemistorakenne,
  kehitysjärjestys ja agentin toimintaperiaatteet sekä vaatimus, että
  arkkitehtuuri sallii mittaustiedon virheet myöhemmin.
- 2026-12-22: Lisätty agentin rooli apusuunnittelijana (oma tieto +
  tarvittaessa internet). Lisätty mittaustiedon lähteet ja
  näyttölaitteet: laite näyttää vain oman tilansa, ja mittausarvo
  luetaan erikseen mittarista tai automaation näytöltä.
- 2026-12-22: Täsmennetty, että periaate koskee kaikkia suureita
  (paine, virtaus, virta, pinnankorkeus, käyntiaika jne.), ei vain
  lämpötilaa.
- 2026-12-22: Vaihe 4 toteutettu: heating.c mallintaa lämmitysverkon
  todellisen tilan ja automaation anturalukemat erikseen. Pumppu,
  putkien lämpömittarit, painemittari ja automaation näyttö ovat
  omia kohteitaan. Ensimmäinen vika: patterin termostaattiventtiili
  on kiinni, ja pelaaja avaa sen.
- 2026-12-22: Päätetty vaihtaa VGA Mode 12h:hon (640 × 480) ja
  toteuttaa yhteinen graafinen mittarinäkymä mittaritaulusta.
- 2026-12-22: Kirjoitettu tarkka suunnitelma Mode 12h -muutokselle
  ja mittarinäkymälle (0.5.0). Ei vielä toteutettu.
- 2026-12-22: Sovittu: termilista tarkistetaan pelin valmistuttua.
  Osa termeistä voi olla pelin kontekstissa OK.
- 2026-12-22: Versio 0.4.2: pelin termit korjattu ammattitermeihin
  (kiertovesipumppu, rakennusautomaatio, patteriventtiili,
  työkalukärry, lämpömittari). Lisätty terminologiaperiaate: termit
  varmistetaan lähteistä, kun on epäilystä; puhekieli ei kuulu pelin
  teksteihin.
- 2026-12-22: Versio 0.5.0 toteutettu: Mode 12h -piirto, asettelu
  640 × 480, kolmiosainen lämmönjakokeskuksen simulaatio, kartan
  mittaritaulu ja graafinen mittarinäkymä. Osittaiset tavut piirretään
  taso kerrallaan (VGA-lukot). Testattu DOSBox-Stagingissa
  (TEST OK, SHOTS OK) ja kuvat tarkistettu.
- 2026-12-22: Suunnitelma 0.5.0 päivitetty: kohteena suomalainen
  kerrostalo ja sen lämmönjakokeskus. Mittaristo jaettu kolmeen
  osaan (kaukolämpö/ensiö, lämmitysverkko/toisio, käyttövesi).
  Mittarit johdetaan simulaatiosta (ulkolämpötila → säätökäyrä →
  menoveden tavoite; pumppu, paine, säätöventtiili ja lämmönsiirrin
  vaikuttavat lämpötiloihin). Uudet esimerkkiarvot ja
  laajennettavuus anturivikoihin. Ei vielä toteutettu.
- 2026-12-22: Versio 0.4.1: mittareiden tekstit realismin mukaan.
  Laite tai mittari ei anna vihjeitä eikä valmiita tulkintoja.
  Analoginen mittari näyttää vain lukemansa (ja asteikkonsa rajat).
  Paluumittari ei näytä eroa menoveteen; pelaaja vertaa lukemia
  itse. Automaation logiikka voi laskea erotuksen digitaalisista
  antureista, mutta se on eri asia kuin analoginen mittari.
- 2026-12-22: Täsmennetty sanamuotoa: kohde on usean asunnon
  kerrostalo, ei omakotitalo. Suunnitelman sana "kaukolämpötalo"
  korjattu. Huomautettu, että testihuone ja asunnon 12 patteri ovat
  toistaiseksi yhden asunnon edustaja.
- 2026-12-23: Versio 0.6.0 (vaihe 5) toteutettu: kello 22:00–06:00,
  kolme vikaa ja pumpun aikapohjainen pysähtyminen, huoltokirja
  (lyhyt kirjaus 1 min / luovutuskirjaus 3 min) ja vuoron yhteenveto.
  Luvut ovat pelitasapainotusta.
- 2026-12-23: Versio 0.6.1: alapalkin kello piirretään vain
  muuttuneilta numeroilta (ui_draw_hud_clock), joten koko palkkia ei
  enää väläytetä joka peliminuutilla. Kello päivittyy myös paikallaan
  seisten. Tehtävälistan K = KIRJAUS avaa huoltokirjan.
- 2026-12-23: Versio 0.7.0 (vaihe 6): vikailmoitukset puhelimitse
  kello 22:00, 22:10 ja 22:30, kiireellisyysluokat tekstinä ja värinä,
  puhelinilmoitusnäkymä ja tehtävänimet ilmoituksen mukaan. Testattu
  DOSBox-Stagingissa: TEST OK, SHOTS OK (15 kuvaa).
- 2026-12-23: Versio 0.8.1: liikkumisen ja piirron korjaus.
  video_draw_sprite käyttää VGA:n kirjoitustilaa 2 (write mode 2)
  ja kirjoittaa tavun kerran kutakin väriä kohden. input_init()
  asettaa näppäimistön toiston lyhyeksi ja nopeaksi. Hahmo liikkuu
  2 pikselin askelin joka ruudunpäivityksellä (KEY_STEP 4,
  MOVE_STEP 2, MOVE_PENDING 4). Testattu DOSBox-Stagingissa:
  TEST OK, SHOTS OK (18 kuvaa).
- 2026-12-23: Versio 0.8.0 (vaihe 7): ammattilaisen tilaaminen
  (T huoltokirjassa), huoltobudjetti 600 €, +50 € selvityslisä ilman
  vianrajausta, peruutus ennen saapumista, asentajan työ taustalla,
  ASENTAJA KAYNYT -ilmoitus, tilat TILATTU ja HOIDETTU sekä
  ammattilaiskulut yhteenvetoon. Testattu DOSBox-Stagingissa:
  Open Watcom -käännös ilman virheitä, TEST OK, SHOTS OK (18 kuvaa).
  Kuvat SHOT10, SHOT16, SHOT17 ja SHOT18 tarkistettu.
- 2026-12-23: Versio 0.8.2: piirron nopeutus (lämmönjakohuone /
  mittaristo). write_masked_byte lukee vanhan tavun VGA:n
  piirisalvoihin volatile-muuttujan kautta ja kirjoittaa yhdellä
  kirjoituksella set/reset-värillä ja bittimaskilla (GC 8).
  write mode 2 ei toimi DOSBox-Stagingissa ilman piirisalvoja:
  maskin ulkopuoliset pikselit saavat piirisalvojen vanhan arvon,
  joten sprite korjattiin takaisin write_masked_byte-pohjaiseksi.
  Testattu DOSBox-Stagingissa: TEST OK, SHOTS OK (18 kuvaa),
  SHOT7 (mittarinäkymä) pikselilleen sama kuin ennen. shots -only
  kesti 6,2–6,5 s (ennen 8,4–11,1 s).
- 2026-12-23: Versio 0.8.3: hahmon liike ja piirto. Sprite
  piirretään tavu kerrallaan värikohtaisilla bittimaskeilla.
  video_save_block/video_restore_block tallentavat ja palauttavat
  hahmon taustan (4 tasoa x 24 riviä x 4 tavua), joten liikkeen
  aikana ei piirretä laattoja uudelleen. KEY_STEP 5, MOVE_PENDING 10,
  MOVE_STEP 2. Testattu: TEST OK, SHOTS OK (18 kuvaa, samat kuin
  0.8.2), liiketesti OK. 600 liikekuvaa: 1366 ms (vanha tapa 2271 ms).
- 2026-12-23: Versio 0.8.4: hahmon alaosa katosi liikkeessä, koska
  vanha kuva pyyhittiin taustaan ja uusi piirrettiin vasta sitten.
  Nyt player_draw rakentaa vanhan ja uuden spriten unionialueen
  muistiin (puhdas tausta + uusi sprite) ja kirjoittaa sen kerralla
  taso kerrallaan. player_erase poistettu; draw_room kutsuu
  player_forget-funktiota ennen map_draw-piirtoa. Testattu: TEST OK,
  SHOTS OK (18 kuvaa, samat kuin 0.8.2), liiketesti OK.
- 2026-12-23: Versio 0.8.5: suuntabugi. Nuolinappain asettaa nyt
  suunnan suoraan (nx=0, ny=0 ennen kasittelya), joten pystysuunnan
  jalkeen sivusuunta toimii. Testattu: TEST OK, SHOTS OK.
- 2026-12-23: Seuraava vaihe (0.9.0) suunniteltu: useampi huone
  (lämmönjakohuone, käytävä, asunto 12) ja ovien kautta siirtyminen.
  Ohjeet uudelle agentille: SEURAAVA_AGENTTI.md.
- 2026-12-23: Versio 0.9.0 (vaihe 8) toteutettu: useampi huone ja
  käytävä (lämmönjakohuone, käytävä, asunto 12), ovet ja siirtyminen
  huoneesta toiseen. Testattu DOSBox-Stagingissa: TEST OK, SHOTS OK
  (20 kuvaa). Liikkumista ja oven käyttöä pelaamalla ei voitu testata
  automaattisesti.
- 2026-12-23: Versio 0.10.0 (vaihe 9) toteutettu: AdLib/OPL2-äänet.
  Askeleet, oven ääni, pumpun hurina ja kolina lämmönjakohuoneessa,
  puhelinilmoituksen kaksisävelinen hälytys ja asentajan
  valmistumisen kilahdus. OPL2-rekisterikirjoitukset tarkistettiin
  erillisellä testiajolla; TEST OK ja SHOTS OK (20 kuvaa)
  DOSBox-Stagingissa. Ääniä ei voitu kuunnella tässä ympäristössä.
- 2026-12-23: Versio 0.10.1 (korjaus pelaajapalautteen mukaan):
  äänet olivat todella hiljaiset. OPL2-TL-arvoja pienennettiin
  (kantajat 0–28, kolinan moduloiva 10), joten äänet ovat noin 3–13
  kertaa kovemmat. TEST OK, SHOTS OK (20 kuvaa), OPL2-rekisterit ja
  TL-arvot tarkistettiin erillisellä testiajolla. Ääniä ei kuunneltu.
- 2026-12-23: Versio 0.11.0 (pienet viimeistelyt): huoneen nimi
  peliruudun ylareunaan (map.c) ja lampomittarin kaytto esineiden
  tutkimisessa (heating_radiator_temp, heating_pump_temp, world.c ja
  main.c: L paneelissa). Testattu DOSBox-Stagingissa: TEST OK,
  SHOTS OK (20 kuvaa). Kuvat SHOT1, SHOT3, SHOT4, SHOT5, SHOT19 ja
  SHOT20 tarkistettu; L-nappaimen toimintaa ei voitu kokea
  automaattisesti.
- 2026-12-23: Kehityssuunnan 3 (anturiviat ja mittausten
  ristiintarkistus) suunnitelma kirjoitettu muistioon anturiviat.md.
  Vaihe 1 (0.12.0): menoveden lämpötila-anturin vika, automaation
  säätö mitatusta menovedestä, tehtävä 4, automaatioasentaja ja
  kosketusmittaus mittarinäkymässä. Odottaa käyttäjän vahvistusta;
  ei vielä toteutettu.
- 2026-12-23: Versio 0.12.0 (anturiviat ja mittausten
  ristiintarkistus, vaihe 1) toteutettu: automaation säätö mitatusta
  menovedestä, menoveden lämpötila-anturin vika, tehtävä 4,
  AUTOMAATIOASENTAJA, budjetti 750 EUR ja kosketusmittaus
  mittarinäkymässä. Testattu DOSBox-Stagingissa: TEST OK, SHOTS OK
  (24 kuvaa).
- 2026-12-23: Versio 0.13.0 (lisää anturivikoja, vaihe 2):
  ulkolämpötila-anturin vika (jumissa +10 °C, säätökäyrä 30 °C),
  käyttöveden lämpötila-anturin vika (jumissa 58 °C, todellinen
  22 °C), tehtävät 5 ja 6, AUTOMAATIOASENTAJA 140 € / 60 min ja
  110 € / 45 min, budjetti 1000 EUR sekä kuuden tehtävän asettelut.
  Testattu DOSBox-Stagingissa: TEST OK, SHOTS OK (28 kuvaa).
- 2026-12-23: Versio 0.14.0 (testinopeutus): Shift + nuoli liikuttaa
  hahmoa 4x nopeammin, F kytkee 8x nopean ajan (HUD-merkintä ja
  valikon ohjeet). Uudet kuvat SHOT29 ja SHOT30 (yhteensä 30 kuvaa).
  Testattu DOSBox-Stagingissa: TEST OK (uusi rivi "TEST fast=1"),
  SHOTS OK (30 kuvaa).
- 2026-12-23: Versiot 0.13.0 ja 0.14.0 yhdistetty `main`-haaraan
  (merge-commit ace2a77, PR #5 suljettu). Päähaarassa ovat nyt versiot
  0.1.0–0.14.0.
- 2026-12-23: Käyttäjä testasi 0.14.0:n pelatessa: nopeutukset
  (Shift + nuoli 4x ja F 8x) toimivat hyvin.
- 2026-12-23: Seuraavan vaiheen (tallennus ja useampi yö) suunnitelma
  kirjoitettu muistioon useampi-yo.md: 0.15.0 tallennus ja lataus,
  0.16.0 usean yön kampanja. Odottaa käyttäjän valintoja; ei vielä
  toteutettu.
- 2026-12-23: Käyttäjän valinnat kirjattu (3 yötä, 1000 €/yö
  siirtyvällä säästöllä, automaattinen + manuaalinen tallennus, uusia
  vikoja öille 2–3, ei väsymystä). Suunnitelmaan päivitetty
  tallennusmuoto (DEFS-rivi, yhdeksän HEAT-arvoa), tehtäväpaikkojen
  yömallipohjat ja uusien vikojen ehdotus U1–U4; odottaa uusien
  vikojen vahvistusta.
- 2026-12-23: Versio 0.15.0 (koko talo): 24 huonetta (piha,
  porrashuoneet A ja B 3 kerroksessa, asunnot 1–12, kellari,
  lämmönjakohuone, ilmanvaihtokonehuone, sähköpääkeskus ja varasto).
  Piha piirretään ruutu kerrallaan draw_outside_tile-funktiolla
  (tiilitalon julkisivu, sisäänkäynnit A ja B, lumiset polut, puut,
  lumiukko). Uudet ruututyypit ja asuntojen pohjaratkaisut A, B ja C
  peilikuvineen. Ovitaulussa 46 linkkiä, asuntojen ovissa numerot
  1–12. world.c:ssä 22 kohdetta: muiden asuntojen patterit
  PATTERI (ASUNTO n), ILMANVAIHTOKONE, SAHKOPAAKESKUS ja VARASTON
  HYLLYT. Saman tilan kaikki koneet, kaapit ja hyllyt avaavat saman
  kohteen paneelin. Uusi funktio heating_network_radiator_temp()
  (meno- ja paluuveden keskilämpötila). Portaiden piirtoa
  parannettiin katselmoinnin jälkeen: neljä askelmaa ruutua kohti ja
  kaiteet vain portaan ulkoreunoihin. Parkettilattia muutettiin
  pitkiksi laudoiksi. Testattiin myös kävelyreitit kaikkiin
  kellaritiloihin ja porrashuoneiden kerroksiin. Testattu
  DOSBox-Stagingissa: Open Watcom -käännös
  ilman varoituksia, TEST OK (uusi rivi rooms/doors/walk/objects/
  tiles) ja SHOTS OK (43 kuvaa). Kuvat SHOT1, SHOT19, SHOT20 ja
  SHOT31–SHOT43 tarkistettiin. Tallennuksen ja usean yön suunnitelma
  siirrettiin versioihin 0.16.0 ja 0.17.0.
- 2026-12-23: Versio 0.16.0 (tallennus ja lataus): uusi moduuli
  save.c/save.h, tiedosto HUOLTO.SAV (HUOLTO-SAVE 1, kirjoitus
  HUOLTO.TMP:n kautta, vanha tallennus säilyy kirjoitusvirheessä),
  aloitusvalikko, Esc-valikon TALLENNA PELI, automaattitallennus
  uuden pelin alussa ja tallennuksen poisto yhteenvedon jälkeen.
  Tilannekuvat shift-, heating-, world- ja player-moduuleihin
  (ShiftState, HeatingState, WorldState, player_place,
  map_room_is_solid). Budjetit long-tyyppisinä. heating.c:hen
  paluuveden anturivika (U2: tavoite 35 C, meno/paluu 35/31 C,
  venttiili 15 %) sekä ulko- ja käyttövesianturin tilat 0/1/2
  (U3: -25 C -> tavoite 58 C; U4: todellinen vesi 75 C). Koonnissa
  medium-malli -mm small-mallin -ms sijaan (64 kt:n koodiraja).
  Testattu DOSBox-Stagingissa: Open Watcom -käännös ilman
  varoituksia (14 moduulia), TEST OK (uusi rivi "TEST save=1") ja
  SHOTS OK (45 kuvaa). Kuvat SHOT30, SHOT44 ja SHOT45 tarkistettiin.
  Aloitus- ja Esc-valikkojen näppäilyä ei voitu testata
  automaattisesti; pyydettiin käyttäjää kokeilemaan pelaamalla.
- 2026-12-23: Versio 0.17.0 (usean yön kampanja, uudet viat U1–U8
  ja skriptattu pelitestaus) toteutettu. shift.c: vikatyypit 0–13,
  yökohtaiset mallipohjat (yo 1: 0 1 2 3 4 5, yo 2: 6 7 10 3 4 12,
  yo 3: 0 11 2 13 8 9), yönvaihto ja tehtävien siirto. U1–U8:
  säätöventtiili jumissa, paluuveden anturi 45 C, ulkoanturi -25 C,
  käyttövesianturi 22 C / vesi 75 C, pumppu pysähtynyt (pelaaja voi
  käynnistää paneelista), paluuveden anturi 25 C (tavoite 55 C),
  käyttövesianturi 45 C / vesi 75 C ja menoanturi 60 C. heating.c:
  anturitilat meno 0–2, paluu 0–2, käyttövesi 0–3. save.c: DEFS
  0–13 ja HEAT-validointi. script.c/script.h: play-tila, CHECK,
  DUMP, ADVANCE, SHOT; seinäkello pysäytetty skriptitilassa.
  Testattu DOSBox-Stagingissa: Open Watcom -käännös ilman
  varoituksia (15 moduulia, -mm), TEST OK (`TEST nights=1`),
  SHOTS OK (57 kuvaa) ja SMOKE/LOAD RESULT OK (9/9 ja 4/4 CHECK
  PASS). Kuvat SHOT44, SHOT46–SHOT57 ja skriptikuvat SHOT S1–S3
  tarkistettiin.
- 2026-12-24: Versio 0.20.0 (kymmenen kehitysideaa ja neljäs yö)
  toteutettu. Uudet moduulit iv.c, help.c ja stats.c (18 moduulia).
  Vikatyypit 14–20 ja yö 4:n mallipohja 14 15 16 17 18 19 20,
  seitsemäs tehtäväpaikka, asukassävyt, itse korjattavat viat,
  erikoistyökalut (lämpökamera, yleismittari), paheneminen (+50 €),
  äänten mykistys, vaikeustasot, tallennus HUOLTO-SAVE 2, kolme
  tallennuspaikkaa, varmuuskopio *.BAK, v1-tuki ja tilastot
  HUOLTO.REC. Testattu DOSBox-Stagingissa: Open Watcom -käännös
  ilman varoituksia, TEST OK (`TEST nights=1`,
  `TEST extra=1 tools=1 diff=1 worse=1 save2=1 stats=1`), SHOTS OK
  (68 kuvaa, uudet SHOT58–SHOT68), SMOKE.TXT 16/16 ja LOAD.TXT 8/8
  PASS (`RESULT OK`). Kuvat SHOT58–SHOT68 ja skriptikuvat
  tarkistettiin.
- 2026-12-24: Versio 0.21.0 (osion 5 ideat, viides yö ja IV-koneen
  sähköviat) toteutettu. Uudet viat 21–27, vakavien vikojen
  seuraukset (lisälasku budjetista, CONSEQ), siemenpohjaiset
  ilmoitusajat (SEED/REPORT), sää (-5 -> -18 C), harjoittelutila,
  tallennus HUOLTO-SAVE 3 (v1/v2/v3), tilastoruutu ja historia
  (HUOLTO-STATS 2), tallennuspaikan tiedot, sijaintivihje,
  äänenvoimakkuus ja taustaäänet. Testattu DOSBox-Stagingissa:
  Open Watcom -käännös ilman varoituksia, TEST OK, SHOTS OK
  (81 kuvaa, uudet SHOT69–SHOT81), SMOKE.TXT 24/24 ja LOAD.TXT 10/10
  PASS (`RESULT OK`). SMOKE testaa pelin H-ohjeen ja huoltokirjan
  (K) oikeasti: se siirtää kelloa 10 min (`ADVANCE`-komennon lukuvirhe
  korjattiin script.c:ssä: arvo luetaan nyt `arg`-kentästä) ja kuittaa
  ilmoituksen ennen huoltokirjaa. Kuvat SHOT69–SHOT81 ja skriptikuvat
  tarkistettiin.
- 2026-12-24: Versio 0.22.0 (anturivikojen vaihe 3, kuudes yö ja
  karttanäkymä) toteutettu. Uusi moduuli floormap.c/floormap.h
  (19 moduulia), karttanäkymä P-näppäimellä, käytyjen huoneiden
  maski (map.c) ja VISITED-rivi, tallennus HUOLTO-SAVE 4 (lukee
  v1–v4), vikatyypit 28–30 ja yö 6 (39 tehtävää). Testattu
  DOSBox-Stagingissa: Open Watcom -käännös ilman varoituksia, TEST OK,
  SHOTS OK (87 kuvaa, uudet SHOT82–SHOT87), SMOKE.TXT 25/25 ja
  LOAD.TXT 11/11 PASS (`RESULT OK`). Kuvat SHOT82–SHOT87 ja
  skriptikuva S2B tarkistettiin.

- 2026-12-24: Versio 0.23.0 toteutettu: uusi testimoduuli
  src/test23.c (testirivi TEST v23=1; main.c:n testiapufunktioiden
  puskurit siirretty kekomuistiin, jotta 16-bittisen DOS-buildin
  data-alue riittaa) ja linkkausasetus -k4096 (4 kB pino).
  Lammitykseen patterin ilmalukko ja kayttovesikieron pumppu,
  taloon kolme uutta kohdetta (WORLD_OBJECT_COUNT 27), save v6,
  stats v3, tyokaveri, paivystyshaasteet, aamun palaute,
  paivakirja ja visuaaliset vihjeet. Testattu DOSBox-Stagingilla:
  Open Watcom -kaannos ilman varoituksia (20 moduulia), TEST OK,
  SHOTS OK (87 kuvaa), SMOKE.TXT 25/25 ja LOAD.TXT 11/11 PASS
  (RESULT OK).
