# Ammattilaiset – Huoltomies – Yövuoro

Tila: päätetty (2026-12-22). Luvut ovat pelitasapainotusta, eivät
tosielämän kustannus- tai aika-arvioita.

## Periaate

Pelaajalla ei ole kaikkia pätevyyksiä eikä kaikkia välineitä.
Ammattilaisen tilaaminen on siksi tärkeä pelimekaniikka.

Pelaaja saa onnistua myös silloin, kun hän ei itse korjaa vikaa. Jos
hän tunnistaa ongelman, tekee tilanteen turvalliseksi, hankkii oikean
avun ja jättää hyvän luovutuskirjauksen, hän on hoitanut työnsä hyvin.

## Alustavat pelihinnat

| Ammattilainen / työ | Hinta | Kesto |
| --- | --- | --- |
| Sähköasentaja | 180–350 € | 1–3 h |
| LVI-asentaja | 150–300 € | 1–3 h |
| Automaatioasentaja | 200–400 € | 2–4 h |
| Suurempi korjaustyö | 400–1000 € | 3–8 h |

- Hinta ja kesto riippuvat työn laajuudesta.
- Kiireellinen yöaikainen hälytys voi maksaa enemmän.
- Ammattilainen maksetaan huoltobudjetista.

## Kolme eri asiaa

| Toimenpide | Kustannus |
| --- | --- |
| Pelaajan tekemä selvitys | Ei maksa rahaa. |
| Pelaajan tekemä sallittu huoltotyö | Voi kuluttaa varaosia ja aikaa. |
| Ammattilaisen tilaaminen | Maksaa rahaa ja vie aikaa. |

## Saapuminen

Ammattilaisen saapumista ei tarvitse odottaa reaaliajassa. Pelaaja voi
jatkaa muiden tehtävien hoitamista. Peli ilmoittaa, kun asentaja on
käynyt tai työ valmistunut.

## Vianrajaus pienentää kustannusta

Ammattilaisen tilaaminen ei ole aina oikea ratkaisu.

- Jos pelaaja tilaa asentajan ilman kunnollista vianrajausta, asentaja
  voi joutua tekemään ensin selvitystyötä. Se maksaa enemmän.
- Jos pelaaja on tutkinut vian hyvin ja kirjannut havainnot, asentaja
  voi tulla suoraan tekemään tarvittavan työn.

Tällä palkitaan teknistä ajattelua eikä pelkästään rahankäyttöä.

## Ratkaisut (0.8.0)

Avoimet kysymykset ratkaistiin versiossa 0.8.0. Luvut ovat
pelitasapainotusta.

- **Hinta ilman vianrajausta:** +50 € selvityslisä perushinnan
  päälle. Tarkka luovutuskirjaus (tai korjatun patterin lyhyt
  kirjaus) ennen tilausta pitää perushinnan.
- **Saapuminen yöllä:** asentaja saapuu noin 60 min kuluttua
  tilauksesta. Työn kesto on tehtäväkohtainen (60–150 min).
  Pelaajan ei tarvitse odottaa; peli ilmoittaa valmistumisesta.
- **Peruutus:** tilauksen voi perua ennen asentajan saapumista (C),
  jolloin maksu palautetaan kokonaan. Saapumisen jälkeen peruutus
  ei ole mahdollinen.
- **Huoltobudjetti:** 600 € vuorolle. Hinta maksetaan tilattaessa.

| Tehtävä | Ammattilainen | Perushinta | Tyo | Selvityslisalla |
| --- | --- | --- | --- | --- |
| Patteri (asunto 12) | LVI-asentaja | 150 € | 60 min | 200 € |
| Verkon paine (asunto 7) | LVI-asentaja | 190 € | 120 min | 240 € |
| Pumppu (asunto 9) | LVI-asentaja | 250 € | 150 min | 300 € |

Asentajan työ korjaa vian: patteriventtiili avataan, paine
palautetaan (paine lisätään ja vuoto etsitään) tai pumppu korjataan
(kolina loppuu eikä pumppu enää pysähdy). Tehtävän tila on TILATTU
tai HOIDETTU. Vuoron yhteenveto kertoo ammattilaiskulut ja jäljellä
olevan budjetin.

## Avoimet kysymykset (ammattilaiset)

- Tarkat hinnat ja kestot ovat pelitasapainotusta ja voivat
  tarkentua.
- Tarvitaanko muita ammattilaistyyppejä (sähkö-, automaatioasentaja)
  ja uusia vikoja, joihin niitä tarvitaan?

## Muutosloki

- 2026-12-22: Ammattilaisten hinnat, kestot, saapumisen periaate ja
  vianrajauksen vaikutus kirjattu.
- 2026-12-23: Versiossa 0.8.0 toteutettu ammattilaisen tilaaminen:
  huoltokirjan tehtävälistasta T, tilausnäkymä, huoltobudjetti
  600 €, +50 € selvityslisä ilman vianrajausta, saapuminen 60 min,
  peruutus ennen saapumista, työ taustalla ja ilmoitus
  valmistumisesta. Avoimet kysymykset hinnasta, saapumisesta ja
  peruutuksesta ratkaistu.
