# Kiireellisyysjärjestelmä – Huoltomies – Yövuoro

Tila: suunniteltu, odottaa toteutusta (2026-12-22).

## Periaate

Kiireellisyys pitää olla selkeä mekanismi. Pelaajan ei pidä joutua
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

## Kiireellisyysluokat

| Luokka | Merkitys |
| --- | --- |
| Välitön | Turvallisuusuhka tai vahinkoriski. |
| Kiireellinen | Vaatii nopeaa selvitystä. |
| Normaali | Hoidetaan työvuoron aikana. |
| Ei kiireellinen | Voidaan siirtää myöhemmäksi. |

## Miten pelaaja tunnistaa kiireellisyyden

### 1. Vikailmoituksessa on alustava kiireellisyys

Esimerkki puhelimen näytöltä:

```
VIKAILMOITUS #004
Kiireellinen

Vettä kellarissa!
Asukas ilmoittaa, että teknisen tilan oven alta tulee vettä.

Ilmoitettu klo 02:14 · Asunto 3

Toimenpide: Tutki tilanne mahdollisimman pian.
```

Ilmoituksessa näkyy:

- Alustava kiireellisyysluokka.
- Asukkaan kuvaus ongelmasta.
- Ilmoitusaika.
- Tarvittaessa kehotus toimenpiteestä.

### 2. Pelaaja ei aina saa oikeaa tietoa

Asukas voi liioitella tai vähätellä ongelmaa. Alustava kiireellisyys ei
siis välttämättä vastaa todellista vian vakavuutta.

Esimerkkejä:

- "Asunto on jääkylmä! Nukun kahden peiton alla!" – todellisuudessa
  yksi patteri on hieman viileä.
- "Kellarissa kuuluu outoa ääntä!" – pumppu saattaa olla
  rikkoutumassa.
- "Vettä tulee lattialle!" – todellinen vesivuoto.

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

## Avoimet kysymykset (kiireellisyys)

- Voiko alustava kiireellisyysluokka olla väärä myös toiseen suuntaan?
  Eli voiko asukas vähätellä välitöntä vikaa?
- Näkyvätkö kiireellisyysluokat pelissä samalla tavalla
  (tekstimerkintä, väri, ääni)?
- Millaisia seurauksia eri luokkien laiminlyönnistä tulee?
- Miten perusteltu siirto seuraavalle työvuorolle kirjataan?

## Muutosloki

- 2026-12-22: Kiireellisyysjärjestelmän suunnitelma kirjattu:
  neljä luokkaa, alustava kiireellisyys, asukkaan epätarkka kuvaus,
  pelimaailman vihjeet ja pelimekaniikan periaatteet.
