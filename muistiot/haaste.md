# Pelin haaste – Huoltomies – Yövuoro

Tila: hahmotelma (2026-12-22).

## Periaate

Pelin haaste muodostuu kolmesta asiasta: aika, priorisointi ja
vastuun kantaminen.

## 1. Aika

- Yövuorossa on rajallinen aika.
- Kaikkia ongelmia ei ehdi ratkaista.
- Pelaajan pitää valita, mihin aikansa käyttää.

## 2. Priorisointi

Ongelmat eivät ole samanarvoisia. Pelaajan pitää tunnistaa, mikä on
kiireellistä ja mikä ei. Kiireellisyydelle on oma mekanismi:
[Kiireellisyysjärjestelmä](kiireellisyys.md).

Esimerkkejä:

- Vesivuoto: kiireellinen.
- Lämmitys ei toimi: kiireellinen.
- Yksi patteri vähän viileä: voidaan tutkia myöhemmin.
- Asukas valittaa kellarin lampun väristä: ei ehkä kiireellinen. 😁

## 3. Vastuun kantaminen

Pelaaja voi valita, miten hän hoitaa vian:

- Selvittää vian itse.
- Rajata vian ja tehdä turvallisen väliaikaisen ratkaisun.
- Tilata ammattilaisen.
- Jättää asian seuraavalle työvuorolle asianmukaisesti kirjattuna.

Nämä vaihtoehdot kuvaavat, että huoltomiehen vastuu ei ole vain
korjaaminen. Oikea ratkaisu voi olla myös vian rajaaminen tai avun
pyytäminen.

## Kirjaus seuraavalle työvuorolle (päätetty)

Pelissä on yksinkertainen sähköinen huoltokirja.

Esimerkki:

```
Huoltokirja – tehtävän siirto

Odottaa seuraavaa työvuoroa

Tehtävä #003: Porraskäytävän valaistus

- Havainto: Valaisin ei syty.
- Tutkimus: Lamppu tarkistettu, ei korjausta tehty.
- Syy siirtoon: Varaosa puuttuu.
- Jatkotoimenpide: Hanki uusi valaisin.
- Kiireellisyys: Normaali.

Kirjaus klo 05:42 · Yövuoro

Kirjaus valmis
```

Siirron yhteydessä pelaajan pitää antaa:

1. Mitä havaittiin?
2. Mitä tehtiin?
3. Miksi työtä ei saatu valmiiksi?
4. Mitä seuraavan vuoron pitää tehdä?

**Tärkeä rajoitus:** välittömän vaaran tehtävää ei voi siirtää
pelkällä kirjauksella. Pelaajan täytyy ensin tehdä tilanteesta
turvallinen omien oikeuksiensa ja käytettävissä olevien toimintojen
puitteissa tai hälyttää apua.

### Kirjauksen ajankäyttö (päätetty)

Kirjaamisen pitää olla tärkeää, mutta siitä ei saa tulla tylsää
paperityösimulaattoria.

| Kirjaus | Aika |
| --- | --- |
| Lyhyt kirjaus | 1 peliminuutti |
| Normaali työselostus | 2 peliminuuttia |
| Tarkka luovutuskirjaus seuraavalle vuorolle | 3 peliminuuttia |

### Kirjauksen vaikutukset (päätetty)

- Seuraava työvuoro tietää, mitä on jo tutkittu.
- Pelaaja ei joudu aloittamaan selvitystä alusta.
- Puutteellinen kirjaus voi aiheuttaa turhaa työtä tai väärän
  korjaustoimenpiteen.
- Hyvä kirjaus parantaa työvuoron arviointia.

Kirjaaminen ei saa pysäyttää vian pahenemista. Se ei myöskään korvaa
välitöntä turvallisuustoimenpidettä.

## Avoimet kysymykset (haaste)

- Miten puutteellinen kirjaus näkyy pelissä konkreettisesti?
  (0.8.0: puutteellinen kirjaus nostaa ammattilaisen hintaa 50 €.)
- Mitä "tilaa ammattilainen" maksaa ja kauanko siinä kestää?
  (ratkaistu 0.8.0:ssa, ks. [Ammattilaiset](ammattilaiset.md))

## Muutosloki

- 2026-12-22: Pelin haaste kirjattu: aika, priorisointi ja vastuun
  kantaminen. Kirjaus seuraavalle työvuorolle kirjattu avoimeksi
  ideaksi.
- 2026-12-22: Priorisoinnin tueksi lisätty kiireellisyysjärjestelmä
  omaan tiedostoon. Kysymys kiireellisyydestä poistettu tästä
  muistiosta.
- 2026-12-22: Päätetty: pelissä on sähköinen huoltokirja. Kirjaus
  vaatii havainnon, tutkimuksen, syyn siirtoon ja jatkotoimenpiteen.
  Välittömän vaaran tehtävää ei voi siirtää pelkällä kirjauksella.
- 2026-12-22: Päätetty kirjauksen ajankäyttö (1–3 peliminuuttia) ja
  vaikutukset. Kirjaaminen ei pysäytä vian pahenemista.
- 2026-12-23: Kirjaus ja siirto toteutettu versiossa 0.6.0:
  huoltokirja (K) avaa tehtävälistan ja kirjausvaihtoehdot (lyhyt
  1 min / tarkka luovutuskirjaus 3 min). Toteutus on kuvattu
  tiedostossa [Tekniikka](tekniikka.md).
- 2026-12-23: Versiossa 0.8.0 huoltokirjan tehtävälistasta voi
  tilata ammattilaisen (T). Hyvä kirjaus pitää perushinnan; ilman
  vianrajausta hinta nousee 50 €. Tilauksen voi perua ennen
  asentajan saapumista.
