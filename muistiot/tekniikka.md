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

## Avoimet kysymykset (tekniikka)

- Mihin tallennus tehdään? (esim. tiedosto kiintolevylle)
- Äänen laajuus: musiikki, äänet vai molemmat?
- Kuka tekee grafiikan ja äänet?
- Mitä ensimmäiseen versioon kuuluu? (talon koko, vikojen määrä,
  yövuorojen määrä)
- Miten peli jaetaan? (ladattava tiedosto GitHubissa)

## Muutosloki

- 2026-12-22: Tekniset lähtökohdat kirjattu: C, Open Watcom 2.x,
  16-bittinen DOS, HUOLTO.EXE, VGA Mode 13h, 320 × 200, 256 väriä,
  AdLib/OPL2, DOSBox-X, näppäimistö. Pelin tyyppi ja yövuoron kulku
  kirjattu.
