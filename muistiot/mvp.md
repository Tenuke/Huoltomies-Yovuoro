# Ensimmäinen peliversio (MVP) – Huoltomies – Yövuoro

Tila: päätetty (2026-12-22).

## Periaate

Koko peliä ei yritetä toteuttaa kerralla. Ensimmäinen versio on pieni ja
pelattava.

## Tavoitteet

- Yksi rakennus.
- Yksi yövuoro, noin 10–15 minuuttia peliaikaa.
- Yksi pelattava hahmo.
- Liikkuminen ja törmäystarkistukset.
- Muutama huone ja käytävä.
- Yksi tekninen tila.
- Kolme erilaista vikatilannetta.
- Yksinkertainen tehtävälista.
- Yksinkertainen inventaario.
- Yksi toimiva tekninen käyttöliittymä.
- Vuoron lopussa yhteenveto.

## Ensimmäiset vikatilanteet

1. Yksittäinen patteri ei lämpene.
2. Lämmitysjärjestelmän paine on laskenut.
3. Kiertovesipumppu pitää poikkeavaa ääntä.

## Muutokset

- Vaiheittainen kehitysjärjestys on tiedostossa
  [Tekniikka](tekniikka.md).
- Äänet tulevat mukaan vasta, kun grafiikka, liikkuminen ja
  perusrakenne toimivat.

## Muutosloki

- 2026-12-22: Ensimmäisen peliversion tavoitteet ja kolme ensimmäistä
  vikatilannetta kirjattu.
- 2026-12-23: Versio 0.6.0 (vaihe 5): kolme vikaa, ajan kuluminen,
  huoltokirja ja vuoron yhteenveto ovat mukana. Yksi yövuoro kestää
  noin 8 minuuttia (kello 22:00–06:00).
- 2026-12-23: Versio 0.7.0 (vaihe 6): vikailmoitukset puhelimitse ja
  kiireellisyysluokat. Tehtävät syntyvät asukkaiden ilmoituksista.
- 2026-12-23: Versio 0.8.0 (vaihe 7): ammattilaisen tilaaminen ja
  huoltobudjetti. Pelaaja voi tilata LVI-asentajan tehtävälle,
  rajata vian kirjauksella hinnan pitämiseksi tai perua tilauksen
  ennen asentajan saapumista.
- 2026-12-23: Versio 0.9.0 (vaihe 8): useampi huone ja käytävä
  (lämmönjakohuone, käytävä ja asunto 12) sekä ovet ja siirtyminen
  huoneiden välillä. Tavoitelistasta useampi huone ja käytävä sekä
  yksi tekninen tila on nyt toteutettu. Äänet tulevat myöhemmin.
- 2026-12-23: Versio 0.10.0 (vaihe 9): AdLib/OPL2-äänet
  (askeleet, oven ääni, pumpun hurina ja kolina,
  puhelinilmoituksen hälytys ja asentajan valmistumisen kilahdus).
  Taustamusiikkia ei ole.
- 2026-12-23: Versio 0.10.1: äänten voimakkuutta nostettiin
  (OPL2-TL-arvot pienemmiksi) pelaajapalautteen mukaan.
- 2026-12-23: Versio 0.11.0: pienet viimeistelyt. Huoneen nimi näkyy
  peliruudun yläreunassa, ja työkalukärryn lämpömittarilla voi mitata
  patterin ja pumpun pintalämpötilan esineen paneelista (L).
- 2026-12-23: Versio 0.12.0: anturiviat ja mittausten
  ristiintarkistus. Menoveden lämpötila-anturin vika, automaation
  säätö mitatusta menovedestä, neljäs tehtävä (AUTOMAATIOASENTAJA),
  huoltobudjetti 750 EUR ja kosketusmittaus mittarinäkymässä.
- 2026-12-23: Versio 0.13.0: lisää anturivikoja. Ulkolämpötila-anturi
  jumissa +10 °C:ssa (säätökäyrä laskee tavoitteen 30 °C:een,
  patterit haaleita) ja käyttöveden lämpötila-anturi jumissa 58
  °C:ssa (todellinen käyttövesi 22 °C). Tehtävät 5 ja 6
  (AUTOMAATIOASENTAJA 140 € / 60 min ja 110 € / 45 min),
  huoltobudjetti 1000 EUR ja kuuden tehtävän asettelut.
- 2026-12-23: Versio 0.14.0: testinopeutus. Shift + nuoli liikuttaa
  hahmoa 4x nopeammin ja F kytkee 8x nopean ajan (HUD-merkintä ja
  valikon ohjeet). Kuvia 30.
