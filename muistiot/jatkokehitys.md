# Jatkokehitys – Huoltomies – Yövuoro

Tila: kaikki osion 4 kymmenen ideaa toteutettiin versiona 0.20.0
(2026-12-24). Osion 5 kaikki ideat seka IV-koneen sähköviat (palanut
sulake, hajonnut kontaktori) toteutettiin versiona 0.21.0
(2026-12-24). Anturivikojen vaihe 3 ja karttanäkymä toteutettiin
versiona 0.22.0 (2026-12-24). Uusi kehitys jatkuu käyttäjän
valintojen mukaan. Osioon 6 on koottu uudet kehitysideat 0.22.0:n
pohjalta (arvio 2026-12-24).

Tähän muistioon on koottu kehityssuunnat. Useimmat on jo toteutettu;
tilanne näkyy alla:

1. Äänten viilaus
2. Useampi yö ja tallennus (tallennus 0.16.0 ja usean yön kampanja
   0.17.0 toteutettu; ks. [Useampi yö ja tallennus](useampi-yo.md))
3. Anturiviat ja mittausten ristiintarkistus (vaiheet 1 ja 2
   toteutettu 0.12.0:ssa ja 0.13.0:ssa; öiden 2–3 uudet viat U1–U8
   toteutettu 0.17.0:ssa; vaihe 3 toteutettu 0.22.0:ssa; ks.
   [Anturiviat](anturiviat.md) ja [Useampi yö](useampi-yo.md))
4. Seuraavien kehitysideoiden tärkeysjärjestys (toteutettu 0.20.0:ssa; ks. osio 4)
5. Ideat seuraavaan versioon (toteutettu 0.21.0:ssa; ks. osio 5)
6. Uudet kehitysideat 0.22.0:n pohjalta (arvio 2026-12-24; ks. osio 6)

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

Tila: vaiheet 1 (0.12.0), 2 (0.13.0) ja 3 (0.22.0) on toteutettu:
menoveden, ulkolämpötilan, käyttöveden, paluuveden, paineen ja IV:n
paine-eron anturiviat, tehtävät 4–6 ja yön 6 viat 28–30,
AUTOMAATIOASENTAJA, budjetti 1000 EUR, kosketusmittaus
mittarinäkymässä ja yleismittari. Suunnitelma ja toteutusten kuvaukset
ovat muistiossa [Anturiviat](anturiviat.md). Monimutkaisemmat
anturiviat ja johdotukset ovat yhä ideoita.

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

## 4. Seuraavien kehitysideoiden tärkeysjärjestys (arvio 2026-12-24)

Tila: toteutettu versiona 0.20.0 (2026-12-24). Käyttäjä valitsi
"Toteuta kaikki", ja kaikki kymmenen ideaa toteutettiin samassa
versiossa: ohjeruutu, asukassävyt ja aiheeton ilmoitus, itse
korjattavat viat, uudet vikatyypit ja neljäs yö, erikoistyökalut,
paheneminen, äänten mykistys, vaikeustasot, varmuuskopio, kolme
tallennuspaikkaa, tilastot ja äänten viilaus (uudet efektit).
Toteutuksen kuvaus: README.TXT, VERSIOHISTORIA.TXT ja PROJEKTI.md.
Arvio tehtiin käyttäjän pyynnöstä version 0.17.0:n pohjalta.

Lähtökohta: pelin rakenne on valmis ja sisältöä on paljon (kolmen yön
kampanja, 18 tehtävää, 14 vikatyyppiä, tallennus ja skriptattu
testaus). Suurimmat puutteet ovat nyt pelaajan omissa valinnoissa ja
tekemisessä: useimmat viat hoidetaan kirjauksella ja ammattilaisen
tilauksella, kaikki ilmoitukset johtavat oikeaan vikaan eikä
suunnitelman mukaisia erikoistyökaluja voi ostaa. Aikaa on yleensä
runsaasti, joten valinnat painottuvat rahaan.

Arviointiperusteet: pelillinen hyöty, työn määrä ja riski. Työmäärä
on merkitty jokaisen idean kohdalle (pieni / keskisuuri / iso).

### 1. Ohjeruutu (H) ja ohjeet aloitusvalikkoon — pieni työ

- Oma ohjeruutu, jossa ovat kaikki näppäimet ja tärkeimmät säännöt:
  liikkuminen, Enter, M, I, K, L, F, Shift+nuoli ja Esc sekä
  huoltokirjan T ja C ja mittarinäkymän L.
- Myös aloitusvalikkoon rivi OHJEET.
- Hyöty: pelissä on jo paljon näppäimiä ja uusia sääntöjä, ja ohjeet
  ovat nyt vain README.TXT:ssä. Halpa ja matalan riskin parannus,
  joka kannattaa tehdä heti ensimmäisenä.

### 2. "Ei vikaa" -ilmoitukset eli turhat asukasilmoitukset — keskisuuri työ

- Alkuperäisen suunnitelman mukaan asukas voi liioitella ja
  ilmoitukset voivat olla vääriä (PROJEKTI.md: "Oikeat ja väärät
  asukasilmoitukset"). Nyt jokainen ilmoitus johtaa oikeaan vikaan
  ja ammattilaisen tilaukseen.
- Ideoita: asukas ilmoittaa kylmästä patterista, mutta patteri on
  lämmin eikä mitään vikaa ole (tai asunnon oma venttiili on
  kiinni); asukas ilmoittaa kylmästä vedestä, mutta käyttövesi on
  58 C.
- Pelaaja tekee tarkastuskäynnin, mittaa ja päättää itse: kuittaa
  tehtävän "EI VIKAA" -kirjauksella ilman ammattilaista. Turha
  ammattilaistilaus maksaa turhaan.
- Hyöty: lisää tarkistamista ja vastuuta sekä tekee priorisoinnista
  ja budjetin käytöstä aidompaa. Peli ei arvaa eikä käytä
  satunnaislukuja: tapaus on ennalta määrätty ja mitattavissa.
- Tarvitsee: uuden vika- tai tehtävätyypin, tavan sulkea tehtävä
  ilman ammattilaista, tallennusmuodon päivityksen, tekstit, testit
  ja kuvat.
- Samalla voidaan lisätä asukkaiden sävyjä (hysteerinen,
  välinpitämätön, tekninen, ikääntynyt). Ne on jo kirjattu
  suunnitelmaan, mutta puuttuvat pelistä.

### 3. Lisää itse korjattavia vikoja — keskisuuri työ

- Nyt pelaaja voi itse hoitaa vain patteriventtiilin avaamisen ja
  pumpun uudelleenkäynnistyksen. Muut 12 vikaa korjaa ammattilainen.
- Ideoita: patteriventtiili vuotaa (sulje venttiili ja kiristä
  liitos), moottorinsuojakytkin on lauennut sähköpääkeskuksessa
  (palauta kytkin) ja ilmanvaihtokoneen suodatin on tukossa (vaihda
  suodatin). Nämä käyttäisivät sähköpääkeskuksen ja
  ilmanvaihtokonehuoneen, jotka ovat nyt vain kulissia.
- Hyöty: pelaaja tekee muutakin kuin diagnosoi ja tilaa. Samalla
  "tee itse vai tilaa" -valinta tulee useammin vastaan.

### 4. Uudet vikatyypit uusille mittauskerroille — keskisuuri–iso työ

- Ideoita: anturin johdotus- tai liitosvika (katkos antaa 0 C tai
  ääriarvon, oikosulku kiinteän lukeman), verkoston paineanturin vika
  (automaatio hälyttää, analoginen painemittari näyttää normaalia),
  pumpun virtauskytkimen vika (pumppu käy, mutta automaatio ei näe
  virtausta) ja IV-koneen suodatinvika ja paine-eroanturin vika.
- Huom: kuusi tehtäväpaikkaa ja kolme yötä ovat nyt täynnä
  (18 tehtävää). Lisää vikoja varten pitää joko nostaa tehtävien
  määrää yössä (esim. 7–8) tai lisätä neljäs yö. Molemmat muuttavat
  tallennusmuotoa, asetteluja ja loppuyhteenvetoa.
- Hyöty: jatkaa käyttäjän toivomaa uusien vikojen linjaa ja tuo
  johdotus- ja paineviat, jotka on jo suunniteltu. IV-kone vaatii
  oman simulaation; muut sopivat lämmitysmalliin.

### 5. Erikoistyökalut huoltobudjetista — iso työ

- Esim. lämpökamera (mittaa putken tai patterin ilman kosketusta)
  ja yleismittari (johdotus- ja liitosviat).
- Työkalu ostetaan huoltobudjetista, joten hankinta on aito valinta
  rahan ja nopeuden välillä. Ilman työkalua vian saa yhä selville,
  mutta hitaammin, kuten suunnitelmassa lukee (esim. lämpökamera).
- Hyöty: toteuttaa suunnitelman työkalulinjan ja antaa rahalle uuden
  käyttötarkoituksen. Paras tehdä vasta, kun on vikoja, joihin
  työkalut tuovat selvän edun (kohta 4 ja johdotusvika).

### 6. Laiminlyönnin seuraukset näkyviksi — keskisuuri työ

- Nyt hoitamatta jäänyt tehtävä siirtyy seuraavalle yölle ja
  huomioidaan loppuyhteenvedossa, mutta itse vika ei pahene
  näkyvästi.
- Ideoita: hoitamatta jäänyt vika pahenee (esim. käyttövesi 75 C
  muuttuu vaaralliseksi tai kylmä verkko jäätyy), ja siitä tulee
  seuraavalle yölle valitus, lisälasku tai kalliimpi korjaus.
- Hyöty: tekee priorisoinnista ja vastuusta konkreettista. Vaatii
  uuden tilan tallentamisen ja huolellisen tasapainotuksen, jotta
  peli ei rankaise epäreilusti.

### 7. Äänten mykistys — pieni työ

- Esc-valikkoon ÄÄNET PÄÄLLE / POIS. Asetus tallentuu tallennukseen
  tai asetustiedostoon.
- Hyöty: pieni ja selkeä parannus. Ääniä ei voi tarkistaa
  automaattisesti, joten mykistys on helppo testata kuvasta ja
  tallennuksesta.

### 8. Vaikeustasot — keskisuuri työ

- Esim. rauhallinen yö (enemmän aikaa tutkia) ja kiireinen yö
  (enemmän ilmoituksia samaan aikaan, tiukempi budjetti).
- Peli ei käytä satunnaislukuja, joten tasot ovat ennalta määrättyjä
  mallipohjia ja sääntöjä. Valinta uuden pelin alussa ja tallennukseen.
- Hyöty: uudelleenpeluuarvoa. Paras vasta, kun pelin perusvalinnat
  ovat nykyistä rikkaammat (kohdat 2–6).

### 9. Pienet parannukset — pienet työt

- Tallennuksen varmuuskopio (HUOLTO.BAK ennen uutta tallennusta):
  nykyinen kirjoitus HUOLTO.TMP:n kautta suojaa jo hyvin, joten
  hyöty on pieni.
- Tilastot (kampanjan kulut, hoidetut tehtävät, käytetty aika,
  paras yö) erilliseen tiedostoon: kiva lisä, ei muuta pelaamista.
- Useampi tallennuspaikka: kolmen yön kampanjaan yksi tallennus
  riittää.
- Uusia vikoja yllä olevien lisäksi: patteriventtiili vuotaa
  (patteri lämpenee, vaikka venttiili on kiinni) sopii kohtaan 3.

### 10. Äänten viilaus — tehdään palautteen mukaan

- Ääniä ei voi kuunnella eikä arvioida tässä ympäristössä. Uudet
  efektiäänet (erottuvampi puhelinääni, huoltokirjan kynä, oven
  avaus ja sulkeminen) ja huonekohtaiset taustaäänet kannattaa
  tehdä vasta, kun käyttäjä on kertonut, miltä peli kuulostaa ja
  mikä tuntuu puutteelta. Taustamusiikki on edelleen avoin kysymys.

### Ehdotettu toteutusjärjestys

1. 0.18.0: kohta 1 (ohjeruutu) ja kohta 7 (äänten mykistys) sekä
   tarvittaessa kohdan 9 varmuuskopio. Pieni ja matalan riskin
   viimeistelyversio.
2. 0.19.0: kohta 2 ("ei vikaa" -ilmoitukset ja asukkaiden sävyt).
   Suurin yksittäinen pelillinen parannus.
3. 0.20.0: kohta 3 (itse korjattavat viat) ja kohta 4 (uudet
   vikatyypit; samalla päätetään neljännestä yöstä tai 7–8
   tehtävästä yössä).
4. Tämän jälkeen: kohdat 5, 6 ja 8.

## 5. Ideat seuraavaan versioon (arvio 2026-12-24)

Tila: toteutettu versiona 0.21.0 (2026-12-24). Käyttäjä hyväksyi
kaikki osion ideat ja lisäsi toiveen IV-koneen sähkövioista (palanut
sulake, hajonnut kontaktori). Toteutus:

- Ilmoitusajat: siemenpohjainen LCG (siemen 0 = vanhat kiinteät ajat,
  muuten 0-20 min alku + 12-41 min välit, viimeisin <= 266 min);
  siemen ja ajat tallentuvat (SEED, REPORT); KIIREINEN puolittaa.
- Vakavat viat (9, 12, 14, 21, 22, 25): pelkkä kirjaus ei riitä;
  hoitamaton aiheuttaa lisälaskun (80/150/60/200 EUR) ja CONSEQ-rivin.
- Yö 5 ja viat 21-27: IV-sulake F1 (itse vaihto 5 min), IV-
  kontaktori (vain SAHKOMIES), lammitysverkon sihti (itse puhdistus
  10 min, teho 50 %), IV:n paine-eroanturin letku irti (itse
  kiinnitys, automaatio 240 Pa / todellinen 80 Pa), asunnon 4
  vesivuoto/paaneventtiili (HYSTERINEN, itse sulku), asunnon 6
  asukkaan oma patteriventtiili (ASUKAS ITSE, itse avaus), naapurin
  ilmoitus asunnosta 10 (NAAPURI, soitto uudelleen 15 min kuluttua).
  Uudet kohteet: LAMMITYKSEN SIHTI ja ASUNNON PAANEVENTTIILI.
- Sää: -5 C klo 02:00 asti, sitten -18 C:een (tavoite 42 -> 52 C).
- Pienet: tallennuspaikan tiedot (yo, vaikeustaso, kello, budjetti),
  tilastoruutu ja historia (HUOLTO-STATS 2, 20 kampanjaa),
  harjoittelutila (aloitusyö 1-5, ei tilastoihin), sijaintivihje
  (porrashuone ja kerros / huone).
- Äänet ja asukkaat: voimakkuus HILJAINEN/NORMAALI/KOVA, taustaäänet
  (IV-hurina, tuuli pihalla), sävyt ASUKAS ITSE ja NAAPURI,
  naapurin soitto takaisin.
- Testattu: 0 varoitusta, TEST OK, SHOTS OK (81 kuvaa), SMOKE.TXT
  24/24 ja LOAD.TXT 10/10 RESULT OK. Ks. VERSIOHISTORIA.TXT.

### 1. Ilmoitusajat vaihteleviksi — pieni–keskisuuri työ

Nyt jokaisen vian ilmoitusaika on kiinteä ja ilmoitukset tulevat
samoihin aikoihin joka pelissä: yö 1 klo 22:00, 22:10, 22:30, 23:00,
23:30 ja 00:00; yö 2 klo 22:00, 22:30, 22:45, 23:00, 23:30 ja
00:00; yö 3 klo 22:00, 22:20, 22:30, 23:00, 23:30 ja 00:00; yö 4
klo 22:00–00:00 20 minuutin välein. KIIREINEN puolittaa ajat.
Kaikki ilmoitukset tulevat siis ennen puoltayötä, vaikka vuoro
jatkuu kello 06:00 asti.

Ehdotus: aikoihin vaihtelua ja ilmoituksia myöhemmäksikin yöhön.
Kaksi tapaa, joista kumpikin säilyttää testattavuuden ja reiluuden:

- **Siemeneen perustuva vaihtelu (suositus):** uuden pelin alussa
  valitaan siemen (esim. DOSin kellonajasta), ja pieni deterministinen
  generaattori (esim. LCG) laskee jokaiselle tehtävälle
  ilmoitusajan. Siemen tallennetaan peliin, joten sama tallennus
  toistaa aina saman aikataulun. Testeissä ja skriptiajossa siemen
  voidaan asettaa kiinteäksi, joten tulokset pysyvät toistettavina.
  Myös ilmoitusajat tallennetaan tai lasketaan siemenestä, jotta
  lataus jatkaa samalla aikataululla.
- **Valmiit aikataulupohjat:** jokaiselle yölle 2–3 käsin kirjoitettua
  aikataulua, joista valitaan esim. tallennuspaikan tai pelattujen
  kampanjoiden määrän perusteella. Ei satunnaisgeneraattoria, mutta
  vaihtelua on vähemmän.

Reiluusrajat: tehtävien sisältö ja vikojen toiminta eivät muutu,
vain ilmoituksen tulohetki. Aikojen pitää olla järjestyksessä ja
niiden välissä pitää olla sen verran väliä, ettei puheluita tule
päällekkäin. Myöhäisin aika pitää valita niin, että hitaankin
ammattilaisen tilaus (saapuminen + työ) ehtii valmistua ennen klo
06:00, ellei myöhäisiä tehtäviä tehdä tarkoituksella itse
korjattaviksi. Tavallisella tasolla tämä tarkoittaisi, että viimeinen
ilmoitus tulisi viimeistään noin klo 02:30. KIIREINEN voi edelleen
tiivistää aikataulua. Huom: siemenpohjainen vaihtelu muuttaisi
aiemmin sovittua periaatetta "peli ei käytä satunnaislukuja", joten
käyttäjän varmistus tarvitaan.

### 2. Vakavien vikojen seuraukset oikeiksi — keskisuuri työ

Nyt hoitamatta jäänyt tehtävä siirtyy seuraavalle yölle merkinnällä
VIKA PAHENTUNUT ja ammattilaisen tilaus maksaa +50 EUR. Seuraava
askel: osa vioista aiheuttaisi oikean seurauksen, jos ne jätetään
hoitamatta (esim. vuotava patteriventtiili aiheuttaa vesivahingon ja
lisälaskun; 75 C käyttövesi aiheuttaa palovammavaaran ja
kiireellisen huomion). Myös suunnitelmassa oleva periaate
"välittömän vaaran tehtävää ei voi siirtää pelkällä kirjauksella"
voitaisiin toteuttaa. Vaatii tasapainotusta, tallennuksen kenttiä ja
testejä.

### 3. Uudet vikatyypit ja itse korjattavat kohteet — keskisuuri työ

Ideoita, jotka käyttäisivät nykyisiä tiloja tai toisivat uuden
toimenpiteen:

- tukkeutunut lämmitysverkon sihti (pumppu/verkko): puhdista itse.
- palanut sulake sähköpääkeskuksessa: vaihda sulake itse.
- IV-koneen paine-eroanturin letku irti: automaatio väittää
  suodatinta tukkoon, vaikka suodatin on puhdas; kiinnitä letku.
- asunnon vesivuoto: sulje asunnon pääventtiili ennen ammattilaista.
- uusi yö 5 tai toinen talo, jos sisältöä halutaan lisää.

### 4. Sää ja olosuhteet liikkeelle — keskisuuri–iso työ

Ulkolämpötila voisi muuttua yön aikana (esim. pakkanen kiristyy
-5 C:stä -18 C:een). Se muuttaa menoveden tavoitetta ja mittareita
sekä tekee kylmän verkon vioista kiireellisempiä. Simulaatio on jo
olemassa, joten muutos on mahdollinen, mutta vaatii tasapainotusta
ja testejä.

### 5. Pienet parannukset — pienet työt

- Tallennuspaikkavalikossa näkyisi nykyisen yönumeron lisäksi
  vaikeustaso, kello ja budjetti, jotta paikan valinta on helpompaa.
- Tilastoruutu, jossa näkee HUOLTO.RECin koko historian ja
  ennätykset (nyt aloitusvalikossa on vain yksi tiivistelmärivi).
- Harjoittelutila: uuden pelin voisi aloittaa suoraan esim. yöltä 4
  tai valita yön, jotta myöhempiä öitä voi kokeilla ilman koko
  kampanjaa.
- Tehtävälistassa tai karttanäkymässä näkyisi, missä päin taloa
  kohde on (porrashuone ja kerros). Sijaintivihje tuli 0.21.0:ssa ja
  karttanäkymä (P) 0.22.0:ssa; avoimien tehtävien numerot näkyvät
  kartalla huoneissaan.

### 6. Äänet ja asukkaat palautteen mukaan — pieni–keskisuuri työ

- Äänenvoimakkuus (hiljainen/normaali/kova) tai erillinen
  äänten voimakkuus valikkoon; taustaäänet (tuuli ulkona, IV-koneen
  hurina) ja mahdollinen taustamusiikki ovat vielä avoimia.
- Uudet asukassävyt ja ilmoitukset: useampia aiheettomia
  ilmoituksia (esim. asukkaan oma venttiili kiinni), naapurin
  ilmoitus tai asukkaan soitto takaisin. Sävyjen merkitystä voisi
  syventää, mutta tekninen mittausdata pysyy aina oikeana.

### Ehdotettu järjestys

1. Ilmoitusajat vaihteleviksi (käyttäjän idea) ja pienet
   tallennusvalikon ja tilastojen parannukset — nopea, näkyvä
   parannus.
2. Vakavien vikojen seuraukset ja uudet itse korjattavat viat.
3. Sää, uusi yö tai talo ja äänet käyttäjän palautteen mukaan.

## 6. Uudet kehitysideat 0.22.0:n pohjalta (arvio 2026-12-24)

> Toteutettu 0.23.0:ssa (2026-12-24): kohdat 1–6 ja 8:n ei-ääniosat
> (käyttöehdot, README, ZIP, DOSBox-X-ohjeet, tagi ja viimeinen
> testikierros). Kohdan 7 toinen talo ja äänien viilaus jäivät
> myöhemmäksi; kohdan 4 verkon paineen itse nosto jätettiin pois,
> koska se muuttaisi 0.6.0:n päätöstä.

Tila: ehdotus, ei päätöksiä. Käyttäjä pyysi ideoita 2026-12-24 eikä
vielä toteutusta; mitään koodia ei muutettu.

Lähtökohta: pelissä on nyt kuusi yötä, 39 tehtävää, 31 vikatyyppiä,
24 huonetta, karttanäkymä, tallennus v4, vaikeustasot, harjoittelu,
tilastot ja kaksi erikoistyökalua. Perusta ja sisältö ovat hyvässä
kunnossa. Suurin osa vioista on teknisten järjestelmien vikoja, ja
tieto niistä luetaan pääosin paneeleista. Seuraavat parannukset
liittyvät siksi siihen, miltä peli tuntuu ja mitä siitä jää mieleen:
miten talo näkyy ja reagoi, mitä asukkaat sanovat ja mitä
aikaisemmista öistä muistetaan. Lisäksi kaksi konseptiin kirjattua
ideaa odottaa yhä toteutusta: työkaverit/delegointi sekä
asukastyytyväisyys ja rakennuksen kunto (jälkimmäiset tulisivat
mukaan kohdassa 1 ilman uutta pisteytystä).

Arviointiperusteet: pelillinen hyöty, työn määrä ja riski. Työmäärä
on merkitty jokaisen idean kohdalle (pieni / keskisuuri / iso).
Peli ei käytä satunnaislukuja lukuun ottamatta ilmoitusaikojen
siementä, joten ideat on kirjoitettu niin, että lopputulos on
ennalta määrätty ja reilu.

### 1. Asukkaiden palaute ja huumori — pieni–keskisuuri työ

- Yön yhteenvetoon uusi osio AAMUN KUULUMISET: 2–4 asukkaan
  kommenttia, jotka on johdettu oikeista tapahtumista. Hoidettu
  tehtävä voi tuoda kiitoksen, hoitamaton valituksen ja
  lisälaskuun johtanut vika kysymyksen ("Kukaan ei käynyt").
  Kommentti riippuu asukkaan sävystä ja tehtävän tilasta.
- Ei uutta pisteytystä: palaute tulee tehtävistä ja niiden
  seurauksista, kuten muutkin seuraukset pelissä.
- Samaa palautetta voi käyttää konseptin kahteen resurssiin ilman
  uusia lukuja: yön tai kampanjan lopussa näytetään sanallinen
  arvio asukastyytyväisyydestä (kiitokset ja valitukset) ja talon
  kunnosta (seuraukset ja hoitamattomat viat). Arvio johdetaan
  tapahtumista, joten mielivaltaisia pistemenetyksiä ei tule.
- Uusia asukassävyjä ja humoristisia ilmoituksia, esimerkiksi
  PUHELIAS (asukas, jolla on pitkä tarina) ja ei-kiireellinen
  valitus kellarin lampun väristä (idea on jo haaste.md:ssä).
  Vakava tekninen mittaustieto pysyy aina oikeana, kuten ennenkin.
- Hyöty: pientä huumoria ja inhimillinen palaute, jotka on kirjattu
  pelin tavoitteisiin. Toteutus on enimmäkseen tekstiä ja
  yhteenvedon asettelua; pelin sääntöihin ei tarvitse koskea.
- Tarvitsee: tekstit jokaiselle vikatyypille, sävylle ja tilanteelle,
  yhteenvedon tilan tarkistuksen, testit ja kuvat. Jos palaute
  halutaan myös yöraportteihin (kohta 2), se tallennetaan.

### 2. Yöraportit, kampanjan päiväkirja ja tilastot — pieni–keskisuuri työ

- Nyt yön yhteenveto katoaa Enterin jälkeen, ja HUOLTO.RECiin jää
  kampanjasta vain kolme lukua (hoidetut, paras yö, kulut).
- Ideana lyhyt yöraportti jokaisesta yöstä: hoidetut/tehtävät,
  kulut, seuraukset, arvosana ja tärkeimmät huomiot. Raportit
  näkyvät kampanjan aikana esimerkiksi uudessa PÄIVÄKIRJA-
  näkymässä (tai TILASTOT-ruudun välilehtenä) ja lopuksi
  päättyneen kampanjan yhteenvedossa.
- Samalla tilastoihin voi lisätä vaikeustason, päivämäärän ja
  pelatut yöt, jotta historia kertoo enemmän kuin kolme lukua.
- Hyöty: kuuden yön kampanjasta tulee jatkumo, ja pelaaja näkee,
  miten valinnat kertyivät yöstä toiseen.
- Tarvitsee: tallennuksen uudet kentät (HUOLTO-SAVE 5, vanhat
  v1–v4 luetaan edelleen), näkymän, testit ja kuvat. HUOLTO.RECin
  muoto voi kasvaa niin, että vanha tiedosto luetaan silti.

### 3. Elävä talo: visuaaliset vihjeet — keskisuuri työ

- Nyt talon kuvat eivät juuri muutu vikojen mukana; tieto on
  paneeleissa. Ideana näyttää osa vioista jo huoneessa:
  - vesilammikko vuotavan patteriventtiilin alla (asunto 12) ja
    asunnon 4 pääventtiilin luona,
  - vilkkuva vikavalo rakennusautomaation paneelissa ja
    sähköpääkeskuksessa, kun hälytys tai vika on päällä,
  - ilmanvaihtokoneen puhaltimen pyöriminen tai pysähtyminen ja
    suodattimen tummuminen konehuoneessa,
  - pimeä valaisin porrashuoneessa (liittyy kohdan 4 uuteen työhön).
- Vihjeet luetaan aina järjestelmän todellisesta tilasta, eivät
  automaation näytöstä. Ne ovat vihjeitä, eivät valmis vastaus:
  pelaaja vahvistaa havainnon mittarilla tai paneelista.
- Hyöty: pelaaja käyttää silmiään ja tutkii taloa, ei vain
  paneeleja. Tukee havaintoihin perustuvaa diagnoosia ja tekee
  kävelystä mielekkäämpää.
- Tarvitsee: pienet piirrokset huoneiden ja kohteiden piirtoon,
  tarkistuksen ettei vihje paljasta liikaa, kuvat ja testit.
  Tallennukseen ei tarvita muutoksia.

### 4. Arjen pienet huoltotyöt ja uudet itse korjattavat viat — keskisuuri työ

- **Patterin ilmaaminen:** patterissa on ilmaa, joten patteri on
  ylhäältä kylmä ja alhaalta lämmin (tai kokonaan viileä).
  Pelaaja avaa patterin ilmausventtiilin (esim. 3–5 min), ja
  patteri alkaa lämmetä. Klassinen kiinteistönhuollon työ, joka
  sopii asuntoihin ja opettaa erottamaan ilmalukon tukkeutuneesta
  venttiilistä ja kylmästä verkosta.
- **Porrashuoneen palanut lamppu:** asukas ilmoittaa pimeästä
  porrashuoneesta, kiireellisyys EI KIIREELLINEN. Pelaaja vaihtaa
  lampun itse (5 min, pieni varaosakulu) tai kirjaa asian.
  Tällainen pieni työ tuo vastapainoa vakaville vioille ja tekee
  priorisoinnista ja huumorista aidompaa.
- **Käyttövesikierron pumppu pysähtynyt:** lämmin vesi jäähtyy
  putkiin, ja asukas valittaa, että vettä saa odottaa. Pelaaja
  käynnistää pumpun uudelleen lämmönjakohuoneesta (5 min).
  Käyttövesipuoli on vielä ohut, ja tämä on sille luonteva oma
  kohde.
- Halutessa myös **asunnon huonesulake** (palautus
  sähköpääkeskuksessa, 5 min) toisi lisää sähkötöitä.
- **Verkon paineen nosto itse täyttöventtiilistä** olisi luonteva
  jatko, mutta 0.6.0:ssa on päätetty, ettei pelaaja voi korjata
  verkon painetta itse. Se vaatisi siis käyttäjän varmistuksen ja
  muuttaisi aiemmin sovittua sääntöä; siksi se on tässä vain
  vaihtoehtona.
- Jos uusia vikoja halutaan omalle yölle, ne kannattaa sijoittaa
  seitsemännelle yölle samalla tavalla kuin 0.22.0:n viat 28–30.
  Se kasvattaa kampanjan 39 tehtävästä suuremmaksi ja vaatii
  tallennuksen ja loppuyhteenvedon päivityksen.
- Hyöty: pelaaja tekee muutakin kuin diagnosoi ja tilaa, ja
  tekeminen on lähellä oikeaa kiinteistönhuoltoa.

### 5. Työkaveri apuun eli delegointi — keskisuuri–iso työ

- Pitkään avoinna ollut konseptin idea: pelaaja voi delegoida
  tehtäviä työkaverille. Avoin kysymys on ollut, mitä delegointi
  kuluttaa. Ehdotus: **päivystävä työkaveri**, jonka voi soittaa
  apuun tehtävälistasta (esim. uusi näppäin A).
- Työkaveri hoitaa vain yksinkertaisia, itse korjattavia tehtäviä
  (patteriventtiili, pumpun käynnistys, sihti, IV:n sulake ja
  letku, suodatin, asunnon pääventtiili, asukkaan oma venttiili ja
  aiheettomat tarkistukset). Sertifikaattia vaativia sähkö- ja
  automaatiovikoja hän ei hoida, vaan niihin tarvitaan edelleen
  ammattilainen.
- Resurssi: puhelu maksaa huoltobudjetista esimerkiksi 80–120 €
  (halvempi kuin ammattilainen, mutta ei hoida kaikkea), ja
  työkaveri ehtii ottaa vain 1–2 tehtävää yössä (esim.
  rauhallisella 2, tavallisella ja kiireisellä 1). Hän saapuu
  esim. 45–60 min kuluttua ja hoitaa työn taustalla kuten
  ammattilainen.
- Vaihtoehtoinen idea: työkaveri ei korjaa vaan tekee
  tarkastuskäynnin tai kirjoittaa puolesta luovutuskirjauksen.
  Tämä on lähempänä "kirjaaminen helpommaksi", mutta se on
  tehtävä sitten erikseen.
- Hyöty: vastaa avoimeen konseptikysymykseen, toteuttaa ajatuksen
  "pelaaja ei tee kaikkea yksin" ja antaa rahalle ja ajalle uuden
  valinnan. Teknisesti voidaan pitkälti käyttää ammattilaisen
  tilaamisen rakennetta (uusi tila tai tilaustyyppi).
- Riski: sekoittuu helposti ammattilaisen tilaukseen. Siksi raja
  on selvä: halvempi, hitaampi, rajatut viat ja rajattu määrä
  yössä. Käyttäjän pitää päättää resurssi ja raja.
- Tarvitsee: tilan tallennukseen (tallennusmuoto 6, jos kohdan 2
  yöraportit toteutetaan ensin ja muoto on silloin 5), tekstit,
  ammattilaislogiikan laajennuksen, testit ja kuvat.

### 6. Päivystyshaasteet — pieni–keskisuuri työ

- Valikoima kiinteitä haasteita, jotka käyttävät jo olemassa olevia
  järjestelmiä. Esimerkkejä:
  - **KÖYHÄ YÖ:** aloita yö 4 pienellä budjetilla ja hoida
    vähintään 6/7 tehtävää.
  - **PUHDAS PÖYTÄ:** yö 5 ilman yhtään lisälaskua (ei yhtään
    seuraamusta hoitamattomasta vakavasta viasta).
  - **KOKO KAMPANJA:** kuusi yötä, tavoite esim. 36/39 tehtävää ja
    kulut alle 3400 €.
- Tarkat rajat ja tavoitteet päätetään toteutuksen yhteydessä.
  Jokainen haaste on ennalta määrätty: aloitusyö, vaikeustaso,
  budjetti, tavoite ja kiinteät ilmoitusajat (siemen 0), jotta
  tulokset ovat vertailukelpoisia.
- Kampanjan lopussa näkyy ONNISTUI / EI ONNISTUNUT, ja tulos
  kirjataan HUOLTO.RECiin haasteen nimen kanssa.
- Hyöty: uudelleenpeluuarvoa ilman uutta sisältöä. Sopii hyvin
  tilastojen ja harjoittelutilan rinnalle.
- Tarvitsee: valikon haasteille, tavoitteen tarkistuksen
  loppuyhteenvetoon, tilastomerkinnän, testit ja kuvat. Pidä
  haasteiden määrä pienenä (3–4), jotta valikko pysyy selvänä.

### 7. Toinen talo tai kausi 2 — iso työ

- Pidemmän aikavälin suunta: kokonaan uusi kohde tai toinen kausi
  uusilla huoneilla, järjestelmillä ja vioilla. Esimerkiksi
  erityyppinen talo (rivitalo, luhtitalo tai vanha talo, jossa on
  eri lämmitysjärjestelmä) toisi uutta opittavaa ja uuden
  ulkoasun.
- Tämä on iso työ: uusi kartta ja huoneet, kohteet, vikojen
  simulointi, ilmoitukset, tekstit, tallennus, testit ja kuvat.
  Se kannattaa tehdä vasta, kun nykyisen talon ideat on käyty
  läpi ja peli on muuten valmis.
- Kevyempi välimuoto on lisätä uusia vikoja ja yksi uusi yö
  nykyiseen taloon (kohta 4). Se jatkaa aiempien versioiden
  linjaa ilman uutta karttaa.

### 8. Äänet, viimeistely ja 1.0-valmistelu — pieni työ

- Äänien viilaus odottaa yhä käyttäjän palautetta, koska ääniä ei
  voi kuunnella eikä arvioida tässä ympäristössä. Käyttäjä voi
  kertoa, mikä ääni tuntuu väärältä: askeleet, ovi, pumpun hurina
  ja kolina, puhelinilmoitus, asentajan kilahdus, kynä ja paperi,
  tilausääni, taustaäänet ja voimakkuustasot. Uusia ääniä voi
  lisätä palautteen perusteella. Taustamusiikki on edelleen avoin
  kysymys.
- Valmistelu versioon 1.0.0: käyttöehdot (rajaavat vastuun ja
  toteavat, ettei peli ole opetuskäyttöön), lopullinen README,
  ladattava paketti (ZIP) ja DOSBox-X-ohjeet, versiotagi sekä
  viimeinen testikierros. Nämä kannattaa tehdä, kun käyttäjä on
  tyytyväinen sisältöön.

### Muut pienet parannukset (pienet työt)

- Aloitusvalikkoon "JATKA PELIÄ" voisi muistaa viimeksi käytetyn
  tallennuspaikan, jolloin jatkaminen on yksi Enter. Tämä on
  pieni käytettävyysparannus.
- Tekninen huomio: main.c on yli 6 300 riviä ja sisältää myös
  testit. Ennen isoa uutta sisältöä testit voisi erottaa omaan
  tiedostoon, jotta muutosten tekeminen pysyy turvallisena.

### Avoimet päätökset

- Työkaverin delegointi: mitä resurssia se kuluttaa ja montako
  tehtävää hän voi ottaa yössä (kohta 5)?
- Voiko pelaaja jatkossa nostaa verkon painetta itse
  täyttöventtiilistä (muuttaa 0.6.0:n päätöstä)?
- Halutaanko uusia vikoja nykyiseen taloon (esim. yö 7) vai
  säästetäänkö ne uuteen taloon?
- Taustamusiikki ja äänten lopullinen viilaus tarvitsevat
  käyttäjän kuuntelua.

### Ehdotettu järjestys

1. **0.23.0: kohdat 1 ja 2** (asukaspalaute, yöraportit ja
   tilastot). Kevyt ja näkyvä versio, joka ei muuta pelin sääntöjä.
   Yöraportit vaativat tallennusmuodon 5.
2. **0.24.0: kohdat 3 ja 4** (visuaaliset vihjeet ja arjen pienet
   huoltotyöt). Talosta tulee elävämpi ja tekemisestä
   monipuolisempaa.
3. **0.25.0: kohdat 5 ja 6** (työkaveri apuun ja
   päivystyshaasteet) käyttäjän valintojen mukaan.
4. **Myöhemmin: kohdat 7 ja 8** (toinen talo tai kausi 2 ja
   1.0-valmistelu), kun käyttäjä on tyytyväinen ja äänet on
   kuunneltu.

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
- 2026-12-24: Osio 4 järjestetty tärkeysjärjestykseen käyttäjän
  pyynnöstä (10 ideaa, työmääräarviot ja ehdotettu
  toteutusjärjestys 0.18.0–0.20.0). Ei toteutusta vielä.
- 2026-12-24: Käyttäjä valitsi "Toteuta kaikki". Kaikki osion 4
  kymmenen ideaa toteutettiin versiona 0.20.0: ohjeruutu, asukkaiden
  sävyt ja aiheeton ilmoitus, itse korjattavat viat, vikatyypit
  14–20 ja neljäs yö (7 tehtävää, 25 tehtävää kampanjassa),
  erikoistyökalut (lämpökamera 300 €, yleismittari 200 €),
  paheneminen (+50 €), äänten mykistys, vaikeustasot
  (rauhallinen/tavallinen/kiireinen), varmuuskopio, kolme
  tallennuspaikkaa, tilastot (HUOLTO.REC) ja uudet efektiäänet.
  Testattu: 18 moduulia, TEST OK, SHOTS OK (68 kuvaa),
  SMOKE/LOAD RESULT OK.
- 2026-12-24: 0.20.0:n jälkeen käyttäjä ehdotti ilmoitusaikojen
  vaihtelua ja pyysi ideoita seuraavaan versioon. Osio 5 kirjattu:
  ilmoitusaikojen vaihtelu (siemen tai valmiit aikataulut),
  vakavien vikojen seuraukset, uudet itse korjattavat viat, sää,
  pienet parannukset sekä äänet ja asukkaat. Ehdotuksia, ei
  päätöksiä.
- 2026-12-24: Käyttäjä hyväksyi kaikki osion 5 ideat ja lisäsi
  toiveen IV-koneen sähkövioista (palanut sulake, hajonnut
  kontaktori). Kaikki toteutettiin versiona 0.21.0: ilmoitusaikojen
  siemenpohjainen vaihtelu, vakavien vikojen seuraukset, yö 5 ja
  viat 21-27 (myös IV-sulake ja -kontaktori), sää, tallennuspaikan
  tiedot, tilastoruutu ja historia, harjoittelutila, sijaintivihje,
  äänenvoimakkuus, taustaäänet, sävyt ASUKAS ITSE ja NAAPURI sekä
  naapurin soitto takaisin. Testattu: 0 varoitusta, TEST OK,
  SHOTS OK (81 kuvaa), SMOKE/LOAD RESULT OK.
- 2026-12-24: Käyttäjä valitsi prioriteettilistan kohdat 2 ja 3:
  anturivikojen vaihe 3 ja karttanäkymä. Toteutettiin versiona
  0.22.0: vikatyypit 28–30 (paluuveden anturin johdinvika, IV:n
  paine-eroanturi viallinen, paineanturi piilottaa matalan paineen),
  kuudes yö (39 tehtävää), karttanäkymä (P, floormap.c/h, VISITED),
  tallennus HUOLTO-SAVE 4. Testattu: 0 varoitusta, TEST OK,
  SHOTS OK (87 kuvaa), SMOKE 25/25 ja LOAD 11/11 RESULT OK.
- 2026-12-24: Käyttäjä pyysi ideoita 0.22.0:n jälkeen. Osio 6
  kirjattu: asukaspalaute ja huumori, yöraportit ja tilastot,
  elävä talo (visuaaliset vihjeet), arjen pienet huoltotyöt
  (patterin ilmaaminen, porrasvalo, käyttövesikierto), työkaveri
  apuun (delegointi), päivystyshaasteet, toinen talo tai kausi 2
  sekä äänet ja 1.0-valmistelu. Ehdotuksia, ei päätöksiä; mitään
  koodia ei muutettu.
- 2026-12-24: Käyttäjä valitsi "Toteuta kaikki". Osion 6 kohdat 1–6
  ja 8:n ei-ääniosat toteutettiin versiona 0.23.0: aamun palaute ja
  paivakirja (J), yoraportit ja tilastot HUOLTO-STATS 3, visuaaliset
  vihjeet, arjen pienet huoltotyot (vikatyypit 31-35 ja yo 7),
  tyokaveri apuun (A), paivystyshaasteet (KOYHA YO, PUHDAS POYTA,
  KOKO KAMPANJA), kayttoehdot, README, ZIP, DOSBox-X-ohjeet ja tagi
  v0.23.0. Toinen talo (kohta 7), verkon paineen itse nosto ja
  aanien viilaus jaivat pois. Testattu: 0 varoitusta, TEST OK
  (TEST v23=1), SHOTS OK (87 kuvaa), SMOKE 25/25 ja LOAD 11/11
  RESULT OK. Ks. README.TXT ja VERSIOHISTORIA.TXT.
