# Kiireellisyysjärjestelmä – Huoltomies – Yövuoro

Tila: suunniteltu ja päätetty (2026-12-22).

## Periaate

Kiireellisyys on selkeä mekanismi. Pelaajan ei pidä joutua
arvailemaan, mikä on kiireellistä.

- Kiireellisyys välittyy vikailmoituksen sisällöstä, asukkaan
  kuvauksesta ja mahdollisista hälytyksistä.
- Pelaaja tekee silti itse lopullisen arvion.
- Kiireellisyysjärjestelmä pidetään erillään vikojen varsinaisesta
  simulaatiologiikasta. Sitä voidaan kehittää myöhemmin.

## Tärkeä suunnitteluperiaate

Pelaajan pitää pystyä tekemään päätöksiä käytettävissä olevan tiedon
perusteella. Peli ei saa vaatia arvaamista. Peli ei saa rangaista
sellaisesta tiedosta, jota pelaajalla ei ole ollut mahdollisuutta saada.

## Kaksi eri asiaa

- **Asukkaan ilmoittama kiireellisyys** näkyy vikailmoituksessa.
- **Todellinen vian vakavuus** on pelin taustalla.

Nämä eivät ole aina samoja. Pelaaja joutuu arvioimaan tilannetta
itsenäisesti.

Pelaajalle ei näytetä missään vaiheessa erillistä "todellinen
kiireellisyys" -tietoa. Pelaaja päättelee sen havainnoistaan. Muuten
tutkimisesta katoaa osa pelin ideaa.

## Kiireellisyysluokat

| Luokka | Merkitys |
| --- | --- |
| Välitön | Turvallisuusuhka tai vahinkoriski. |
| Kiireellinen | Vaatii nopeaa selvitystä. |
| Normaali | Hoidetaan työvuoron aikana. |
| Ei kiireellinen | Voidaan siirtää myöhemmäksi. |

## Miten pelaaja tunnistaa kiireellisyyden

### 1. Vikailmoituksessa on alustava kiireellisyys

Vikailmoitusten näkymä näyttää luokan ja tekstin. Väri näytetään
värien lisäksi aina myös tekstinä, ja kiireellisyys ei perustu
pelkästään väreihin.

Esimerkki näkymästä:

```
#001 – Vesivuoto kellarissa
Klo 02:14 · Asukas 3
Välitön

#002 – Lämmitys ei toimi
Klo 02:21 · Asukas 12
Kiireellinen

#003 – Porraskäytävän lamppu
Klo 02:35 · Asukas 8
Normaali

#004 – Kellarin oven narina
Klo 02:40 · Asukas 15
Ei kiireellinen
```

Näytettävä luokka on alkuperäinen arvio, ei välttämättä todellinen
vakavuus.

Esimerkki ilmoituksen sisällöstä:

```
VIKAILMOITUS #004
Kiireellinen

Vettä kellarissa!
Asukas ilmoittaa, että teknisen tilan oven alta tulee vettä.

Ilmoitettu klo 02:14 · Asunto 3

Toimenpide: Tutki tilanne mahdollisimman pian.
```

### 2. Pelaaja ei aina saa oikeaa tietoa

Asukas voi liioitella tai vähätellä ongelmaa. Asukas voi vähätellä myös
erittäin vakavaa vikaa.

| Asukkaan ilmoitus | Todellinen tilanne |
| --- | --- |
| "Tuolla vähän haisee palaneelle." | Sähkökeskuksessa vakava vika |
| "Kellarissa on vähän vettä." | Putki vuotaa voimakkaasti |
| "Patteri pitää outoa ääntä." | Ei merkittävää vikaa |
| "Täällä on kylmä!" | Lämmitysverkko pysähtynyt |

Asukkaan luonne voi vaikuttaa ilmoitustapaan:

- Hysteerinen asukas liioittelee ongelmia.
- Välinpitämätön asukas vähättelee niitä.
- Tekninen asukas osaa kuvata havaintonsa tarkasti.
- Ikääntynyt asukas saattaa antaa epätarkkoja kuvauksia.

Tämä noudattaa tosielämän realismia: kiinteistönhoitajan arjessa
ilmoitukset ovat erilaisia.

**Tärkeä sääntö:** pelaajalle ei koskaan anneta väärää teknistä
mittaustietoa. Ainoastaan asukkaan kuvaus voi olla epätarkka.

### 3. Pelimaailma antaa lisävihjeitä

- Vesivuoto voi näkyä kartalla.
- Savu tai hälytys voi näkyä visuaalisesti.
- Lämmityksen lämpötilat voivat laskea.
- Järjestelmän hälytysvalo voi syttyä.

Pelaaja voi tutkia tilannetta ja tehdä oman arvionsa. Tutkimus
(mittareiden tarkistaminen) ei kuluta rahaa.

## Pelimekaniikka

- Väärin arvioitu kiireellisyys voi johtaa seurauksiin.
- Kiireellisen vian laiminlyönti voi pahentaa tilannetta.
- Turhan kiireellinen reagointi ei ole automaattisesti väärin. Se voi
  kuitenkin viedä aikaa muilta tehtäviltä.
- Pelkkä mittareiden tarkistaminen ja tutkiminen ei kuluta rahaa.
- Pelaaja voi merkitä tehtävän odottamaan tai siirtää sen seuraavalle
  työvuorolle perustellusti.

## Laiminlyönnin seuraukset (päätetty)

Seuraukset johtuvat itse viasta, eivät yksinkertaisesta pistevähennyksestä.

Yleistaso luokittain:

| Luokka | Mahdollinen seuraus |
| --- | --- |
| Välitön | Vahinko laajenee, turvallisuusriski kasvaa |
| Kiireellinen | Asukkaiden olosuhteet heikkenevät, vika voi pahentua |
| Normaali | Käyttömukavuus heikkenee, valituksia tulee |
| Ei kiireellinen | Pieni haitta jatkuu, mutta vakavia seurauksia ei yleensä tule |

Seuraukset vikatyypeittäin:

| Vikatyypin esimerkki | Jos pelaaja ei reagoi |
| --- | --- |
| Vesivuoto | Vuoto kasvaa, vesi leviää ja rakenteiden vaurioitumisen riski kasvaa. |
| Lämmitys ei toimi | Asunnot jäähtyvät vähitellen, asukkaiden tyytymättömyys kasvaa. |
| Patteri ei lämpene | Yksittäinen asunto jäähtyy, mutta tilanne ei yleensä muutu nopeasti vaaralliseksi. |
| IV-kone pysähtynyt | Ilmanvaihto heikkenee, sisäilma huononee ja asukkaat alkavat valittaa. |
| Pumppu pitää ääntä | Vika voi pysyä pitkään ennallaan tai pahentua ja lopulta pysäyttää pumpun. |
| Sähkövika | Voi aiheuttaa välittömän vaaran tai pahentua nopeasti. Tilanne on tehtävä turvalliseksi ja tarvittaessa kutsuttava ammattilainen. |
| Valaisin pimeänä | Haitta jatkuu, pimeä alue voi aiheuttaa turvallisuusriskin. |

Tärkeä ero: lämmityksen pysähtyminen koko rakennuksessa on aivan eri
asia kuin yhden patterin kylmeneminen.

Vian seuraukset näkyvät pelimaailmassa, eivät vain pistemenetyksinä.

## Vian pahenemisnopeus (päätetty)

Neljä nopeusluokkaa. Ne ovat pelaajalle näkymättömiä taustalla olevia
ominaisuuksia. Pelaajan ei tarvitse tietää luokitusta. Hän oppii
arvioimaan tilannetta havaintojen perusteella.

| Luokka | Aika | Esimerkki |
| --- | --- | --- |
| Välitön | Minuuteissa | Vakava vesivuoto tai vaarallinen sähkövika. Tilanne voi muuttua nopeasti. |
| Nopea | Tunneissa | Lämmityksen pysähtyminen pakkasella tai nopeasti paheneva pumppuvika. |
| Hidas | Päivissä | Ilmanvaihdon heikkeneminen tai yksittäisen patterin toimintahäiriö. |
| Vakaa | Ei itsestään pahene | Yksittäinen pimeä valaisin. Haitta jatkuu, mutta vika ei välttämättä pahene. |

Pahenemisnopeuteen vaikuttavat olosuhteet. Esimerkiksi lämmitysvika
on talvipakkasella kiireellisempi kuin kesällä.

Esimerkki vesivuodosta:

- Aluksi pieni vuoto.
- Ajan kuluessa vettä kertyy lattialle.
- Vaurioriski kasvaa.
- Lopulta voi syntyä suurempi vahinko.

Näin pelaaja oppii, miksi kiireellisyydellä on merkitystä.

Luvut ovat pelitasapainotusta, eivät tosielämän kustannus- tai
aika-arvioita.

## Lopulliset pelisäännöt (päätetty)

- Asukas voi vähätellä myös erittäin vakavaa vikaa.
- Vikailmoituksessa näkyy alustava kiireellisyysluokka.
- Pelaaja voi selvittää todellisen tilanteen tutkimalla.
- Todellinen vian vakavuus vaikuttaa seurauksiin.
- Laiminlyönnin seuraukset määräytyvät vian mukaan.
- Tehtävän voi siirtää seuraavalle vuorolle perustellulla kirjauksella.
- Turvallisuutta uhkaavaa tilannetta ei voi kuitata pelkällä
  kirjauksella.

## Avoimet kysymykset (kiireellisyys)

- Tarkat peliluvut vikatyypeittäin tarkentuvat toteutuksen yhteydessä.

## Muutosloki

- 2026-12-22: Kiireellisyysjärjestelmän suunnitelma kirjattu:
  neljä luokkaa, alustava kiireellisyys, asukkaan epätarkka kuvaus,
  pelimaailman vihjeet ja pelimekaniikan periaatteet.
- 2026-12-22: Päätetty: asukas voi vähätellä välitöntä vikaa.
  Luokat näkyvät tekstinä ja värinä. Seuraukset johtuvat viasta.
  Todellista vakavuutta ei näytetä pelaajalle. Lopulliset pelisäännöt
  kirjattu.
- 2026-12-22: Päätetty seuraukset vikatyypeittäin ja neljä
  pahenemisnopeusluokkaa (välitön, nopea, hidas, vakaa). Luvut ovat
  pelitasapainotusta.
- 2026-12-23: Versiossa 0.6.0 kiireellisyysluokkia ei vielä näytetä
  tehtävälistassa. Viat ja niiden seuraukset (pumpun pysähtyminen,
  heikentynyt lämmönsiirto) toimivat taustalla; tarkemmat
  kiireellisyystekstit tulevat myöhemmin.
- 2026-12-23: Versiossa 0.7.0 kiireellisyysluokat näytetään.
  Vikailmoitukset tulevat puhelimitse kello 22:00, 22:10 ja 22:30.
  Luokka näkyy tekstinä ja värinä ilmoitusnäkymässä, tehtävälistassa
  ja huoltokirjassa.   Luokka on asukkaan alustava arvio. Asunto 7
  vähättelee ja asunto 9 liioittelee; pelaaja päättelee todellisen
  tilanteen itse.
- 2026-12-23: Versiossa 0.8.0 ammattilaisen voi tilata tehtävälle.
  Tilausnäkymä näyttää tehtävän kiireellisyyden ja sen, onko vika
  rajattu luovutuskirjauksella. Tilatut ja hoidetut tehtävät
  lasketaan vuoron yhteenvedossa hoidetuiksi.
