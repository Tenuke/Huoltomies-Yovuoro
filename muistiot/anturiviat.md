# Anturiviat ja mittausten ristiintarkistus – suunnitelma

Tila: vaihe 1 toteutettu 2026-12-23 (versio 0.12.0), vaihe 2
toteutettu 2026-12-23 (versio 0.13.0) ja vaihe 3 toteutettu
2026-12-24 (versio 0.22.0). Käyttäjä hyväksyi vaiheen 1
suunnitelman sellaisenaan ja pyysi 2026-12-23 suunnittelemaan ja
toteuttamaan lisää vikoja (vaihe 2). Vaihe 2 yhdistettiin
`main`-haaraan 2026-12-23 (merge-commit ace2a77, PR #5 suljettu).
Käyttäjä valitsi 2026-12-24 vaiheen 3 ja karttanäkymän
prioriteettilistan kohdista 2 ja 3.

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

## Vaihe 2: ulkolämpötila- ja käyttövesianturin viat (0.13.0)

### Uudet viat ja tehtävät 5 ja 6

- Ulkolämpötila-anturin vika (indeksi 4): anturi on jumissa +10
  °C:ssa (OUTDOOR_SENSOR_STUCK). Todellinen ulkolämpötila on -5 °C.
  Automaatio valitsee säätökäyrän mitatusta ulkolämpötilasta:
  tavoite = 22 + (20 - mitattu ulkolämpötila) * 4 / 5, joten tavoite
  on 30 °C (terveellä anturilla 42 °C). Patterit jäävät haaleiksi.
- Puhelinilmoitus kello 23:30 asunnosta 8 (90 min vuoron alusta):
  "ULKONA ON KOVA PAKKANEN." / "PATTERIT OVAT VAIN HAALEITA."
  Kiireellisyys KIIREELLINEN. Tehtävän nimi "5. PATTERIT OVAT
  HAALEITA (ASUNTO 8)".
- Käyttöveden lämpötila-anturin vika (indeksi 5): anturi on jumissa
  tavoitearvossa 58 °C:ssa. Automaatio luulee käyttöveden olevan
  lämmintä eikä lämmitä sitä, joten todellinen käyttövesi on 22 °C.
  heating_dhw_temp() = 22, heating_auto_dhw_temp() = 58.
- Puhelinilmoitus kello 00:00 asunnosta 3 (120 min vuoron alusta):
  "SUIHKUSSA TULEE VAIN KYLMAA VETTA." / "LAMMINVETTA EI TULE
  OLLENKAAN." Kiireellisyys VALITON. Tehtävän nimi "6. LAMMIN VESI
  ON KYLMAA (ASUNTO 3)".
- Kumpaakaan vikaa ei voi korjata itse: kirjaus ja/tai
  AUTOMAATIOASENTAJA.

### Mitä pelaaja näkee

| Kohde | Ulkoanturivika | Käyttövesianturivika |
| --- | --- | --- |
| Automaation ULKOLAMPO | 10 C (väärä) | -5 C |
| Automaation TAVOITE | 30 C (väärä, säätökäyrä) | 42 C |
| Todellinen meno/paluu | 30 C / 26 C | 42 C / 38 C |
| Automaation VENTTIILI | 15 % | 9 % |
| Patterin pinta (asunto 12) | 28 C | 40 C |
| Automaation KAYTTOVESI LAMPOTILA | 58 C | 58 C (väärä) |
| Käyttöveden kiekkomittari | 58 C | 22 C (todellinen) |

- Ulkoanturivian huomaa vertaamalla automaation ULKOLAMPO 10 C ja
  TAVOITE 30 C -lukemia ulkona olevaan pakkaseen (-5 C) ja
  analogisiin mittareihin (meno 30 C, paluu 26 C). Matala paine
  pahentaa tilannetta: meno 26 C, paluu 24 C, venttiili 24 %, teho
  30 kW.
- Käyttövesianturivian huomaa ristiriidasta mittarinäkymässä:
  KAYTTOVESI-laatikon LAMPOTILA-rivi (automaation anturalukema)
  näyttää 58 C, mutta kiekkomittari näyttää todellista 22 C:tä.
- Huomautus: menoanturivika ja ulkoanturivika voivat olla yhtä aikaa
  voimassa (vuoron alussa): tavoite on silloin 30 C, automaatio
  näyttää menovedeksi 45 C ja venttiili on 0 % (meno 22 C).
  Kosketusmittarilla putket ovat 22 C.
- Käyttövesianturin vika ei muuta lämmitysverkon tilaa.

### Simulaatio ja tehtävät

- heating_set_outdoor_sensor_fault(int on) /
  heating_outdoor_sensor_fault(); heating_set_dhw_sensor_fault /
  heating_dhw_sensor_fault(); heating_auto_dhw_temp(); heating_init
  nollaa molemmat viat.
- heating_update laskee auto_outdoor_temp-arvon ennen säätökäyrää ja
  käyttää sitä tavoitteen laskentaan. dhw_temp asetetaan ennen
  update_true_state-kutsuja: dhw_temp = dhw_sensor_fault ?
  ROOM_TEMP : dhw_target_temp.
- SHIFT_TASK_COUNT = 6, budjetti 1000 EUR. Ilmoitusajat {0, 10, 30,
  60, 90, 120} min, kiireellisyydet {NORMAALI, NORMAALI, VALITON,
  KIIREELLINEN, KIIREELLINEN, VALITON}, perushinnat {150, 190, 250,
  160, 140, 110} = 1000 EUR, työajat {60, 120, 150, 60, 60, 45} min.
- Tehtävä 5: AUTOMAATIOASENTAJA 140 EUR / 60 min. Lyhyt kirjaus:
  "ULKOLAMPOTILA-ANTURI NAYTTAA +10 C." (ei kelpaa). Tarkka:
  "ULKOLAMPO +10 C, PATTERIT HAALEITA. ULKOLAMPOTILA-ANTURI
  VIALLINEN. TILAA AUTOMAATIOASENTAJA." (kelpaa). Valmistuminen:
  heating_set_outdoor_sensor_fault(0). Tapahtuma:
  "ULKOLAMPOTILA-ANTURI VAIHDETTU." / "SAATOKAYRA TOIMII
  JALLEEN."
- Tehtävä 6: AUTOMAATIOASENTAJA 110 EUR / 45 min. Lyhyt kirjaus:
  "LAMMIN KAYTTOVESI ON KYLMAA." (ei kelpaa). Tarkka: "KAYTTOVESI
  22 C, AUTOMAATIO 58 C. ANTURI VIALLINEN. TILAA
  AUTOMAATIOASENTAJA." (kelpaa). Valmistuminen:
  heating_set_dhw_sensor_fault(0). Tapahtuma: "KAYTTOVEDEN
  LAMPOTILA-ANTURI VAIHDETTU." / "LAMMINVESI LAMPENEE."
- Huomiot: "ULKOLAMPOTILA-ANTURI NAYTTAA VIRHEELLISESTI." ja
  "KAYTTOVEDEN LAMPOTILA-ANTURI NAYTTAA VIRHEELLISESTI."
- Vuoron alussa kuusi vikaa: patteriventtiili kiinni, paine 7,
  pumpun kolina, menoanturi 45, ulkoanturi 10, käyttövesianturi 58.

### Asettelut ja kuvat

- Tehtävälista (M): paneeli (16, 12, 608, 400), rivit
  y = 52 + i*55 (otsikko skaala 2, tila y+19, asukkaan kuvaus y+31),
  "AVOIMIA TYO" y = 372, vihje y = 392.
- Huoltokirja: rivit y = 80 + i*52 (tila y+18, kirjaus y+29,
  tilausrivi y+40).
- Yhteenveto: TEHTAVAT-paneeli (16, 42, 608, 222), rivit
  y = 82 + i*28 (tila y+16); HUOMIOT-paneeli (16, 268, 608, 166),
  huomiot y = 308 + i*10, enintään 12; arvio y = 438,
  "ENTER = LOPETA VUORO" y = 460.
- Uudet kuvat: SHOT25 (mittarinäkymä ulkoanturivian aikana), SHOT26
  (mittarinäkymä käyttövesianturivian aikana), SHOT27
  (puhelinilmoitus tehtävästä 5), SHOT28 (huoltokirja kuudella
  tehtävällä). SHOT15 päivitettiin: kaikki kuusi ilmoitusta ovat
  saapuneet. Kuvia yhteensä 28.

### Testaus (0.13.0)

- Open Watcom: 13 moduulia, 0 varoitusta ja 0 virhettä.
- HUOLTO.EXE test: TEST OK. Uusi rivi "TEST sensors2=1 task56=1".
  Testit kattavat: ulkoanturivika yksin (auto 10 C, tavoite 30 C,
  meno 30 C, paluu 26 C, venttiili 15 %, teho 50 kW, virtaus 1.1
  m3/h, patteri 28 C, putket 30/26 C), ulkoanturivika + matala paine
  (meno 26, paluu 24, venttiili 24 %, teho 30 kW, virtaus 0.6 m3/h),
  ulkoanturivika + menoanturivika (auto 45, meno 22, venttiili 0 %),
  käyttövesianturivika (todellinen 22, auto 58), tehtävien 5 ja 6
  ilmoitukset (23:30 ja 00:00), kirjaustekstit, hinnat (140/190 ja
  110/160 EUR), tilaus ja valmistuminen, huomiot, budjetti 1000 EUR
  ja kuuden tehtävän tilaaminen perushinnoilla
  (150+190+250+160+140+110 = 1000 EUR). Vanhat testit päivitettiin
  kuudelle tehtävälle ja budjetille 1000 EUR.
- HUOLTO.EXE shots: SHOTS OK, 28 kuvaa. Tarkistetut kuvat: SHOT2,
  SHOT10, SHOT12, SHOT15, SHOT18, SHOT24 ja SHOT25–SHOT28.
- Pelimoodi käynnistyi DOSBox-Stagingissa 8 s ilman kaatumista.
- Testaamatta: L-näppäin mittarinäkymän oikeassa pelisilmukassa ja
  koko pelin pelaaminen (liikkuminen, paneelit, kirjaus, tilaus).
  Ne pitää kokeilla pelaamalla.

## Vaihe 3 (myöhemmin): paine- ja paluuvesianturin viat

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

## Vaihe 4 (myöhemmin): johdotus- ja monimutkaisemmat viat

- Johdotuskatkos tai oikosulku: anturi antaa ääriarvon tai
  virheilmoituksen (esimerkiksi "ANTURIVIKA"), ja automaatio voi mennä
  käsiohjaukselle.
- Säätöautomatiikan monimutkaisemmat viat, anturin kalibrointi
  (offset) ja usean vian yhdistelmät.
- Nämä vaativat enemmän tilaa näytöltä ja uusia toimintoja;
  suunnitellaan myöhemmin.

## Päätökset (2026-12-23)

1. Uusi 4. tehtävä hyväksyttiin (ilmoitus klo 23:00, asunto 5).
2. Huoltobudjetti nostettiin 600 EUR -> 750 EUR.
3. AUTOMAATIOASENTAJA, 160 EUR ja 60 min hyväksyttiin.
4. Mittarinäkymässä saa mitata meno- ja paluuputken kosketusmittarilla
   L:llä.
5. Anturin lukema 45 C ja venttiilin sulkeutuminen hyväksyttiin.
6. Vaihe 2 päätettiin agentin toimesta käyttäjän pyynnöstä
   "suunnittele ja toteuta lisää vikoja": ulkoanturi jumissa +10 C,
   käyttövesianturi jumissa 58 C, tehtävät 5 ja 6 (ilmoitukset 23:30
   ja 00:00), AUTOMAATIOASENTAJA 140 EUR / 60 min ja 110 EUR /
   45 min, budjetti 1000 EUR, kuuden tehtävän asettelut ja enintään
   12 huomiota yhteenvedossa. Paineanturin ja paluuvesianturin viat
   jäivät ideoiksi; paineanturivialle ei ole hyvää asukasilmoitusta.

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

## Vaihe 3 (0.22.0): paluuveden johdinvika, piilotettu matala paine
## ja IV:n paine-eroanturi

Vaihe 3 toteutettiin 2026-12-24 yhdessä yön 6 ja karttanäkymän kanssa
(versio 0.22.0). Kolme uutta vikatyyppiä ovat yön 6 mallipohjassa
`28 29 30 0 10 23 27`:

- **28 Paluuveden anturin johdinvika** (`return_sensor_mode` 3):
automaatio lukee paluuvedeksi 0 C ja nostaa menoveden tavoitteen
80 C:een (todellinen meno 80 C, paluu 76 C, venttiili 9 %, teho
50 kW). Yleismittari kertoo `PALUUANTURIN PIIRI AUKI. JOHDINVIKA.`
Huomio: `PALUUVEDEN ANTURIN JOHDINVIKA: AUTOMAATIO NAYTTAA 0 C.`
Tehtävä: PATTERIT HEHKUVAT (ASUNTO 8), AUTOMAATIOASENTAJA
150 EUR / 60 min.
- **29 IV:n paine-eroanturi viallinen** (`iv pressure_sensor_fault`):
suodatin on puhdas ja letku kiinni, todellinen paine-ero 80 Pa,
automaatio näyttää 240 Pa ja hälyttää. Paneeli: `KONE KAYNNISSA.
AUTOMAATIO HALYTTAA.` / `PAINE-ERO 240 PA. SUODATIN PUHDAS,
LETKU KIINNI.` Yleismittari: `PAINE-EROANTURI VIALLINEN.`
Tehtävä: ILMA TUNTUU TUKEVALTA (ASUNTO 9), LVI-ASENTAJA
140 EUR / 45 min.
- **30 Paineanturi piilottaa matalan paineen** (`pressure_sensor_mode`
2): todellinen paine 0.7 bar, automaatio näyttää 1.4 bar eikä hälytä.
Todellinen meno 34 C, paluu 32 C, venttiili 33 %, teho 30 kW ja
virtaus 0.6 m3/h (sama 60 %:n lämmönsiirto kuin vikatyyppissä 1).
Yleismittari: `PAINEANTURI VIALLINEN.` Huomio: `PAINEANTURI
VIALLINEN: AUTOMAATIO 1.4 BAR, MITTARI 0.7 BAR.` Tehtävä:
PATTERIT OVAT HAALEITA (ASUNTO 2), LVI-ASENTAJA 190 EUR / 90 min.

Toteutus:

- `heating.c/h`: `return_sensor_mode` 0–3, `pressure_sensor_mode`
  0–2, `heating_return_wire_fault()`, `heating_pressure_sensor_mode()`,
  `heating_set_pressure_sensor_mode()`. Olemassa olevat tilat 1
  säilyttävät vanhan toiminnan; tallennuksen HEAT-rivillä paluuanturin
  tila sallitaan 0–3 ja paineanturin tila 0–2.
- `iv.c/h`: `pressure_sensor_fault` ja `iv_pressure_sensor_fault()` /
  `iv_set_pressure_sensor_fault()`; `iv_auto_pressure_diff_pa()`
  palauttaa 240 Pa myös anturivian aikana.
- `shift.c/h`: vikatyypit 28–30, yön 6 mallipohja, itse korjausten
  tunnistus (`task_self_fixed`), kirjaustekstit, huomiot,
  `shift_task_room()`, `SHIFT_DEF_COUNT` 31, `SHIFT_NIGHTS` 6 ja
  `SHIFT_CAMPAIGN_TASKS` 39.
- `world.c`: IV-paneelin rivit ja yleismittarin uudet ilmoitukset.
- `save.c/h`: HUOLTO-SAVE 4, IV-rivillä viides kenttä
  (`pressure_sensor_fault`) ja VISITED-rivi. Lukee v1–v4.
- `main.c`: testit (paluuanturin johdinvika 80/76 C, paineanturin
  tila 2: 34/32 C, IV-anturi 80/240 Pa, yleismittari, yön 6 koko
  peluu 39/39 tehtävään, v3- ja v2-tallennusten yhteensopivuus,
  kielteiset tallennustestit), kuvat SHOT83–SHOT87 ja karttanäkymä
  (SHOT82, S2B).
- Testaus: OPEN WATCOM 0 varoitusta, TEST OK; SMOKE.TXT 25/25,
  LOAD.TXT 11/11 (`RESULT OK`); SHOTS OK (87 kuvaa). Kuvat
  SHOT82–SHOT87, S2B ja S4/S4B tarkistettiin silmin. Äänet ja vapaa
  pelaaminen jäivät käyttäjän kokeiltaviksi.

## Muutosloki

- 2026-12-23: Suunnitelma kirjoitettu kehityssuunnan 3 pohjalta.
  Vaihe 1 (0.12.0) valmis toteutettavaksi käyttäjän vahvistuksen
  jälkeen. Odottaa vastauksia avoimiin kysymyksiin.
- 2026-12-23: Käyttäjä hyväksyi suunnitelman sellaisenaan. Versio
  0.12.0 toteutettu ja testattu (TEST OK, SHOTS OK, 24 kuvaa).
- 2026-12-23: Vaihe 2 (0.13.0) toteutettu ja testattu (TEST OK,
  SHOTS OK, 28 kuvaa): ulkolämpötila- ja käyttövesianturin viat,
  tehtävät 5 ja 6, budjetti 1000 EUR ja kuuden tehtävän asettelut.
- 2026-12-23: Käyttäjä kokeili uusinta versiota. Versiot 0.13.0 ja
  0.14.0 yhdistettiin `main`-haaraan (merge-commit ace2a77,
  PR #5 suljettu).
- 2026-12-24: Vaihe 3 (0.22.0) toteutettu yhdessä yön 6 ja
  karttanäkymän kanssa: vikatyypit 28–30, paluuanturin johdinvika,
  piilotettu matala paine ja IV:n paine-eroanturi, tallennus v4.
  Testattu: TEST OK, SHOTS OK (87 kuvaa), SMOKE 25/25 ja LOAD 11/11
  (`RESULT OK`).
