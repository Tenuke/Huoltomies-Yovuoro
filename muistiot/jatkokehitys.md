# Jatkokehitys – Huoltomies – Yövuoro

Tila: ideoita tuleviin versioihin (päivitetty 2026-12-23).

Tähän muistioon on koottu kehityssuunnat, joita ei ole vielä
toteutettu:

1. Äänten viilaus
2. Useampi yö ja tallennus (tallennus 0.16.0 ja usean yön kampanja
   0.17.0 toteutettu; ks. [Useampi yö ja tallennus](useampi-yo.md))
3. Anturiviat ja mittausten ristiintarkistus (vaiheet 1 ja 2
   toteutettu 0.12.0:ssa ja 0.13.0:ssa; öiden 2–3 uudet viat U1–U8
   toteutettu 0.17.0:ssa; ks. [Anturiviat](anturiviat.md) ja
   [Useampi yö](useampi-yo.md))
4. Seuraavat pienet parannukset ja uudet viat (ehdotukset alla)

Järjestys on ehdotus, ei päätös. Jokaisesta vaiheesta sovitaan
käyttäjän kanssa ennen toteutusta.

## 1. Äänten viilaus

Tila: idea.

Lähtökohta: AdLib/OPL2-äänet toteutettiin versiossa 0.10.0 ja niiden
voimakkuutta nostettiin versiossa 0.10.1 pelaajapalautteen mukaan.
Ääniä ei ole vielä viimeistelty, eikä niiden laatua ole voitu arvioida
automaattisesti.

Ideoita:

- Voimakkuuksien ja sävien hienosäätö pelaajapalautteen mukaan
  (audio.c:n TL- ja DR-arvot).
- Uudet efektiäänet: esimerkiksi puhelimen soittoääni nykyistä
  erottuvammaksi, asentajan saapuminen, huoltokirjan kirjaus (kynä ja
  paperi) sekä oven avaaminen ja sulkeminen eri äänillä.
- Huonekohtaiset taustaäänet: esimerkiksi hiljainen taustaääni
  käytävässä ja asunnossa tai ulkoa kuuluva tuuli.
- Taustamusiikki (avoin: tuleeko sitä lainkaan).
- Äänenvoimakkuuden säätö tai mykistys valikkoon.
- Äänikortin tarkistus tai varmistus, että peli toimii myös ilman
  AdLib-yhteensopivaa ääntä (nyt peli ei yritä tunnistaa korttia).

Avoin kysymys: kuka tekee äänet ja millä työkaluilla?

## 2. Useampi yö ja tallennus

Tila: tallennus ja lataus (0.16.0) ja usean yön kampanja (0.17.0)
toteutettu 2026-12-23. Suunnitelma ja toteutuksen kuvaus ovat
muistiossa [Useampi yö ja tallennus](useampi-yo.md). Öiden 2–3 uudet
viat laajennettiin käyttäjän pyynnöstä kahdeksaan (U1–U8, neljä
kummallakin yöllä); kaikki on toteutettu ja testattu.

Lähtökohta: pelin tavoite on selvitä useampi yö. Versiossa 0.16.0
peli tallentaa tilan tiedostoon HUOLTO.SAV ja jatkaa tallennuksesta,
mutta pelissä on yhä yksi yövuoro (kello 22:00–06:00).

Päätetyt asiat (2026-12-23):

- Yksi talo ja kolme yötä (Yö 1/3–3/3). Pelillä on loppu
  (loppuyhteenveto).
- Yövuoron tulos siirtyy seuraavaan yöhön: huoltobudjetin säästö ja
  hoitamattomat tehtävät jatkuvat; korjatut viat palaavat uusina
  ilmoituksina.
- Tallennus: automaattinen tallennus jokaisen yön alussa ja
  TALLENNA PELI Esc-valikosta. Myös kesken yön voi tallentaa.
- Tallennuspaikka: yksi tiedosto HUOLTO.SAV pelin kansioon.
- Öinä 2 ja 3 on uusia vikoja: neljä uutta vikaa kummallakin yöllä
  (U1–U8, ks. useampi-yo.md).
- Väsymys (kunto) jätetään pois.
- Aloitusvalikko: UUSI PELI / JATKA PELIÄ / LOPETA (JATKA PELIÄ
  näytetään vain, jos tallennus on olemassa).

Toteutus tehtiin vaiheittain: tallennus ja lataus (0.16.0) ja useampi
yö sekä öiden välinen siirtymä (0.17.0) on tehty. Pelissä on nyt
kolmen yön kampanja, 18 tehtävää ja loppuyhteenveto.

## 3. Anturiviat ja mittausten ristiintarkistus

Tila: vaiheet 1 (0.12.0) ja 2 (0.13.0) on toteutettu: menoveden,
ulkolämpötilan ja käyttöveden lämpötila-anturien viat, tehtävät 4–6,
AUTOMAATIOASENTAJA, budjetti 1000 EUR ja kosketusmittaus
mittarinäkymässä. Suunnitelma ja toteutuksen kuvaus ovat muistiossa
[Anturiviat](anturiviat.md). Paine- ja paluuvesianturin viat sekä
johdotus- ja monimutkaisemmat viat ovat vielä ideoita;
paineanturivialle ei ole toistaiseksi hyvää asukasilmoitusta.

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

Huomio 0.11.0: lämpömittari (LAMPOMITTARI) on jo ensimmäinen oma
mittausväline. Se mittaa patterin ja pumpun pintalämpötilan
todellisesta tilasta. Anturiviat eivät ole vielä pelissä.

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

## Erillinen mittarinäkymä (toteutettu 0.5.0:ssa)

Idea: oma näkymä, jossa mittarit ja laitteet näytetään graafisesti
(yksi tai useampi kiekkomittari, automaation näyttö) ilman, että
pelaajan pitää kävellä mittarilta toiselle.

- Lähtökohta: useiden mittareiden ja laitteiden luona kiertäminen ja
  etsiminen tuntui huonolta pelikokemukselta.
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

## 4. Seuraavat pienet parannukset ja uudet viat (idea)

Tila: idea, ei toteutettu. Agentti toteuttaa näitä järjestyksessä
käyttäjän pyynnöstä.

- **Ohjeet H-näppäimellä:** oma ohjeruutu (liikkuminen, Enter,
  M, I, K, L, F, Shift+nuoli, Esc) sekä aloitusvalikkoon ohjeet.
- **Äänten mykistys:** Esc-valikkoon äänet päälle/pois -valinta ja
  muistutus asetuksesta; äänet tallentuvat tallennukseen.
- **Tallennuksen varmuuskopio:** ennen uuden tallennuksen
  kirjoittamista vanha HUOLTO.SAV kopioidaan (esim. HUOLTO.BAK),
  jos kirjoitus epäonnistuu.
- **Uusia vikoja (ehdotuksia):**
  - anturin johdotus- tai liitosvika (katkos antaa 0 C tai
    ääriarvon, oikosulku kiinteän lukeman);
  - verkoston paineanturin vika (automaatio luulee painetta
    matalaksi tai korkeaksi, vaikka analoginen painemittari on
    normaali);
  - pumpun virtauskytkimen vika (pumppu käy, mutta automaatio ei
    näe virtausta);
  - uv-koneen suodatinvika ja paine-eroanturin vika;
  - patteriventtiili vuotaa (patteri lämpenee, vaikka venttiili on
    kiinni).
- **Vaikeustasot:** esim. kiireinen yö (enemmän ilmoituksia
  samaan aikaan) ja rauhallinen yö (pidempi aika tutkia).
- **Tilastot:** kampanjan kulut, hoidetut tehtävät, käytetty aika ja
  paras yö tallennettuna erilliseen tiedostoon.
- **Useampi tallennuspaikka:** nimetty tallennus tai kolme
  tallennuspaikkaa.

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
- 2026-12-23: Muistio järjestetty kehityssuunniksi: 1. äänten
  viilaus, 2. useampi yö ja tallennus, 3. anturiviat ja mittausten
  ristiintarkistus. Äänten viilaus ja useampi yö ja tallennus lisätty
  uusina osioina; anturiviat olivat jo mukana. Erillinen
  mittarinäkymä merkitty toteutetuksi (0.5.0). Lämpömittari mainittu
  ensimmäisenä omana mittausvälineenä (0.11.0).
- 2026-12-23: Käyttäjä valitsi kehityssuunnaksi 3 (anturiviat ja
  mittausten ristiintarkistus). Vaiheen 1 suunnitelma (0.12.0)
  kirjoitettu muistioon anturiviat.md; odottaa vahvistusta.
- 2026-12-23: Käyttäjä hyväksyi suunnitelman. Vaihe 1 toteutettu
  versiona 0.12.0 (anturivika, tehtävä 4, AUTOMAATIOASENTAJA,
  budjetti 750 EUR, kosketusmittaus mittarinäkymässä). Vaiheet 2 ja 3
  jäivät ideoiksi.
- 2026-12-23: Käyttäjä pyysi suunnittelemaan ja toteuttamaan lisää
  vikoja. Vaihe 2 (0.13.0) toteutettu: ulkolämpötila-anturin vika ja
  käyttöveden lämpötila-anturin vika, tehtävät 5 ja 6,
  AUTOMAATIOASENTAJA 140 € / 60 min ja 110 € / 45 min, budjetti
  1000 EUR. Jäljelle jäivät paine- ja paluuvesianturin viat sekä
  johdotus- ja monimutkaisemmat viat.
- 2026-12-23: Käyttäjä valitsi seuraavaksi vaiheeksi tallennuksen ja
  usean yön. Suunnitelma (0.15.0 tallennus ja lataus, 0.16.0 useampi
  yö) kirjoitettu muistioon useampi-yo.md; odottaa käyttäjän
  valintoja.
- 2026-12-23: Käyttäjän valinnat kirjattu: 3 yötä, 1000 €/yö
  siirtyvällä säästöllä, automaattinen + manuaalinen tallennus, uusia
  vikoja öille 2–3 (ehdotus U1–U4 odottaa vahvistusta), ei
  väsymystä.
- 2026-12-23: Versio 0.15.0 käytettiin koko talon rakentamiseen;
  tallennus ja useampi yö siirrettiin versioihin 0.16.0 ja 0.17.0.
- 2026-12-23: Versio 0.16.0 (tallennus ja lataus) toteutettu:
  HUOLTO.SAV, aloitusvalikko, Esc-valikon TALLENNA PELI,
  automaattitallennus ja tilannekuvat. Testattu: TEST OK ja SHOTS OK
  (45 kuvaa). Usean yön kampanja (0.17.0) on seuraava vaihe.
- 2026-12-23: Versio 0.17.0 (usean yön kampanja) toteutettu:
  kolme yötä, yönvaihto, siirtyvät tehtävät ja budjetti,
  loppuyhteenveto ja uudet viat öille 2 ja 3. Käyttäjän pyynnöstä
  lisättiin kahdeksan uutta vikaa (U1–U8, neljä kummallekin yölle):
  säätöventtiili jumissa, paluuveden anturi 45 C, ulkoanturi -25 C,
  käyttövesianturi 22 C / vesi 75 C, pumppu pysähtynyt (pelaaja voi
  käynnistää paneelista), paluuveden anturi 25 C, käyttövesianturi
  45 C / vesi 75 C ja menoanturi 60 C. Skriptattu pelitestaus
  (SCRIPT.C, SMOKE.TXT, LOAD.TXT) otettu käyttöön. Testattu: 15
  moduulia, TEST OK, SHOTS OK (57 kuvaa), SMOKE/LOAD RESULT OK.
  Seuraavat ideat kirjattu tämän muistion osioon 4.
