# Jatkokehitys – Huoltomies – Yövuoro

Tila: ideoita tuleviin versioihin (2026-12-22). Ei toteuteta
ensimmäiseen versioon täydellisenä.

## Anturien, mittareiden ja automaation virhetilanteet

Tavoite: anturien, mittareiden ja automaation virhetilanteet sekä
mittaustietojen ristiintarkistus.

Tosielämässä mittaustieto ei ole automaattisesti totta. Anturi,
johdotus, mittalaite tai itse mittauspiste voi antaa virheellistä
tietoa. Tällaiset tilanteet tekevät pelistä kiinnostavamman.

### Esimerkkejä kiinteistötekniikasta

- **Lämpötila-anturi näyttää väärin.** Lämmönsäätöautomatiikka luulee
  menoveden olevan 45 °C, vaikka todellinen lämpötila on 35 °C. Säätö
  voi toimia väärin, koska se luottaa virheelliseen mittaukseen.
- **Painemittari näyttää väärin.** Analoginen painemittari voi olla
  jumissa tai viallinen. Toisella mittarilla tehty tarkistus paljastaa
  ristiriidan.
- **Paine-eroanturi antaa väärää tietoa.** Ilmanvaihtokoneen
  automatiikka voi luulla suodattimen olevan tukossa, vaikka ongelma
  onkin anturissa tai sen paineletkussa.
- **Johdotus tai liitos aiheuttaa virheellisen mittaustiedon.** Löysä
  liitos, katkos tai oikosulku voi antaa automatiikalle virheellisen
  lukeman tai hälytyksen.

### Kolme kerrosta

Pelissä erotetaan toisistaan:

1. **Todellinen tila:** mitä järjestelmässä oikeasti tapahtuu.
2. **Järjestelmän ilmoittama tila:** mitä automatiikka ja anturit
   väittävät tapahtuvan.
3. **Pelaajan tekemät havainnot:** mitä pelaaja näkee, kuulee ja mittaa
   omilla välineillään.

Esimerkki:

- Automatiikka näyttää menovedeksi 45 °C.
- Pelaaja mittaa putkesta kosketusmittarilla 35 °C.
- Analoginen mittari näyttää vielä kolmatta lukemaa.
- Pelaajan pitää päätellä, mikä mittaustieto on luotettava ja missä
  vika saattaa olla.

Pelimekaniikka: pelaaja ei voi sokeasti luottaa automatiikan
ilmoituksiin. Hän osaa epäillä mittausta, kun havainnot eivät täsmää.

### Tärkeä suunnitteluperiaate

Peli ei saa huijata pelaajaa sattumanvaraisesti. Jos mittaus on väärä,
pelaajalla pitää olla mahdollisuus havaita ristiriita ja selvittää syy.
Väärä mittaustieto on pelimekaniikka, ei mielivaltainen ansa.

### Aikataulu

| Ominaisuus | Toteutus |
| --- | --- |
| Oikeat ja väärät asukasilmoitukset | Heti |
| Todelliset viat järjestelmissä | Heti |
| Yksinkertaiset anturiviat | Myöhemmin |
| Virheelliset mittarilukemat | Myöhemmin |
| Mittausten vertailu eri välineillä | Myöhemmin |
| Säätöautomatiikan monimutkaisemmat viat | Myöhemmin |
| Anturien kalibrointi ja johdotusviat | Mahdollinen jatkokehitys |

Nämä ominaisuudet kirjattiin myös 0.5.0-suunnitelman ulkopuolelle
(ks. [Tekniikka](tekniikka.md), kohta "Myöhempiin versioihin").

### Huomioitava jo nyt

Järjestelmän rakenne pitää suunnitella niin, että ominaisuus voidaan
lisätä myöhemmin ilman isoa uudelleenkirjoitusta. Siksi todellinen tila,
järjestelmän ilmoittama tila ja pelaajan havainnot pidetään erillään jo
alusta asti.

## Erillinen mittarinäkymä

Idea: oma näkymä, jossa mittarit ja laitteet näytetään graafisesti
(yksi tai useampi kiekkomittari, automaation näyttö) ilman, että
pelaajan pitää kävellä mittarilta toiselle.

- Lähtökohta: useiden mittareiden ja laitteiden luona kiertäminen ja
  etsiminen tuntuu huonolta pelikokemukselta.
- Graafinen toteutus 320 x 200 -tilassa on mahdollinen (esim. suuri
  kiekkomittari paneelissa tai koko ruudun mittarinäkymä).
- Päätetty 2026-12-22: yksi mittaritaulu lämmönjakohuoneessa.
  Erilliset laitekohteet säilyvät, ja niiden Enter avaa yhteisen
  näkymän, jossa kaikki mittarit ja automaation näyttö ovat
  graafisesti.
- Päätetty 2026-12-22: grafiikka piirretään VGA Mode 12h -tilaan
  (640 × 480).
- Päätetty 2026-12-22: näkymä jaetaan kolmeen osaan (kaukolämpö,
  lämmitysverkko, käyttövesi) ja mittarit johdetaan lämmönjako-
  keskuksen simulaatiosta. Katso [Tekniikka](tekniikka.md),
  suunnitelma 0.5.0.

## Muutosloki

- 2026-12-22: Anturien, mittareiden ja automaation virhetilanteet sekä
  mittaustietojen ristiintarkistus kirjattu jatkokehitysideoiksi.
- 2026-12-22: Erillinen graafinen mittarinäkymä kirjattu
  kehitysideaksi. Taustalla havainto, että mittarilta toiselle
  kävely ja etsiminen ei tunnu hyvältä.
- 2026-12-22: Täydennetty: virheelliset mittarilukemat ja
  säätöautomatiikan monimutkaisemmat viat jäävät myöhempiin
  versioihin. Näkymän kolmiosainen rakenne ja simulaatioperustainen
  mittaristo kirjattu suunnitelmaan 0.5.0.
