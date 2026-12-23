# Anturiviat ja mittausten ristiintarkistus – suunnitelma

Tila: toteutettu 2026-12-23 (versio 0.12.0, vaihe 1). Käyttäjä
hyväksyi suunnitelman sellaisenaan 2026-12-23.

Lähtökohta: [Jatkokehitys](jatkokehitys.md) kohta 3. Pelissä erotetaan
kolme kerrosta: todellinen tila, järjestelmän ilmoittama tila ja pelaajan
havainnot. Versiossa 0.11.0 lämpömittari tuli ensimmäiseksi omaksi
mittausvälineeksi.

## Nykytilanne koodissa

| Kerros | Mistä luetaan | Näkyy pelissä |
| --- | --- | --- |
| Todellinen tila | `heating_*` (heating.c) | analogiset kiekkomittarit mittarinäkymässä, kosketusmittari, pumppu, patteri, energia- ja virtauslaskuri |
| Anturakerros | `heating_auto_*` (heating.c) | rakennusautomaation näyttö mittarinäkymän keskiosassa |
| Pelaajan havainnot | `world_measure_*` (world.c) | LAMPOMITTARI: patterin ja pumpun rungon pintalämpötila |

Nyt anturalukemat ovat aina todellisia, eikä säätöventtiili reagoi
mitattuun menoveden lämpötilaan: venttiilin asento lasketaan suoraan
säätökäyrästä. Siksi pelkkä anturalukeman muuttaminen ei vaikuttaisi
järjestelmään. Jotta anturivika on pelimekaniikka eikä pelkkä väärä
numero, automaation pitää ohjata venttiiliä mitatun arvon perusteella.

## Periaatteet

- Peli ei huijaa sattumanvaraisesti. Jokainen väärä lukema on
  selitettävissä, ja ristiriita on havaittavissa riippumattomalla
  mittauksella.
- Anturivika muuttaa vain antura- ja automaatiokerrosta. Todellinen
  tila muuttuu vain, jos automaatio toimii väärän tiedon varassa
  (esimerkiksi sulkee venttiilin).
- Analogiset mittarit ja kosketusmittari näyttävät edelleen todellista
  tilaa.
- Anturivian korjaa ammattilainen (pelaaja ei vaihda anturia itse), tai
  asia kirjataan seuraavalle vuorolle.

## Vaihe 1: menoveden lämpötila-anturin vika (0.12.0)

### Uusi vika ja tehtävä 4

- Uusi vika on voimassa vuoron alusta: menoveden lämpötila-anturi on
  viallinen ja jäänyt näyttämään 45 °C. Todellinen menovesi on toinen.
- Automaatio luottaa anturiin. Kun mitattu menovesi (45 °C) on
  tavoitetta (42 °C) suurempi, automaatio sulkee säätöventtiilin (0 %).
  Vesi ei kierrä lämmitysverkossa ja talo jäähtyy.
- Uusi puhelinilmoitus tulee kello 23:00 asunnosta 5:
  "KAIKKI PATTERIT OVAT KYLMIA." / "NE OLIVAT LAMPIMIA VIELA
  ALKUILLASTA." Kiireellisyysluokka on KIIREELLINEN (asukkaan arvio).
  Tehtävän nimi on "4. PATTERIT OVAT KYLMIA (ASUNTO 5)".
- Vian voi havaita jo ennen ilmoitusta käymällä lämmönjakohuoneessa.

### Mitä pelaaja näkee (ristiriita)

| Kohde | Näyttää | Lukema esimerkkitilanteessa |
| --- | --- | --- |
| Analoginen menoveden lämpömittari | todellinen | 22 C |
| Analoginen paluuveden lämpömittari | todellinen | 22 C |
| Analoginen painemittari | todellinen | 0.7 bar (alaraja 1.0) |
| Lämpöenergiamittari | todellinen | 0 kW, 0.0 m3/h |
| Automaation näyttö MENOVESI | anturi (viallinen) | 45 C |
| Automaation näyttö TAVOITE | säätökäyrä | 42 C |
| Automaation näyttö PALUUVESI, PAINE | anturit | 22 C, 0.7 bar, PAINEHALYTYS |
| Automaation näyttö VENTTIILI | logiikka | 0 % |
| Kosketusmittari putkesta (L mittarinäkymässä) | todellinen | MENOVESI 22 C, PALUUVESI 22 C |
| Patteri (asunto 12) ja pumpun runko | todellinen | 22 C |

- Ristiriita: automaatio näyttää menovedeksi 45 °C (yli tavoitteen),
  mutta putken mittari ja kosketusmittari näyttävät 22 °C. Paluuvesi on
  22 °C ja venttiili 0 %. Päätelmä: automaatio on sulkenut venttiilin
  väärän menoveden lukeman takia. Vika on lämpötila-anturissa, ei
  putkessa eikä venttiilissä.
- Huomio: painehälytys on edelleen voimassa erikseen (verkossa on
  matala paine). Sen korjaa oma tehtävä 2.

### Simulaatio (heating.c / heating.h)

- Uusi kytkin `heating_set_supply_sensor_fault(int on)`; `heating_init`
  nollaa sen.
- Anturalukema: kun vika on, `heating_auto_supply_temp()` palauttaa 45
  (anturi jumissa); muuten todellisen menoveden. Muut anturat lukevat
  todellista tilaa kuten ennen.
- Automaation säätö: venttiilin perusasento on 9 % (terve tilanne).
  Automaatio säätää venttiiliä mitatun menoveden ja tavoitteen
  erotuksen mukaan:
  `asento = 9 + 3 * (tavoite - mitattu menovesi)`, rajattu 0–100 %.
  - Terve tilanne: mitattu 42 = tavoite 42 -> 9 % (ennallaan).
  - Matala paine, terve anturi: mitattu 34, tavoite 42 -> venttiili
    33 %. Lämmönsiirtoa rajoittaa paine (60 %), joten menovesi on
    edelleen 34 °C.
  - Anturivika: mitattu 45, tavoite 42 -> venttiili 0 %.
- Venttiilin vaikutus lämmönsiirtoon: lämmönsiirron yläraja on 0
  (pumppu seisoo tai venttiili jumissa), 60 (matala paine) tai 100
  (terve). Venttiilin avaama osuus: 9 % antaa täyden osuuden, ja sitä
  pienempi avaus pienentää lämmönsiirtoa suoraan. Automaation laskenta
  tehdään kahdessa vaiheessa kokonaisluvuilla: ensin perusasento ja
  todellinen tila, sitten mitattu menovesi ja lopullinen venttiilin
  asento sekä todellinen tila uudelleen.
- Terveen tilan lukemat pysyvät ennallaan: meno 42 °C, paluu 38 °C,
  paine 1.4 bar, teho 50 kW, virtaus 1.1 m3/h, venttiili 9 %.
- Kun anturivika poistetaan (asentaja vaihtaa anturin), automaatio näkee
  todellisen menoveden ja venttiili palaa normaaliksi. Verkko lämpenee
  (matalalla paineella 34 °C, terveellä paineella 42 °C).

### Tehtävä 4 ja ammattilainen (shift.c / shift.h)

- `SHIFT_TASK_COUNT` = 4. Tehtävä 4 on indeksi 3.
- Ilmoitus kello 23:00 (60 min vuoron alusta). Muut ilmoitukset
  ennallaan: 22:00, 22:10 ja 22:30.
- Pelaaja ei voi korjata anturivikaa itse. Tehtävä hoidetaan
  kirjauksella ja/tai tilaamalla ammattilainen, kuten painetehtävä.
- Kirjaukset:
  - LYHYT KIRJAUS (1 min): "MENOVEDEN LAMPOTILA-ANTURI NAYTTAA
    VIRHEELLISESTI." (ei kelpaa vianrajaukseksi)
  - TARKKA LUOVUTUSKIRJAUS (3 min): "AUTOMAATIO NAYTTAA MENOVETTA 45 C,
    MITTARI 22 C. ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA."
    (kelpaa; teksti lyhennettiin, jotta se mahtuu huoltokirjaan
    yhdelle riville)
- Ammattilainen: AUTOMAATIOASENTAJA. Perushinta 160 EUR, työ 60 min,
  saapuu 60 min kuluttua kuten muutkin. Ilman tarkkaa kirjausta
  +50 EUR selvityslisä.
- Valmistuminen: `heating_set_supply_sensor_fault(0)`. Ilmoitus:
  "MENOVEDEN LAMPOTILA-ANTURI VAIHDETTU." / "SAATO TOIMII JALLEEN."
  Tehtävän tila on silloin HOIDETTU.
- Huoltobudjetti: 750 EUR (nykyinen 600 EUR). Perushinnat yhteensä
  150 + 190 + 250 + 160 = 750 EUR: kaikki neljä tehtävää voi tilata,
  jos kirjaukset ovat kunnossa. Yksikin puutteellinen kirjaus nostaa
  hintaa 50 EUR, jolloin kaikkiin ei riitä rahaa. Budjetin nosto
  odottaa käyttäjän hyväksyntää.
- Yhteenveto: uusi huomio, jos anturivika on voimassa: "MENOVEDEN
  LAMPOTILA-ANTURI NAYTTAA VIRHEELLISESTI." Arvio laskee neljä
  tehtävää kuten ennenkin kolmea.
- Tehtävälistan (M), huoltokirjan (K) ja yhteenvedon asettelu
  sovitetaan neljälle tehtävälle (rivit tiiviimmiksi tai paneelit
  korkeammiksi). Tarkistetaan kuvista.

### Ristiintarkistus: kosketusmittari mittarinäkymässä

- Kun LAMPOMITTARI on inventaariossa, mittarinäkymän alareunassa näkyy
  vihje "L = MITTAA KOSKETUSMITTARILLA".
- L mittaa lämmitysverkon meno- ja paluuputken pintalämpötilan
  todellisesta tilasta (`heating_supply_temp`, `heating_return_temp`)
  ja näyttää tuloksen näkymässä: "MITTAUS: MENOVESI 22 C PALUUVESI
  22 C". Mittaus on ilmainen eikä vie aikaa.
- Ilman lämpömittaria L ei tee mitään. Enter ja Esc sulkevat näkymän
  kuten ennen.
- Uusi funktio `world_measure_pipes()` (world.c/world.h): vaatii
  lämpömittarin ja palauttaa tyhjän merkkijonon ilman sitä. Tulokselle
  oma puskuri.

### Testit ja kuvat

- `HUOLTO.EXE test`:
  - terve tila ennallaan (42/38/1.4/50/1.1, venttiili 9 %);
  - matala paine + terve anturi: venttiili 33 %, meno 34, paluu 32,
    teho 30 kW (muut arvot ennallaan);
  - anturivika: `heating_auto_supply_temp()` 45, todellinen meno 22,
    paluu 22, venttiili 0, teho 0, virtaus 0; vika pois -> arvot
    palaavat;
  - vuoron alku: 4 tehtävää ja anturivika voimassa; ilmoitus 4 saapuu
    klo 23:00; kirjausten hyvyys; ammattilaisen hinta 160/210 EUR;
    tilaus ja valmistuminen (anturivika poistuu, tila HOIDETTU);
    budjetti 750 EUR; huomiot; putkien kosketusmittaus.
  - Vanhat testit päivitetään niiltä osin kuin vuoron alkutilanne
    muuttuu (esim. pumpun pysähdystesti tarkistaa myös automaation
    menoveden).
- `HUOLTO.EXE shots`: 20 -> 24 kuvaa. Uudet: SHOT21 mittarinäkymä
  anturivian aikana, SHOT22 mittarinäkymä kosketusmittauksen tulos,
  SHOT23 puhelinilmoitus tehtävästä 4, SHOT24 huoltokirja tai
  yhteenveto neljällä tehtävällä. SHOTS OK.
- Tarkistettavat kuvat: SHOT21 (automaatio 45 C vs mittari 22 C,
  venttiili 0 %), SHOT22 (mittaustulos), SHOT23, SHOT24 sekä
  tehtävälista (M) neljällä rivillä.
- L-näppäimen toiminta mittarinäkymässä ja pelaaminen oikeassa
  pelisilmukassa pitää kokeilla pelaamalla.

### Tiedostot, joihin tulee muutoksia

- `heating.c` / `heating.h`: anturivika, venttiilin säätö mitatusta
  menovedestä, lämmönsiirron riippuvuus venttiilistä, asetustoiminto.
- `shift.c` / `shift.h`: neljäs tehtävä, ilmoitus, tekstit,
  ammattilainen, budjetti, huomiot.
- `shift_view.c`: neljän tehtävän asettelu.
- `world.c` / `world.h`: putkien kosketusmittaus.
- `meter_view.c`: L-käsittely ja tulosrivi.
- `main.c`: tehtävälistan asettelu, testit, kuvat, GAME_VERSION 0.12.0.
- `README.TXT`, `VERSIOHISTORIA.TXT`, `PROJEKTI.md`,
  `muistiot/tekniikka.md`, `muistiot/jatkokehitys.md`,
  `SEURAAVA_AGENTTI.md`.

## Vaihe 2 (myöhemmin, 0.13.x): paine- ja paluuvesianturin viat

Alustavia ideoita, tarkennetaan omana suunnitelmanaan:

- Analoginen painemittari jumissa (näyttää 1.4 bar) tai automaation
  paineanturi viallinen (näyttää 1.4 bar ja "EI HALYTYKSIA", vaikka
  todellinen paine on 0.7 bar). Ristiintarkistus: toinen painelukema,
  kosketusmittari (pumpun runko ja patteri viileämpiä) ja menoveden
  lämpömittari.
- Paluuveden lämpötila-anturi näyttää väärin -> automaatio säätää
  venttiiliä väärään suuntaan; ristiriita paluuveden analogisen
  mittarin kanssa.
- Paine-eroanturin tai sen letkun vika (esimerkiksi ilmanvaihtokoneen
  suodatinhälytys) vaatii uuden kohteen tai laitteen; arvioidaan
  erikseen.
- Päätetään erikseen, muutetaanko nykyistä painetehtävää (2) vai
  lisätäänkö uusi vika.

## Vaihe 3 (myöhemmin): johdotus- ja monimutkaisemmat viat

- Johdotuskatkos tai oikosulku: anturi antaa ääriarvon tai
  virheilmoituksen (esimerkiksi "ANTURIVIKA"), ja automaatio voi mennä
  käsiohjaukselle.
- Säätöautomatiikan monimutkaisemmat viat, anturin kalibrointi
  (offset) ja usean vian yhdistelmät.
- Nämä vaativat enemmän tilaa näytöltä ja uusia toimintoja;
  suunnitellaan myöhemmin.

## Päätökset (käyttäjä vahvisti 2026-12-23)

1. Uusi 4. tehtävä hyväksyttiin (ilmoitus klo 23:00, asunto 5).
2. Huoltobudjetti nostettiin 600 EUR -> 750 EUR.
3. AUTOMAATIOASENTAJA, 160 EUR ja 60 min hyväksyttiin.
4. Mittarinäkymässä saa mitata meno- ja paluuputken kosketusmittarilla
   L:llä.
5. Anturin lukema 45 C ja venttiilin sulkeutuminen hyväksyttiin.

## Toteutus ja testaus (0.12.0)

- Toteutettu suunnitelman mukaan: heating.c/heating.h, shift.c/shift.h,
  shift_view.c, world.c/world.h, meter_view.c/meter_view.h, main.c.
- Kirjauksen teksti on lyhennetty muotoon "AUTOMAATIO NAYTTAA
  MENOVETTA 45 C, MITTARI 22 C. ANTURI VIALLINEN. TILAA
  AUTOMAATIOASENTAJA." (mahtuu yhdelle riville).
- Inventaariopaneeliin lisättiin rivi "L = MITTAA MYOS
  MITTARINAKYMASSA."
- Testattu: Open Watcom -käännös 13 moduulia, 0 varoitusta ja
  0 virhettä. DOSBox-Staging: TEST OK (uusi rivi "TEST sensor=1
  pipes=1 task4=1") ja SHOTS OK (24 kuvaa). Tarkistetut kuvat:
  SHOT21 (automaatio 45 C vs mittari 22 C, venttiili 0 %), SHOT22
  (mittaustulos), SHOT23 (ilmoitus tehtävästä 4), SHOT24
  (huoltokirja neljällä tehtävällä), SHOT15 (tehtävälista), SHOT12 ja
  SHOT18 (yhteenveto), SHOT3 (inventaario), SHOT7 ja SHOT8
  (mittarinäkymä).
- Testaamatta: L-näppäin mittarinäkymän oikeassa pelisilmukassa ja
  koko pelin pelaaminen (liikkuminen, paneelit, kirjaus, tilaus).
  Ne pitää kokeilla pelaamalla.

## Muutosloki

- 2026-12-23: Suunnitelma kirjoitettu kehityssuunnan 3 pohjalta.
  Vaihe 1 (0.12.0) valmis toteutettavaksi käyttäjän vahvistuksen
  jälkeen. Odottaa vastauksia avoimiin kysymyksiin.
- 2026-12-23: Käyttäjä hyväksyi suunnitelman sellaisenaan. Versio
  0.12.0 toteutettu ja testattu (TEST OK, SHOTS OK, 24 kuvaa).
