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
| Grafiikka | VGA Mode 13h |
| Resoluutio | 320 × 200 pikseliä |
| Värit | 256 väriä |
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
  laitekohteet säilyvät ja avaavat yhteisen näkymän. Mittareita
  voi näyttää graafisesti (kiekkomittari, viisari, rajat).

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

## Avoimet kysymykset (tekniikka)

- Mihin tallennus tehdään? (esim. tiedosto kiintolevylle)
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
- 2026-12-22: Sovittu: termilista tarkistetaan pelin valmistuttua.
  Osa termeistä voi olla pelin kontekstissa OK.
- 2026-12-22: Versio 0.4.2: pelin termit korjattu ammattitermeihin
  (kiertovesipumppu, rakennusautomaatio, patteriventtiili,
  työkalukärry, lämpömittari). Lisätty terminologiaperiaate: termit
  varmistetaan lähteistä, kun on epäilystä; puhekieli ei kuulu pelin
  teksteihin.
- 2026-12-22: Versio 0.4.1: mittareiden tekstit realismin mukaan.
  Laite tai mittari ei anna vihjeitä eikä valmiita tulkintoja.
  Analoginen mittari näyttää vain lukemansa (ja asteikkonsa rajat).
  Paluumittari ei näytä eroa menoveteen; pelaaja vertaa lukemia
  itse. Automaation logiikka voi laskea erotuksen digitaalisista
  antureista, mutta se on eri asia kuin analoginen mittari.
