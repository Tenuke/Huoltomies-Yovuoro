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
| Mittausten vertailu eri välineillä | Myöhemmin |
| Anturien kalibrointi ja johdotusviat | Mahdollinen jatkokehitys |

### Huomioitava jo nyt

Järjestelmän rakenne pitää suunnitella niin, että ominaisuus voidaan
lisätä myöhemmin ilman isoa uudelleenkirjoitusta. Siksi todellinen tila,
järjestelmän ilmoittama tila ja pelaajan havainnot pidetään erillään jo
alusta asti.

## Muutosloki

- 2026-12-22: Anturien, mittareiden ja automaation virhetilanteet sekä
  mittaustietojen ristiintarkistus kirjattu jatkokehitysideoiksi.
