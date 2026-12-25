# Tallennus ja useampi yö – suunnitelma ja toteutus

Tila: 0.16.0 (tallennus ja lataus) toteutettu 2026-12-23; 0.17.0
(useampi yö) toteutettu 2026-12-23 agentin itsenäisellä
päätöksellä; 0.20.0 (neljäs yö, seitsemäs tehtäväpaikka, tallennus
v2 ja kolme tallennuspaikkaa), 0.21.0 (viides yö, tallennus v3,
harjoittelutila) ja 0.22.0 (kuudes yö, tallennus v4, karttanäkymä)
toteutettu 2026-12-24 (ks. muistion loppu). Käyttäjä pyysi 2026-12-23 lisää uusia vikoja uusille
öille, joten öiden 2 ja 3 mallipohjia laajennettiin: kummallakin
yöllä on nyt neljä uutta vikaa ja kaksi vanhaa vikaa, yhteensä
kahdeksan uutta vikatyppiä (U1–U8). Toteutuksen kuvaus ja tulokset
ovat jäljempänä. Versio 0.15.0 käytettiin koko talon rakentamiseen
(piha, porrashuoneet, asunnot ja kellaritilat), joten tallennus ja
useampi yö siirrettiin versioihin 0.16.0 ja 0.17.0.

Lähtökohta: [Jatkokehitys](jatkokehitys.md) kohta 2 ja PROJEKTI.md.
Pelin tavoite on selvitä useampi yö, mutta nyt pelissä on yksi yövuoro
(kello 22:00–06:00) eikä tallennusta ole. Huoltokirjan kirjaukset
seuraavalle vuorolle, huoltobudjetti ja työkalut tukevat valmiiksi
öiden jatkumoa.

## Tavoite ja rajaus

- Yksi talo ja useita öitä. Peli tallentaa tilan ja jatkaa siitä,
  mihin edellinen yö jäi.
- Tallennus: yksi tallennuspaikka, tiedosto `HUOLTO.SAV` pelin
  kansiossa (DOSin nykyinen hakemisto). Ei useita tallennuspaikkoja.
- Öille 2 ja 3 lisätään kahdeksan uutta vikaa (U1–U8, neljä
  kummallekin yölle; ks. jäljempää). Muita uusia vikoja (esimerkiksi
  johdotus- ja paineanturiviat) ei lisätä tässä vaiheessa.
  Väsymystä (kuntoa) ei lisätä.
- Peli ei huijaa eikä käytä satunnaislukuja. Tallennus sisältää vain
  pelin tilan.
- Rikkinäinen tai vanhentunut tallennus ei saa kaataa peliä eikä
  muuttaa nykyistä tilaa. Tila otetaan käyttöön vasta, kun koko
  tiedosto on luettu ja tarkistettu.

## Päätökset (2026-12-23)

Käyttäjä valitsi seuraavat:

- **Yömäärä:** kolme yötä samassa talossa (Yö 1/3, 2/3 ja 3/3).
- **Budjetti:** jokainen yö tuo 1000 € lisää ja käyttämättä jäänyt
  raha siirtyy seuraavalle yölle. Yön 1 luvut pysyvät ennallaan.
- **Tallennus:** automaattinen tallennus jokaisen yön alussa ja
  erillinen TALLENNA PELI Esc-valikossa. Yksi tallennus
  (HUOLTO.SAV).
- **Yöt 2 ja 3:** uusia vikoja. Alun ehdotus oli kaksi uutta vikaa
  kummallekin yölle (U1–U4). Agentti päätti 2026-12-23 käyttäjän
  "lisää vikoja uusia vikoja uusille öille" -pyynnön perusteella
  nostaa määrän neljään uuteen vikaan kummallekin yölle (U1–U8).
- **Väsymys:** pelaajan väsymys (kunto) jätetään pois.

## Vaihe 0.16.0: tallennus ja lataus (toteutettu 2026-12-23)

### Tiedosto ja tallennuspaikka

- Tiedosto `HUOLTO.SAV` DOSin nykyisessä hakemistossa (pelin
  kansio).
- Yksi tallennuspaikka. Uusi tallennus korvaa vanhan.
- Kirjoitus tehdään ensin tiedostoon `HUOLTO.TMP`. Kun kirjoitus on
  onnistunut, vanha `HUOLTO.SAV` poistetaan ja `HUOLTO.TMP` nimetään
  uudelleen. Jos kirjoitus epäonnistuu, vanha tallennus jää
  paikalleen.
- Tiedosto on puhdasta tekstiä (rivipohjainen, LF-rivinvaihdot,
  binääritila `"wb"`/`"rb"`), jotta se on helppo tarkistaa ja
  testata. Koko on alle 1 kt.

### Mitä tallennetaan

| Moduuli | Tila |
| --- | --- |
| shift.c | yönumero, tehtäväpaikkojen vikatyypit, kulunut aika, pumpun seuraava pysähdys, kuuden tehtävän kirjaukset, kuittaukset, tilaukset ja ajat, budjetit, kokonaisluvut ja siirretyt tehtävät |
| heating.c | vikakytkimet (pumppu seis, pumpun kolina, painevika, säätöventtiili jumissa), menoanturin tila (0/1/2), paluuveden anturin tila (0/1/2), ulkoanturin tila (0/1/2), käyttövesianturin tila (0/1/2/3) ja patteriventtiilin tila |
| world.c | työkalukärryn käyttö ja inventaario (lämpömittari) |
| map.c / player.c | huone, hahmon x, y ja suunta |

- Tallentamatta jätetään: nopeutettu kello (lataus alkaa aina
  1x-nopeudella), piirron välimuistit, äänet (johdetaan tilasta) ja
  kulunut reaalisekunti (kello jatkuu ladatusta peliajasta).
- Kesken yön tallennettaessa myös avaamattomat ilmoitukset ja
  asentajailmoitukset tallentuvat, joten ne näytetään latauksen
  jälkeen uudelleen.

### Tiedostomuoto (versio 1)

Esimerkki:

```
HUOLTO-SAVE 1
NIGHT 1
ELAPSED 137
PUMP_STOP 240
BUDGET_LEFT 1000
BUDGET_SPENT 0
SPENT_TOTAL 0
HANDLED_TOTAL 0
DEFS 0 1 2 3 4 5
TASK 0 -1 1 0 -1 -1 0 0 0
TASK 1 -1 1 0 -1 -1 0 0 0
TASK 2 -1 1 0 -1 -1 0 0 0
TASK 3 -1 1 0 -1 -1 0 0 0
TASK 4 -1 1 0 -1 -1 0 0 0
TASK 5 -1 1 0 -1 -1 0 0 0
HEAT 0 1 1 0 1 0 1 1 0
WORLD 1 1
PLAYER 20 68 68 2
END
```

- `DEFS <d0> <d1> <d2> <d3> <d4> <d5>`: tehtäväpaikkojen vikatyypit
  (0–13, kaikki eri). Vikatyypit: 0 patteriventtiili (asunto 12),
  1 verkon paine, 2 pumpun kolina, 3 menoanturi 45 C, 4 ulkoanturi
  +10 C, 5 käyttövesianturi 58 C, 6 säätöventtiili jumissa (U1),
  7 paluuveden anturi 45 C (U2), 8 ulkoanturi -25 C (U3), 9
  käyttövesianturi 22 C / vesi 75 C (U4), 10 pumppu pysähtynyt
  (U5), 11 paluuveden anturi 25 C (U6), 12 käyttövesianturi 45 C /
  vesi 75 C (U7) ja 13 menoanturi 60 C (U8). Yöllä 1 `DEFS 0 1 2 3
  4 5`, tuore yö 2 `6 7 10 3 4 12` ja tuore yö 3 `0 11 2 13 8 9`.
  Siirretty paikka säilyttää vikatyypin, joten rivi tarvitaan myös
  kesken kampanjan tallennettaessa.
- `TASK i <log_opt> <report_acked> <order_state> <order_arrive>
  <order_finish> <order_price> <pro_event_pending> <carried>`.
  Kuusi riviä (i = 0..5).
- `HEAT <pump_stopped> <pump_noise_fault> <pressure_fault>
  <valve_stuck> <supply_sensor_fault> <return_sensor_fault>
  <outdoor_sensor_mode> <dhw_sensor_mode> <radiator_valve_open>`.
  Anturitilat: `supply_sensor_fault` 0 = ehjä, 1 = jumissa 45 C,
  2 = jumissa 60 C; `return_sensor_fault` 0 = ehjä, 1 = jumissa
  45 C, 2 = jumissa 25 C; `outdoor_sensor_mode` 0 = ehjä, 1 = jumissa
  +10 C, 2 = jumissa -25 C; `dhw_sensor_mode` 0 = ehjä, 1 = jumissa
  58 C (vesi kylmää), 2 = jumissa 22 C (vesi liian kuumaa), 3 =
  jumissa 45 C (vesi liian kuumaa).
- `WORLD <cart_used> <has_thermometer>`.
- `PLAYER <room> <x> <y> <dir>`.
- Versio 1 sisältää jo kaikki 0.17.0:n kentät. Versiossa 0.16.0
  yönumero on 1, vikatyypit ovat `DEFS 0 1 2 3 4 5`,
  `HANDLED_TOTAL` on 0 ja `carried` on 0. Versiossa 0.17.0 samat
  kentät ovat käytössä sellaisenaan, ja 0.16.0:n tallennus luetaan
  yön 1 tilana.
- Tarkistukset: otsikko ja versio, `END`-rivi ja arvot sallituilla
  väleillä. `NIGHT` 1–3 (eli 1–`SHIFT_NIGHTS`), `ELAPSED` 0–479,
  `PUMP_STOP` 0–30000, budjetit 0–100000, `HANDLED_TOTAL` 0–18 ja
  `DEFS`-rivillä kuusi vikakoodia 0–13 (kaikki eri).
  Tehtävä­rivillä `log_opt` -1/0/1,
  `report_acked`/`pro_event_pending`/`carried` 0/1, `order_state`
  0–2, `order_arrive`/`order_finish` -1–30000 ja `order_price`
  0–1000. `HEAT`-rivillä pumppu-, kolina-, paine- ja venttiilikytkimet
  0/1, menoanturi ja paluuvesianturi 0–2, ulkoanturi 0–2 ja
  käyttövesianturi 0–3, `WORLD`-arvot 0/1, `PLAYER`-huone 0–23
  (`ROOM_COUNT`),
  hahmon koordinaatit kartan sisällä ja hahmo kokonaan lattialla.
  Tuntematon rivi, puuttuva kenttä tai väärä arvo hylkää tiedoston.
  Tarkistus tehdään väliaikaiseen rakenteeseen; moduulien tila
  asetetaan vasta, kun kaikki on kunnossa.

### Toiminnot (uusi moduuli save.c / save.h)

- `int save_game(void);` kirjoittaa nykyisen tilan. Palauttaa 1, jos
  onnistui, muuten 0.
- `int save_load(void);` lukee ja tarkistaa tiedoston ja ottaa tilan
  käyttöön. Palauttaa 0 virheessä eikä muuta nykyistä tilaa.
- `int save_valid(void);` kertoo, onko olemassa ehjä tallennus
  (käytetään JATKA PELIÄ -valinnan näyttämiseen).
- `void save_clear(void);` poistaa tallennustiedoston (uusi peli
  vahvistuksen jälkeen, kampanjan loppu).
- `void save_set_file(const char *name);` vain testejä varten:
  testit käyttävät tiedostoa `HUOLTO.TST`, jotta pelaajan tallennus
  ei sekoitu. Oletus on `HUOLTO.SAV`.
- `const char *save_error_text(void);` lyhyt virheteksti valikkoon
  (esim. "TALLENNUS EPAONNISTUI.").

Tilannekuvat moduuleihin:

- `shift.c/shift.h`: `ShiftState`-rakenne ja `shift_get_state()` /
  `shift_set_state()` (tarkistaa arvot, palauttaa 1/0).
- `heating.c/h`: `HeatingState`-rakenne ja `heating_get_state()` /
  `heating_set_state()` (kytkimet, anturitilat 0–2 ja patteriventtiili).
  Lisäksi `heating_set_radiator_valve_open(int)` patteriventtiilin
  tilan palauttamiseen ja uuden yön vikaan,
  `heating_set_return_sensor_fault(int)` sekä anturitilojen asetus
  `heating_set_outdoor_sensor_mode(int)` ja
  `heating_set_dhw_sensor_mode(int)` (0/1/2). Vanhat
  `heating_set_outdoor_sensor_fault(on)` ja
  `heating_set_dhw_sensor_fault(on)` toimivat edelleen (tila 1/0).
- `world.c/h`: `world_get_state()` / `world_set_state()` ja
  `world_reset()` (uusi peli).
- `player.c/h`: `player_place(int x, int y, int dir)` tallennetun
  sijainnin palauttamiseen.
- `map.c`: ei muutoksia; huone palautetaan `map_set_room()`-kutsulla.

### Aloitusvalikko ja pelin kulku

- Peli käynnistyy jatkossa aloitusvalikkoon nykyisen suoran
  pelialoituksen sijaan:
  - `UUSI PELI`
  - `JATKA PELIÄ` (näytetään vain, jos `save_valid()` on tosi;
    0.17.0:ssa perässä yönumero, esim. `JATKA PELIÄ (YO 2/3)`)
  - `LOPETA`
- `UUSI PELI` aloittaa yön 1 alusta: `shift_init()`,
  `world_reset()`, hahmo huoneeseen LAMMONJAKOHUONE ruutuun (2,2) ja
  automaattinen tallennus yön alusta.
- Jos ehjä tallennus on jo olemassa ja valitaan `UUSI PELI`,
  kysytään vahvistus: "ALOITA UUSI PELI? VANHA TALLENNUS POISTETAAN.
  ENTER = KYLLA  ESC = EI". Vahvistus poistaa vanhan tallennuksen ja
  aloittaa uuden pelin.
- `JATKA PELIÄ` lataa tallennuksen ja palauttaa huoneen, hahmon,
  kellon, tehtävät, ammattilaiset, budjetin, viat ja työkalut. Jos
  lataus epäonnistuu, palataan aloitusvalikkoon ja näytetään virhe
  ("TALLENNUS EI KELPAA.").
- Kesken pelin Esc-valikko: `JATKA`, `TALLENNA PELI`, `LOPETA`.
  - `TALLENNA PELI` tallentaa nykyisen tilan ja näyttää valikossa
    "PELI TALLENNETTU." tai virheen "TALLENNUS EPAONNISTUI.".
    Peli jatkuu valikosta.
  - `LOPETA` poistuu DOSiin. Valikko muistuttaa tallentamisesta.
- Automaattinen tallennus: uuden pelin alussa ja (0.17.0:ssa)
  jokaisen uuden yön alussa. Jos automaattinen tallennus
  epäonnistuu, näytetään ilmoitus peliruudun päällä: "TALLENNUS
  EPAONNISTUI. TARKISTA LEVY JA KANSIO. ENTER = JATKA". Peli jatkaa
  vasta Enterin jälkeen.
- Yhteenveto ja pelin päätös toimivat 0.16.0:ssa kuten ennenkin.
  Kun ainoa yövuoro päättyy ja yhteenveto suljetaan, tallennus
  poistetaan, koska vuoroa ei voi enää jatkaa.
- Valikko ei pysäytä kelloa (nykyinen käytös: aika lasketaan DOSin
  kellosta ja päivittyy, kun valikko suljetaan).
- `HUOLTO.EXE test` ja `HUOLTO.EXE shots` toimivat kuten ennenkin
  eivätkä käynnistä aloitusvalikkoa.

### Latauksen jälkeen

- Nopeutettu kello pois (`time_fast = 0`), `last_real = time(0)` ja
  liikejono tyhjä.
- Näkymä piirretään tallennetusta huoneesta ja sijainnista:
  `map_set_room`, `player_place`, `player_forget` ja `draw_room`.
- Jos tallennus on yön alusta, hahmo on lähtöpaikassa ja kello 22:00.
  Jos tallennus on kesken yön, kello ja ajastukset jatkuvat
  tallennetusta kohdasta.
- `pro_event_pending`- ja `report_acked`-tiedot palautuvat, joten
  kesken jääneet popupit näytetään uudelleen.

## Vaihe 0.17.0: useampi yö

### Kampanja

- Kolme yötä samassa talossa: `YO 1/3`, `YO 2/3` ja `YO 3/3`.
  Yömäärä on vakio `SHIFT_NIGHTS` (3).
- Jokainen yö on kello 22:00–06:00 ja sisältää kuusi tehtävää.
- Yö 1 on nykyinen kuusi tehtävää. Öillä 2 ja 3 on kummallakin
  neljä uutta vikaa ja kaksi nykyistä vikaa (ks. jäljempää).
- Yönvaihto tapahtuu vasta, kun pelaaja kuittaa yhteenvedon
  Enterillä. Esc yhteenvedossa lopettaa pelin DOSiin.

### Tehtäväpaikat ja yökohtaiset mallipohjat

- Kuusi tehtäväpaikkaa (0–5). Jokaisessa paikassa on yksi vikatyyppi
  ja yksi tehtävä.
- Jokaisella vikatyypillä (0–13) on oma määritys: otsikko ilman
  numeroa, ilmoitusaika (minuutteja klo 22:00:sta), kiireellisyys,
  ilmoituspaikka, kaksi asukkaan riviä, ammattilainen, perushinta,
  työaika, kaksi valmistumistekstiä, kaksi kirjausvaihtoehtoa (lyhyt
  ei kelpaa, tarkka kelpaa), huomioteksti sekä vian asetus- ja
  korjausfunktio. Otsikkoon lisätään paikan numero (esim. `4. ...`),
  joten nykyiset tehtäväotsikot pysyvät ennallaan.
- Yökohtainen mallipohja kertoo, mikä vikatyyppi on missäkin
  paikassa:

| Paikka | Yö 1 | Yö 2 | Yö 3 |
| --- | --- | --- | --- |
| 0 | 0 Patteriventtiili kiinni | 6 Säätöventtiili jumissa (U1) | 0 Patteriventtiili kiinni |
| 1 | 1 Verkon paine alhaalla | 7 Paluuveden anturi 45 C (U2) | 11 Paluuveden anturi 25 C (U6) |
| 2 | 2 Pumppu pitää kolinaa | 10 Pumppu pysähtynyt (U5) | 2 Pumppu pitää kolinaa |
| 3 | 3 Menoanturi 45 C | 3 Menoanturi 45 C | 13 Menoanturi 60 C (U8) |
| 4 | 4 Ulkoanturi +10 C | 4 Ulkoanturi +10 C | 8 Ulkoanturi -25 C (U3) |
| 5 | 5 Käyttövesianturi 58 C | 12 Käyttövesianturi 45 C (U7) | 9 Käyttövesianturi 22 C (U4) |

- Tehtäväpaikka säilyy yönvaihdossa. Siirtynyt paikka säilyttää
  edellisen yön vikatyypin ja tehtävän; vapaa paikka saa uuden yön
  mallipohjan vikatyypin. Jokainen laite pysyy aina omassa
  paikassaan: menoanturi paikassa 3, ulkoanturi paikassa 4,
  käyttövesianturi paikassa 5, pumppu paikassa 2, paluuveden anturi
  paikassa 1 (uusi laite) ja säätöventtiili paikassa 0 (uusi laite).
  Siksi siirretty vanha vika ja muualle tuleva uusi vika eivät voi
  osua samaan anturiin, pumppuun tai venttiiliin.
- U2:n ilmoitusaika on 22:30 (minuutti 30), jotta ilmoitusajat ovat
  paikkajärjestyksessä: yö 2 klo 22:00, 22:30, 22:45, 23:00, 23:30
  ja 00:00; yö 3 klo 22:00, 22:20, 22:30, 23:00, 23:30 ja 00:00.
- Tehtävälistat, huoltokirja ja tilausnäkymä käyttävät paikan
  määritystä indeksin sijaan: esimerkiksi patteriventtiilin valmis-tila
  ja lyhyen kirjauksen salliminen tunnistetaan vikatyypistä 0, ei
  paikasta 0.
- Yön 2 perushinnat (U1, U2, U5, vanha menoanturi, vanha ulkoanturi,
  U7): 150 + 110 + 250 + 160 + 140 + 190 = 1000 €.
  Yön 3 perushinnat (vanha patteriventtiili, U6, vanha pumppu, U8,
  U3, U4): 150 + 150 + 250 + 200 + 140 + 110 = 1000 €.

### Uudet viat öille 2 ja 3 (toteutettu)

Neljä uutta vikaa kummallekin yölle, yhteensä kahdeksan uutta
vikatyyppiä (U1–U8). Tarkat luvut on laskettu nykyisellä
kokonaislukusimulaatiolla ja varmistettu testeillä.

#### U1: Säätöventtiili jumissa (vikatyyppi 6, yö 2, paikka 0)

- Vika: säätöventtiili on jumissa kiinni (0 %). Automaatio pyytää
  lämpöä (tavoite 42 C), mutta venttiili ei avaudu. Todellinen meno ja
  paluu ovat 22 C, teho 0 kW ja virtaus 0.
- Havainnot: automaatio TAVOITE 42 C, MENOVESI 22 C, PALUUVESI 22 C,
  VENTTIILI 0 %. Paine 1.4 bar ja pumppu käy (ellei muita vikoja ole).
  Analogiset mittarit 22/22, kosketusmittari putket 22/22 ja patterin
  pinta 22 C (jos patteriventtiili on auki). Pumppu käy, mutta vesi ei
  kierrä lämmitysverkossa.
- Ilmoitus: klo 22:00, ASUNTO 6, KIIREELLINEN: "PATTERIT OVAT AIVAN
  KYLMIA." / "EIKA LAMPOA TUNNU TULEVAN."
- Tehtävä: "PATTERIT EIVAT LAMPEA (ASUNTO 6)" (paikan numero 1).
- Ammattilainen: LVI-ASENTAJA, 150 €, 60 min.
- Kirjaus: lyhyt "SAATOVENTTIILI EI LIIKU." (ei kelpaa); tarkka
  "TAVOITE 42 C, MENOVESI 22 C, VENTTIILI 0 %. SAATOVENTTIILI
  JUMMISSA. TILAA LVI-ASENTAJA." (kelpaa).
- Korjaus: venttiili vapautuu, meno 42 C ja paluu 38 C. Tapahtuma:
  "SAATOVENTTIILI VAIHDETTU." / "VESI KIERTAA JALLEEN."
- Huomio: "SAATOVENTTIILI ON JUMMISSA."
- Toteutus: käyttää olemassa olevaa `heating_set_valve_stuck(1/0)`
  -kytkintä.

#### U2: Paluuveden lämpötila-anturi jumissa 45 C (vikatyyppi 7, yö 2, paikka 1)

- Vika: paluuveden anturi näyttää 45 C. Automaatio pitää paluuvettä
  liian kuumana ja rajoittaa menoveden tavoitetta: säätökäyrän
  tavoitearvosta 42 C vähennetään ylimäärä `45 - (42 - 4) = 7 C`,
  jolloin tehollinen tavoite on 35 C. Todellinen meno on 35 C ja paluu
  31 C, venttiili 15 %, teho 50 kW ja virtaus 1.1 m3/h. Patterin pinta
  on noin 33 C.
- Havainnot: automaatio TAVOITE 35 C, MENOVESI 35 C, PALUUVESI 45 C
  (suurempi kuin mitattu meno), VENTTIILI 15 %. Analoginen paluumittari
  ja kiekkomittari 31 C, kosketusmittari putket 35/31 C. Ristiriita:
  sama paluuvesi on automaatiolla 45 C ja mittarilla 31 C.
- Ilmoitus: klo 22:30, ASUNTO 2, NORMAALI: "PATTERIT OVAT VAIN
  HAALEITA." / "LAMPINTA VETTA TULEE KYLLA."
- Tehtävä: "PATTERIT OVAT HAALEITA (ASUNTO 2)" (paikan numero 2).
- Ammattilainen: AUTOMAATIOASENTAJA, 110 €, 45 min.
- Kirjaus: lyhyt "PALUUVEDEN LAMPOTILA-ANTURI NAYTTAA 45 C." (ei
  kelpaa); tarkka "AUTOMAATIO NAYTTAA PALUUVETTA 45 C, MITTARI 31 C.
  ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA." (kelpaa).
- Korjaus: tavoite palaa 42 C:een, meno 42 C ja paluu 38 C. Tapahtuma:
  "PALUUVEDEN LAMPOTILA-ANTURI VAIHDETTU." / "SAATO TOIMII TAAS
  OIKEIN."
- Huomio: "PALUUVEDEN LAMPOTILA-ANTURI NAYTTAA VIRHEELLISESTI."
- Toteutus: uusi kytkin `heating_set_return_sensor_fault(int)` ja
  `heating_return_sensor_fault()`. `heating_auto_return_temp()`
  palauttaa 45 C, kun vika on päällä. `heating_update()` tekee
  ensimmäisen kierroksen (säätökäyrän tavoite, venttiilin perusasento,
  todellinen tila ja anturit) ja tarkistaa sitten mitatun paluuveden.
  Jos mitattu paluuvesi ylittää normaalin paluuveden (tavoite - 4 C),
  automaatio pienentää menoveden tavoitetta erotuksen verran
  (vähintään huoneenlämpö 22 C) ja laskee venttiilin perusasennon,
  todellisen tilan ja takaisinkytkennän uudelleen uudella
  tavoitteella. Tavoite ja todellinen meno laskevat siis aidosti
  alemmas, eikä automaatio huomaa ristiriitaa. Tarkat luvut
  varmistetaan testeillä (U2:n arvot yllä).

#### U3: Ulkolämpötila-anturi jumissa -25 C (vikatyyppi 8, yö 3, paikka 4)

- Vika: ulkolämpötila-anturi näyttää -25 C, vaikka ulkona on -5 C.
  Säätökäyrä nostaa menoveden tavoitteen 58 C:een, jolloin talossa on
  liian kuuma.
- Havainnot: automaatio ULKOLAMPO -25 C, TAVOITE 58 C, MENOVESI 58 C,
  PALUUVESI 54 C, VENTTIILI 9 %. Analogiset mittarit 58/54 C,
  kosketusmittari putket 58/54 C ja patterin pinta 56 C (jos
  patteriventtiili on auki). Asukas kertoo ilmoituksessa, että ulkona
  on vain -5 C.
- Ilmoitus: klo 23:30, ASUNTO 11, NORMAALI: "ASUNNOISSA ON LIIAN
  KUUMAA." / "ULKONA ON VAIN -5 C."
- Tehtävä: "PATTERIT HEHKUVAT (ASUNTO 11)" (paikan numero 5).
- Ammattilainen: AUTOMAATIOASENTAJA, 140 €, 60 min.
- Kirjaus: lyhyt "ULKOLAMPOTILA-ANTURI NAYTTAA -25 C." (ei kelpaa);
  tarkka "ULKOLAMPO -25 C, ULKONA -5 C. TAVOITE 58 C. ANTURI
  VIALLINEN. TILAA AUTOMAATIOASENTAJA." (kelpaa).
- Korjaus: tavoite palaa 42 C:een, meno 42 C ja paluu 38 C. Tapahtuma:
  "ULKOLAMPOTILA-ANTURI VAIHDETTU." / "LAMPO PALAA NORMAALIKSI."
- Huomio: "ULKOLAMPOTILA-ANTURI NAYTTAA LIIAN KYLMAA."
- Toteutus: ulkoanturin vikakytkin muutetaan tilaksi 0/1/2
  (`heating_set_outdoor_sensor_mode`): 0 = ehjä, 1 = jumissa +10 C
  (vanha vika 4) ja 2 = jumissa -25 C (U3). Vanha
  `heating_set_outdoor_sensor_fault(on)` asettaa tilan 1/0.
  `heating_outdoor_sensor_fault()` palauttaa 1 myös tilassa 2.

#### U4: Käyttöveden lämpötila-anturi jumissa 22 C (vikatyyppi 9, yö 3, paikka 5)

- Vika: käyttöveden anturi näyttää 22 C, vaikka todellinen käyttövesi
  on 75 C. Automaatio luulee veden olevan kylmää ja lämmittää
  jatkuvasti. Kuuma vesi voi polttaa.
- Havainnot: KAYTTOVESI-laatikon LAMPOTILA-rivi näyttää 22 C, mutta
  kiekkomittari 75 C. Lämmitysverkko ja patterit ovat normaalit (ellei
  muita vikoja ole). Automaation tavoitearvo on 58 C.
- Ilmoitus: klo 00:00, ASUNTO 1, VALITON: "HANASTA TULEE KIEHUVA
  VETTA." / "VESI POLTTAA KASIA."
- Tehtävä: "KUUMA VESI POLTTAA (ASUNTO 1)" (paikan numero 6).
- Ammattilainen: AUTOMAATIOASENTAJA, 110 €, 45 min.
- Kirjaus: lyhyt "KAYTTOVESI ON LIIAN KUUMAA." (ei kelpaa); tarkka
  "KAYTTOVESI 75 C, AUTOMAATIO 22 C. ANTURI VIALLINEN. TILAA
  AUTOMAATIOASENTAJA." (kelpaa).
- Korjaus: anturi vaihtuu, todellinen käyttövesi 58 C ja automaatio
  näyttää 58 C. Tapahtuma: "KAYTTOVEDEN LAMPOTILA-ANTURI VAIHDETTU."
  / "LAMMINVESI VIILENEE."
- Huomio: "KAYTTOVEDEN LAMPOTILA-ANTURI NAYTTAA LIIAN KYLMAA."
- Toteutus: käyttövesianturin vikakytkin muutetaan tilaksi 0/1/2
  (`heating_set_dhw_sensor_mode`): 0 = ehjä, 1 = jumissa 58 C (vanha
  vika 5, todellinen vesi 22 C) ja 2 = jumissa 22 C (U4, todellinen
  vesi 75 C). Vanha `heating_set_dhw_sensor_fault(on)` asettaa tilan
  1/0. `heating_dhw_sensor_fault()` palauttaa 1 myös tilassa 2.

#### U5: Kiertovesipumppu pysähtynyt (vikatyyppi 10, yö 2, paikka 2)

- Vika: kiertovesipumppu on pysähtynyt itse eikä käy. Vika on
  erillinen pumpun kolinaviasta (tyyppi 2): ääntä ei kuulu ja pumppu
  ei käynnisty itsestään.
- Havainnot: automaatio TAVOITE 42 C, MENOVESI 22 C, PALUUVESI 22 C,
  VENTTIILI 69 % (automaatio yrittää avata venttiiliä, mutta pumppu
  ei kierrätä vettä), pumpputila 0. Analogiset mittarit 22/22 C, teho
  0 kW ja virtaus 0. Patterien pinta 22 C ja pumpun runko 22 C.
- Ilmoitus: klo 22:45, ASUNTO 4, KIIREELLINEN: "PATTERIT OVAT
  KYLMIA." / "MISTAAN EI KUULU MITAAN AANIA."
- Tehtävä: "PUMPPU SEISOO (ASUNTO 4)" (paikan numero 3).
- Pelaaja voi korjata vian itse: pumpun paneelista KAYNNISTA PUMPPU
  (5 min, ilmainen). Silloin pumppu käy, meno 42 C ja paluu 38 C,
  tehtävä on heti VALMIS, eikä pumppu enää pysähdy itsestään.
  Lyhyt kirjaus on tällöin kelvollinen: "PUMPPU KAY, KAYNNISTETTY
  UUDELLEEN."
- Ammattilainen: LVI-ASENTAJA, 250 €, 90 min. Tapahtuma: "PUMPPU
  KAYNNISTETTY." / "VESI KIERTAA JALLEEN."
- Kirjaus ennen korjausta: lyhyt "PUMPPU SEISOO." (ei kelpaa),
  tarkka "PUMPPU SEISOO. PATTERIT KYLMIA. TILAA LVI-ASENTAJA."
  (kelpaa). Kun pumppu on käynnistetty, tarkka on "PUMPPU SEISOO.
  KAYNNISTIN PUMPUN PANEELISTA. PUMPPU KAY."
- Huomio: "KIERTOVESIPUMPPU SEISOO. LAMMITYSVERKKO JAHTYY."
- Toteutus: `apply_fault(10)` asettaa pumpun seisomaan ja poistaa
  kolinavian; `repair_fault(10)` ja pelaajan käynnistys palauttavat
  pumpun. `shift_task_status()` palauttaa VALMIS, kun pumppu käy.

#### U6: Paluuveden lämpötila-anturi jumissa 25 C (vikatyyppi 11, yö 3, paikka 1)

- Vika: paluuveden anturi näyttää 25 C. Automaatio luulee paluuvettä
  liian kylmäksi ja nostaa menoveden tavoitetta. Säätökäyrän tavoite
  42 C, paluun normaali arvo 42 - 4 = 38 C; ero 38 - 25 = 13 C
  lisätään tavoitteeseen, jolloin tavoite on 55 C (katto 80 C).
  Todellinen meno 55 C, paluu 51 C, venttiili 9 %, teho 50 kW,
  virtaus 1.1 m3/h ja patterin pinta 53 C.
- Havainnot: automaatio TAVOITE 55 C, MENOVESI 55 C, PALUUVESI 25 C,
  VENTTIILI 9 %. Analoginen paluumittari 51 C, kosketusmittari
  putket 55/51 C. Ristiriita: automaatio näyttää paluuvedeksi 25 C,
  vaikka mitattu paluuvesi on 51 C ja meno 55 C.
- Ilmoitus: klo 22:20, ASUNTO 4, NORMAALI: "ASUNNOSSA ON LIIAN
  KUUMAA." / "LAPSI HERASI HIKISENA."
- Tehtävä: "PATTERIT LIIAN KUUMIA (ASUNTO 4)" (paikan numero 2).
- Ammattilainen: AUTOMAATIOASENTAJA, 150 €, 60 min.
- Kirjaus: lyhyt "PALUUVEDEN LAMPOTILA-ANTURI NAYTTAA 25 C." (ei
  kelpaa); tarkka "AUTOMAATIO NAYTTAA PALUUVETTA 25 C, MITTARI
  51 C. ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA." (kelpaa).
- Korjaus: tavoite palaa 42 C:een, meno 42 C ja paluu 38 C.
  Tapahtuma: "PALUUVEDEN LAMPOTILA-ANTURI VAIHDETTU." / "SAATO
  TOIMII JALLEEN."
- Huomio: "PALUUVEDEN LAMPOTILA-ANTURI NAYTTAA 25 C."
- Toteutus: `heating_set_return_sensor_mode(2)`; tila 1 on vanha U2
  (45 C) ja tila 0 ehjä. `heating_return_sensor_mode()` palauttaa
  tilan; vanha `heating_set_return_sensor_fault(on)` asettaa tilan
  1/0.

#### U7: Käyttöveden lämpötila-anturi jumissa 45 C (vikatyyppi 12, yö 2, paikka 5)

- Vika: käyttöveden anturi näyttää 45 C, vaikka todellinen
  käyttövesi on 75 C. Automaatio luulee veden olevan alle tavoitearvon
  58 C ja lämmittää jatkuvasti. Vika on eri kuin U4 (anturi 22 C):
  tässä automaation näyttämä lukema on 45 C.
- Havainnot: KAYTTOVESI-laatikon LAMPOTILA näyttää 45 C,
  kiekkomittari 75 C ja tavoitearvo 58 C. Lämmitysverkko on
  normaali 42/38 C.
- Ilmoitus: klo 00:00, ASUNTO 10, VALITON: "HANASTA TULEE KIEHUVA
  VETTA." / "VESI POLTTAA KASIA."
- Tehtävä: "KUUMA VESI POLTTAA (ASUNTO 10)" (paikan numero 6).
- Ammattilainen: AUTOMAATIOASENTAJA, 190 €, 75 min.
- Kirjaus: lyhyt "KAYTTOVESI ON LIIAN KUUMAA." (ei kelpaa); tarkka
  "KAYTTOVESI 75 C, AUTOMAATIO 45 C. ANTURI VIALLINEN. TILAA
  AUTOMAATIOASENTAJA." (kelpaa).
- Korjaus: anturi vaihtuu, todellinen vesi 58 C ja automaatio 58 C.
  Tapahtuma: "KAYTTOVEDEN LAMPOTILA-ANTURI VAIHDETTU." /
  "LAMMINVESI VIILENEE."
- Huomio: "KAYTTOVEDEN LAMPOTILA-ANTURI NAYTTAA 45 C."
- Toteutus: `heating_set_dhw_sensor_mode(3)`; tilat 0 = ehjä,
  1 = 58 C / kylmä vesi (vanha vika 5), 2 = 22 C / kuuma vesi (U4),
  3 = 45 C / kuuma vesi (U7).

#### U8: Menoveden lämpötila-anturi jumissa 60 C (vikatyyppi 13, yö 3, paikka 3)

- Vika: menoveden anturi näyttää 60 C, vaikka todellinen menovesi on
  22 C. Automaatio luulee veden olevan liian kuumaa ja sulkee
  säätöventtiilin kokonaan (0 %), jolloin verkko jäähtyy. Vika on
  eri kuin vanha menoanturivika (tyyppi 3, anturi 45 C).
- Havainnot: automaatio TAVOITE 42 C, MENOVESI 60 C, PALUUVESI 22 C,
  VENTTIILI 0 %. Analogiset mittarit 22/22 C, teho 0 kW, virtaus 0.
  Pumppu käy ja paine on normaali. Ristiriita: automaatio näyttää
  menovedeksi 60 C, mittari 22 C.
- Ilmoitus: klo 23:00, ASUNTO 7, KIIREELLINEN: "PATTERIT OVAT AIVAN
  KYLMIA." / "LAMMINTAA EI TUNNU TULEVAN."
- Tehtävä: "PATTERIT OVAT KYLMIA (ASUNTO 7)" (paikan numero 4).
- Ammattilainen: AUTOMAATIOASENTAJA, 200 €, 90 min.
- Kirjaus: lyhyt "MENOVEDEN LAMPOTILA-ANTURI NAYTTAA 60 C." (ei
  kelpaa); tarkka "AUTOMAATIO NAYTTAA MENOVETTA 60 C, MITTARI 22 C.
  ANTURI VIALLINEN. TILAA AUTOMAATIOASENTAJA." (kelpaa).
- Korjaus: anturi vaihtuu, meno 42 C ja paluu 38 C. Tapahtuma:
  "MENOVEDEN LAMPOTILA-ANTURI VAIHDETTU." / "SAATO TOIMII JALLEEN."
- Huomio: "MENOVEDEN LAMPOTILA-ANTURI NAYTTAA 60 C."
- Toteutus: `heating_set_supply_sensor_mode(2)`; tilat 0 = ehjä,
  1 = 45 C (vanha vika 3), 2 = 60 C (U8).

#### Yhteiset huomiot uusista vioista

- Uudet viat eivät vaikuta toisiinsa eivätkä vanhoihin vikoihin
  odottamattomasti: jokainen käyttää omaa kytkintä tai saman anturin
  tilaa, ja saman laitteen kahta tilaa ei ole yhtä aikaa päällä
  (mallipohjat ja laitteen oma paikka takaavat tämän myös
  siirretyissä tehtävissä).
- Yöllä 2 ja 3 kaikki kuusi vikaa ovat alussa päällä, kuten yöllä 1.
  Kun tehtävä korjataan, vain sen vika poistuu.
- Yhteenvedon huomiot: uudet huomiot lisätään huomiolistaan
  (säätöventtiili, paluuveden anturin tilat 45 C ja 25 C,
  ulkoanturin kylmä tila, menoanturin 60 C tila ja käyttöveden
  tilat 22 C ja 45 C). Näkymä piirtää edelleen enintään 12
  huomiota; tuoreella yöllä 2 ja 3 huomioita on enintään 11.

### Yön päättäminen (shift_finish_night)

Kun kello saavuttaa 06:00 ja pelisilmukka havaitsee
`shift_is_over()`-tilan, kutsutaan kerran `shift_finish_night()`
ennen yhteenvedon piirtämistä. Sama funktio hoitaa jokaisen yön,
myös yön 3, joten loppuyhteenvedon luvut ovat aina ajan tasalla.
Funktio on idempotenttinen (`night_finalized`-lippu): toinen kutsu
ei tee mitään.

1. Keskeneräiset ammattilaistilaukset (tila TILATTU) valmistuvat
   päivän aikana: `complete_order()` korjaa vian ja asettaa tehtävän
   tilaan HOIDETTU. Asentajailmoitusten kuittaukset nollataan, joten
   päivällä tehty työ ei näy popupina.
2. Yön tulos lasketaan kokonaislukuihin: hoidettujen tehtävien määrä
   (VALMIS, LUOVUTETTU ja HOIDETTU; sama sääntö kuin
   `shift_grade_text()`-funktiossa) lisätään `handled_total`-lukuun
   ja yön ammattilaiskulut (`budget_spent`) lisätään
   `spent_total`-lukuun.
   - `handled_total` laskee tehtäväsuorituksia, enintään
     6 × 3 = 18. LUOVUTETTU tehtävä lasketaan jo sinä yönä
     hoidetuksi, vaikka vika jatkuu seuraavalle yölle. Jos se
     seuraavana yönä hoidetaan, se lasketaan uudelleen. Tämä on sama
     periaate kuin nykyisessä vuoron arviossa.
3. Yhteenveto piirretään tämän jälkeen; se näyttää samat tehtävät,
   huomiot ja arvion kuin ennenkin.

`shift_finish_night()` ei muuta budjettia, nollaa aikaa eikä
tallenna peliä. Tallennus on `main.c`:n tehtävä. Testeissä funktio
kutsutaan erikseen yön päätyttyä.

### Seuraavan yön aloitus (shift_next_night)

Kun pelaaja painaa Enteriä yön 1 tai 2 yhteenvedossa, `main.c`
kutsuu `shift_next_night()`-funktiota ja tallentaa uuden yön. Funktio
palauttaa 1, jos seuraava yö alkoi, ja 0, jos oltiin jo viimeisessä
yössä.

1. Yönumero kasvaa yhdellä.
2. Budjetti: oletusmallissa jäljellä olevaan budjettiin lisätään
   uuden yön 1000 € ja tämän yön kulut (`budget_spent`) nollataan.
   Jos käyttäjä valitsee toisen budjettimallin, tämä kohta muuttuu.
3. Jokaiselle kuudelle tehtäväpaikalle:
   - Jos vika on yhä päällä (tehtävä AVOIN, KIRJATTU tai
     LUOVUTETTU): vika, tehtävän määritys (vikatyyppi, otsikko,
     ilmoitustiedot, ammattilainen) ja tehtävä jatkuvat sellaisinaan.
     Kirjaus ja tila säilyvät, `report_acked = 1` (uutta puhelinsoittoa
     ei tule) ja `carried = 1`. Tehtävä lasketaan saapuneeksi heti yön
     alussa, vaikka sen alkuperäinen ilmoitusaika olisi myöhemmin.
   - Jos vika on korjattu (VALMIS tai HOIDETTU, mukaan lukien
     päivällä valmistunut tilaus): paikka saa uuden yön mallipohjan
     mukaisen vikatyypin ja tehtävän. Tehtävä nollataan uudeksi
     (AVOIN, ei kirjausta, ei kuittausta, ei tilausta, `carried = 0`)
     ja uuden vikatyypin vika asetetaan päälle. Näin uusi ilmoitus
     tulee vikatyypin omalla ilmoitusajallaan.
     - 0 Patteriventtiili: `heating_set_radiator_valve_open(0)`.
     - 1 Paine: `heating_set_pressure_fault(1)`.
     - 2 Pumppu: `heating_set_pump_noise(1)`, pumppu käyntiin
       (`heating_set_pump_stopped(0)`), seuraava pysähdys 240 min
       (kello 02:00).
     - 3 Menoanturi: `heating_set_supply_sensor_fault(1)`.
     - 4 Ulkoanturi +10 C: `heating_set_outdoor_sensor_mode(1)`.
     - 5 Käyttövesianturi 58 C: `heating_set_dhw_sensor_mode(1)`.
     - 6 Säätöventtiili jumissa: `heating_set_valve_stuck(1)`.
     - 7 Paluuveden anturi: `heating_set_return_sensor_fault(1)`.
     - 8 Ulkoanturi -25 C: `heating_set_outdoor_sensor_mode(2)`.
     - 9 Käyttövesianturi 22 C: `heating_set_dhw_sensor_mode(2)`.
     - 10 Pumppu pysähtynyt: `heating_set_pump_noise(0)` ja
       `heating_set_pump_stopped(1)`, `next_pump_stop = NO_MORE_STOP`.
     - 11 Paluuveden anturi 25 C: `heating_set_return_sensor_mode(2)`.
     - 12 Käyttövesianturi 45 C: `heating_set_dhw_sensor_mode(3)`.
     - 13 Menoanturi 60 C: `heating_set_supply_sensor_mode(2)`.
4. Pumpun ajastus: jos pumpun kolinavika (tyyppi 2) jatkuu ja pumppu
   käy, `next_pump_stop = 240` (kello 02:00). Jos pumppu on
   seisahtuneena tai käynnissä on pysähtynyt pumppu (tyyppi 10),
   `next_pump_stop = NO_MORE_STOP`. Kun pelaaja käynnistää pumpun
   paneelista (`shift_notify_pump_restarted`), koliseva pumppu
   pysähtyy taas 120 min kuluttua, mutta pysähtyneen pumpun vika
   (U5) ei enää pysäytä pumppua uudelleen.
5. Ajan nollaus: `elapsed_min = 0`, `time_fast = 0` ja
   `last_real = time(0)`. Viimeinen on tärkeä: yhteenvedon
   lukemiseen kulunut reaalisekunti ei saa siirtyä uudelle yölle
   eikä kello saa hypätä heti ensimmäisellä `shift_tick()`-kutsulla.
   Myös `pro_event_pending` ja `night_finalized` nollataan.
6. Pelaaja ja tavarat: hahmo palaa lähtöpaikkaan
   lämmönjakohuoneeseen ruutuun (2,2). Työkalukärryn käyttö ja
   inventaario (lämpömittari) säilyvät tallennetusta tilasta
   sellaisenaan: `cart_used` on 0 tai 1 sen mukaan, mitä pelaaja on
   tehnyt.
7. `main.c` piirtää näkymän ja tallentaa uuden yön automaattisesti
   (`save_game()`). Jos tallennus epäonnistuu, näytetään ilmoitus ja
   peli jatkaa Enterin jälkeen.
8. Pelisilmukka jatkuu uuden yön kellosta 22:00.

- Huomio: `shift_task_arrived()` palauttaa saapuneen myös silloin,
  kun `carried` on 1. Näin edelliseltä yöltä siirtynyt tehtävä näkyy
  heti tehtävälistassa ja huoltokirjassa.
- `shift_init()` säilyy uuden pelin (yön 1) aloituksena, jotta vanhat
  testit toimivat ennallaan. Uusi funktio `shift_next_night()` hoitaa
  yönvaihdon ja palauttaa 1, jos seuraava yö alkoi.

### Budjetti ja kokonaisluvut

- Oletus: yökohtainen 1000 € ja siirtyvä säästö. `budget_left` on
  käytettävissä oleva raha ja `budget_spent` on tämän yön kulut.
  `shift_budget_start()` palauttaa edelleen yön perusmäärän 1000 €
  (vanhat testit ja vakio säilyvät). Uusi `shift_budget_available()`
  palauttaa `budget_left + budget_spent` eli tälle yölle
  käytettävissä olevan rahan; tilausnäkymä ja huomautukset käyttävät
  sitä. Näin yön 1 luvut pysyvät ennallaan (1000 €).
- `spent_total` on koko kampanjan kulut ja `handled_total` koko
  kampanjan hoidetut tehtäväsuoritukset (enintään 6 × 3 = 18).
  Laskentasääntö on sama kuin vuoron arviossa: VALMIS, LUOVUTETTU ja
  HOIDETTU lasketaan hoidetuiksi. Siirretty LUOVUTETTU tehtävä
  lasketaan jo edellisenä yönä ja uudelleen, jos se seuraavana yönä
  hoidetaan.
- Yhteenvedon huomautus "AMMATTILAISKULUT x EUR, BUDJETTIA JALJELLA
  y EUR." näyttää tämän yön kulut ja jäljellä olevan budjetin.
- Loppuyhteenvedossa näytetään koko kampanjan luvut.

### Yhteenveto, yönumero ja loppu

- Yönumero näkyy:
  - peliruudussa oikeassa yläkulmassa pienessä kilvessä `YO 1/3`
    (sama tyyli kuin huoneen nimessä);
  - huoltokirjan, ilmoituksen, tilausnäkymän ja asentajailmoituksen
    vasemmassa yläkulmassa `YO 1/3`;
  - yhteenvedon otsikossa `YOVUORON YHTEENVETO - YO 1/3`.
- Tehtävälistassa ja huoltokirjassa edelliseltä yöltä jatkuva tehtävä
  merkitään tekstillä `JATKUU EDELTA YOLTA` (huoltokirjassa oma rivi,
  tehtävälistassa lyhyt merkintä tilan yhteydessä). Merkintä
  tarkistetaan kuvista, ettei se mene päällekkäin muun tekstin
  kanssa.
- Yhteenveto öinä 1–2: alareunassa `ENTER = SEURAAVA YO   ESC =
  LOPETA`. Enter aloittaa seuraavan yön. Esc palaa DOSiin ja
  viimeisin tallennus (yön alku tai oma tallennus) jää voimaan.
- Yö 3: yhteenveto kuten ennen, alareunassa `ENTER = LOPPUSUMMAUS
  ESC = LOPETA`. Enter avaa loppuyhteenvedon `URAN YHTEENVETO`,
  jossa on:
  - `PALVELIT 3 YOTA`
  - `TEHTAVIA HOIDETTU x / 18`
  - `RAHAA KAYTETTY y EUR`
  - `BUDJETTIA JALJELLA z EUR`
  - sanallinen arvio koko kampanjasta
  - `ENTER = LOPETA PELI`
- Kun loppuyhteenveto kuitataan, tallennus poistetaan
  (`save_clear()`), äänet sammutetaan ja palataan DOSiin
  tekstinäyttöön kuten nyt.
- Jos peli lopetetaan Escillä yö 3:n yhteenvedosta, tallennus jää
  voimaan, joten yön 3 voi pelata uudelleen viimeisimmästä
  tallennuksesta.

### Rajaukset

- Väsymys (kunto) jätetään pois.
- Ei uusia huoneita eikä työkaluja. Öiden 2–3 uudet viat U1–U8
  toteutetaan (neljä kummallekin yölle); muita uusia vikoja
  (esimerkiksi johdotus- ja paineanturiviat) ei lisätä tässä
  vaiheessa.
- Tallennus tehdään peliruudusta Esc-valikon kautta. Avaamattomat
  ilmoitukset ja asentajailmoitukset säilyvät tallennuksessa ja
  näytetään latauksen jälkeen.
- Ei useita tallennuspaikkoja eikä tallennuksen nimeämistä.

## Testaus ja kuvat

### 0.16.0 (toteutettu)

- Toteutus: 0.16.0 tehtiin 2026-12-23. Testit tulostavat
  `TEST save=1` ja `TEST OK`, kuvia on 45. Suunnitelman kuvat
  SHOT31 ja SHOT32 siirtyivät kuviksi SHOT44 ja SHOT45, koska
  versio 0.15.0 käytti jo kuvat 31–43 (koko talo). Lopullinen
  kuvajako on SHOT44 (aloitusvalikko tallennuksen kanssa) ja SHOT45
  (Esc-valikko tallennusviestillä). Tarkistetut kuvat: SHOT30,
  SHOT44 ja SHOT45. Makefile siirtyi medium-malliin (-mm), koska
  koodi ylitti small-mallin 64 kt:n rajan.
- `HUOLTO.EXE test`: uusi rivi `TEST save=1`. Testit käyttävät
  tiedostoa `HUOLTO.TST` ja poistavat sen lopuksi.
  - Tallennus ja lataus: aseta peliin osittainen tila (aika, patteri
    korjattu, lämpömittari, kirjaus, tilaus, budjetti, huone ja
    sijainti), tallenna, nollaa tila ja lataa. Tarkista kaikki
    palautuneet arvot sekä se, että tiedostossa on `DEFS 0 1 2 3 4 5`
    ja yhdeksän `HEAT`-arvoa.
  - Puuttuva tiedosto: `save_load()` palauttaa 0 eikä muuta tilaa.
  - Rikkinäinen tiedosto (väärä otsikko, tuntematon rivi, puuttuva
    `END`, arvo väärällä välillä, puuttuva `DEFS`-rivi, vikakoodi
    väärällä välillä tai kahteen kertaan, `HEAT`-rivin anturitila 3):
    hylätään eikä tila muutu.
  - `save_valid()` on 0 ilman tallennusta ja 1 ehjän tallennuksen
    kanssa; `save_clear()` poistaa tiedoston.
  - Tallennuksen kirjoitusvirhe: aseta tiedostonimeksi kelvoton
    polku (esim. `EI_OLE\HUOLTO.SAV`), `save_game()` palauttaa 0
    eikä olemassa oleva tallennus muutu.
  - Uusi peli ja lataus: `world_reset()` nollaa työkalukärryn ja
    inventaarion; tallennettu tila palauttaa kärryn käytön ja
    lämpömittarin.
- `HUOLTO.EXE shots`: SHOT30 päivitettiin (Esc-valikko, jossa nyt
  JATKA, TALLENNA PELI ja LOPETA). Uudet kuvat ovat SHOT44
  (aloitusvalikko, tallennus olemassa, JATKA PELIA näkyvissä) ja
  SHOT45 (Esc-valikko, jossa TALLENNA PELI ja tallennusviesti).
  Suunnitelmassa olleet SHOT31 ja SHOT32 siirtyivät, koska 0.15.0
  käytti kuvat SHOT31–SHOT43. Kuvia on yhteensä 45.
- Tarkistettavat kuvat: SHOT30, SHOT44 ja SHOT45.
- Käsin DOSBoxissa: tallenna Esc-valikosta, lopeta, käynnistä
  uudelleen ja jatka tallennuksesta. Varmista, että `HUOLTO.SAV`
  syntyy pelin kansioon.

### 0.17.0 (toteutettu 2026-12-23)

Toteutunut: 15 moduulia (myös script.obj), TEST OK (uusi rivi
`TEST nights=1`), SHOTS OK (57 kuvaa) ja skriptattu pelitestaus
(SMOKE.TXT ja LOAD.TXT, RESULT OK). Kuvat SHOT44, SHOT46–SHOT57 ja
skriptikuvat tarkistettiin. Alla suunnitelman testit ja toteutuksen
lisäykset.

- `HUOLTO.EXE test`: uusi rivi `TEST nights=1`.
  - Yön päättäminen: yö 1, jossa osa tehtävistä on hoidettu, osa
    kesken (kirjaus säilyy) ja yksi tilaus kesken. Aja kello loppuun
    ja `shift_finish_night()`. Tarkista: aktiivinen tilaus on
    HOIDETTU, `handled_total` ja `spent_total` kasvoivat oikein ja
    toinen kutsu ei kasvata lukuja (idempotenttisuus). Myös yö 3:n
    päättäminen päivittää kokonaisluvut ennen loppuyhteenvetoa;
    `shift_is_last_night()` on tosi ja `shift_next_night()`
    palauttaa 0.
  - Yönvaihto: kutsu `shift_finish_night()` ja `shift_next_night()`.
    Tarkista: yönumero 2, aika 0, budjetti (esim. 100 + 1000 =
    1100), `shift_budget_start()` on 1000 ja
    `shift_budget_available()` 1100, korjatut viat taas päällä ja
    tehtävät uusia, kesken jäänyt tehtävä ja kirjaus säilyvät
    (`carried = 1`, `report_acked = 1`, saapunut heti), päivällä
    valmistunut tilaus on HOIDETTU ja sen vika palaa uutena
    tehtävänä, pumpun ajastus 240. Tuoreen yön 2 mallipohja on
    `6 7 10 3 4 12`: U1, U2, U5 ja U7 uusina tehtävinä sekä vanhat
    menoanturi ja ulkoanturi paikoissa 3 ja 4. Jos osa tehtävistä
    siirtyy, siirretyt paikat säilyttävät vanhan vikatyypin ja
    tehtävänsä (esim. siirretty patteriventtiili paikassa 0 pysyy
    patteriventtiilinä eikä muutu U1:ksi), ja vain vapautuneet paikat
    saavat uudet viat. Testi tarkistaa sekä siirretyn yhdistelmän
    että tuoreen mallipohjan ja U2:n otsikon, hinnan, työajan,
    kirjaukset ja ilmoitusajan 22:30.
  - Yö 3: kun kaikki yön 2 tehtävät on hoidettu ja siirrytään yöhön
    3, tuore mallipohja on `0 11 2 13 8 9` (vanha patteriventtiili,
    U6, vanha pumpun kolina, U8, U3 ja U4; hinnat 150 + 150 + 250 +
    200 + 140 + 110 = 1000 €). Siirretty paikka säilyttää edellisen
    vikatyypin myös silloin, kun uuden yön mallipohjassa samassa
    paikassa on eri vikatyyppi. `shift_is_last_night()` on tosi ja
    `shift_next_night()` palauttaa 0.
  - Uudet viat erikseen (heating.c):
    - U1: `heating_set_valve_stuck(1)` -> auto TAVOITE 42 C, MENOVESI
      22 C, PALUUVESI 22 C, VENTTIILI 0 %, todellinen meno/paluu
      22/22 C, teho 0 kW, virtaus 0. Kun vika poistetaan, meno 42 C,
      paluu 38 C, venttiili 9 %.
    - U2: `heating_set_return_sensor_fault(1)` -> auto TAVOITE 35 C,
      MENOVESI 35 C, PALUUVESI 45 C, VENTTIILI 15 %, todellinen meno
      35 C ja paluu 31 C, teho 50 kW, virtaus 1.1 m3/h. Kun vika
      poistetaan, TAVOITE 42 C, PALUUVESI 38 C, meno 42 C ja paluu
      38 C.
    - U3: `heating_set_outdoor_sensor_mode(2)` -> auto ULKOLAMPO -25 C,
      TAVOITE 58 C, MENOVESI 58 C, PALUUVESI 54 C, VENTTIILI 9 %;
      todellinen meno/paluu 58/54 C ja patterin pinta 56 C. Vanha
      ulkoanturivika (+10 C) toimii ennallaan.
    - U4: `heating_set_dhw_sensor_mode(2)` -> auto
      `heating_auto_dhw_temp()` 22 C, todellinen
      `heating_dhw_temp()` 75 C, tavoitearvo 58 C; lämmitysverkko
      42/38 C. Vanha käyttövesivika (58 C, todellinen 22 C) toimii
      ennallaan.
  - U5–U8 erikseen (heating.c): U5 pumppu seisoo -> meno/paluu
    22/22 C, teho 0, virtaus 0, venttiili 69 %; käynnistys palauttaa
    42/38 C. U6 paluuveden anturi 25 C -> TAVOITE 55 C, meno/paluu
    55/51 C, venttiili 9 %, patterin pinta 53 C. U7 käyttövesianturi
    45 C -> todellinen vesi 75 C. U8 menoanturi 60 C -> venttiili
    0 %, todellinen meno/paluu 22/22 C, teho 0. Lisäksi tallennus ja
    lataus anturitiloilla 2 ja 3 (HEAT-rivi) sekä kaikkien 18 tehtävän
    tuore kampanja (6 + 6 + 6 hoidettua, arvosana KOLME YOTA HOIDETTU
    ERINOMAISESTI).
  - Uusien tehtävien kirjaukset ja tilaukset: lyhyt kirjaus ei kelpaa
    vianrajaukseksi, tarkka kelpaa, ja ammattilaisen valmistuminen
    poistaa oikean vian (U1–U8). U5:n pelaajakorjaus pumpun paneelista
    muuttaa tehtävän VALMIS-tilaan ja sallii lyhyen kirjauksen.
  - Kellon jatkuminen: odota yli sekunti ennen `shift_next_night()`-
    kutsua ja varmista, että uusi yö alkaa ajasta 0 eikä
    `shift_tick()` hyppäytä kelloa (`last_real` asetetaan uudelleen).
  - Usean yön tallennus: tallenna yön 2 tila (uudet vikatyypit ja
    esim. U2 päällä), lataa ja varmista yönumero, vikatyypit
    (`DEFS`), siirretyt tehtävät, viat ja budjetti.
  - 0.16.0:n tallennus (NIGHT 1) luetaan yön 1 tilana.
  - Vanhat testit (yön 1 alku, kuusi vikaa, budjetti 1000 €) toimivat
    ennallaan oletusbudjetilla.
- `HUOLTO.EXE shots`: 57 kuvaa (uudet SHOT44 ja SHOT46–SHOT57;
  SHOT44 aloitusvalikko JATKA PELIA (YO 1/3) -rivillä). SHOT46 yön 2
  tehtävälista siirretyillä tehtävillä ja `YO 2/3`; SHOT47 yön 2
  huoltokirja ja `JATKUU EDELTA YOLTA`; SHOT48–SHOT51 U1–U4:n
  mittarinäkymät; SHOT52 `URAN YHTEENVETO`; SHOT53 yön 2 tuore
  mallipohja 6 7 10 3 4 12; SHOT54 U5, SHOT55 U6, SHOT56 U7 ja
  SHOT57 U8. Kuvat SHOT44, SHOT46–SHOT57 tarkistettiin silmin.
- Skriptattu pelitestaus (ks. [AI-testaus](ai-testaus.md)): SMOKE.TXT
  ja LOAD.TXT ajettiin DOSBox-Stagingissa RESULT OK. Skripti kulki
  aloitusvalikon, uuden pelin, puhelinilmoituksen, liikkumisen ovelle,
  oven kellariin, tehtävälistan, huoltokirjan, Esc-valikon
  tallennuksen, lopetuksen ja tallennuksen latauksen. Skriptitilassa
  seinäkello ei juokse, vaan aikaa siirretään ADVANCE-komennolla.
- Käsin DOSBoxissa: pelaa yö 1 loppuun (F:llä nopeasti), jatka
  yöhön 2, tarkista siirtyneet tehtävät ja budjetti, tallenna ja
  lataa kesken yön, pelaa yö 3 loppuun ja tarkista loppuyhteenveto.
- Koko pelin vapaata pelaamista, hiiren kaltaista valintalogiikkaa ja
  äänten kuuntelua ei voi testata automaattisesti; ne pyydetään
  käyttäjää kokeilemaan pelaamalla.

## Tiedostot, joihin tulee muutoksia

- Uusi (0.16.0): `HUOLTOMIES/src/save.c` ja `save.h`.
- Uusi (0.17.0): `HUOLTOMIES/src/script.c` ja `script.h`,
  `HUOLTOMIES/scripts/SMOKE.TXT` ja `LOAD.TXT`, `muistiot/ai-testaus.md`.
- `shift.c/h`: vikatyyppien määritystaulukko (0–13), yökohtaiset
  tehtäväpaikkamallipohjat, yönumero, siirretyt tehtävät,
  budjettimalli, kokonaisluvut, `shift_next_night()` ja
  tilannekuvat.
- `heating.c/h`: tilannekuvat, patteriventtiilin tilan asetus,
  paluuveden anturin vika sekä ulko- ja käyttövesianturin tilat
  (0/1/2) ja paluuveden rajoitus `heating_update()`-funktiossa.
- `world.c/h`: `world_reset()` ja tilannekuvat.
- `player.c/h`: `player_place()`.
- `main.c`: aloitusvalikko, Esc-valikko, pelisilmukan jako
  funktioihin, yönvaihto, automaattitallennus, testit, kuvat ja
  `GAME_VERSION`.
- `shift_view.c/h`: yönumero näkymiin, siirretyn tehtävän merkintä,
  yhteenvedon alatteksti ja loppuyhteenveto.
- `ui.c/h`: tarvittaessa yhteinen apu yönumerokilvelle.
- `Makefile`: `build/save.obj`.
- `README.TXT`, `VERSIOHISTORIA.TXT`, `PROJEKTI.md`,
  `SEURAAVA_AGENTTI.md`, `muistiot/useampi-yo.md`,
  `muistiot/tekniikka.md`, `muistiot/jatkokehitys.md` ja
  tarvittaessa `muistiot/mvp.md`.

## Versio 0.20.0: neljäs yö ja seitsemäs tehtäväpaikka (toteutettu 2026-12-24)

Käyttäjä valitsi 2026-12-24 kaikki kymmenen kehitysideaa
("Toteuta kaikki"). Useampi yö laajeni neljään yöhön:

- `SHIFT_NIGHTS` 4, `SHIFT_TASK_COUNT` 7, `SHIFT_CAMPAIGN_TASKS` 25.
  Yö 4:n mallipohja on `14 15 16 17 18 19 20`; yöillä 1–3 paikka 7
  on tyhjä (`-1`). Yö 1: `0 1 2 3 4 5 -1`, yö 2: `6 7 10 3 4 12 -1`,
  yö 3: `0 11 2 13 8 9 -1`.
- Vikatyypit 14–20:
  14 PATTERIVENTTIILI VUOTAA (ASUNTO 12), klo 22:00, KIIREELLINEN,
  HYSTERINEN, LVI 150 €/60 min; itse suljettava patterin paneelista
  (5 min).
  15 PATTERIT OVAT HAALEITA (ASUNTO 7), klo 22:20, NORMAALI,
  VALINPITAMATON, LVI 190 €/60 min; paineanturin vika: automaatio
  0.7 bar + hälytys, mittari 1.4 bar, verkko kylmä.
  16 PUMPPU SEISOO -HALYTYS (ETAVALVONTA), klo 22:40, KIIREELLINEN,
  JARJESTELMA, LVI 150 €/45 min; virtauskytkimen vika: pumppu käy ja
  patterit lämpimiä, automaatio näyttää pysähdyksen.
  17 PATTERIT OVAT KYLMIA (ASUNTO 3), klo 23:00, KIIREELLINEN,
  IKAANTYNYT, AUTOMAATIO 170 €/60 min; menoanturin johdinvika:
  automaatio 0 C, mittari 22 C; yleismittari näyttää piirin auki.
  18 PATTERIT OVAT KYLMIA (ASUNTO 9), klo 23:20, NORMAALI,
  IKAANTYNYT, AUTOMAATIO 160 €/45 min (turha); aiheeton ilmoitus:
  ei vikaa, kirjaus (lyhyt tai tarkka) sulkee tehtävän.
  19 ILMA TUNTUU TUKEVALTA (ASUNTO 6), klo 23:40, NORMAALI,
  VALINPITAMATON, LVI 180 €/60 min; IV-suodatin tukossa (paine-ero
  240 Pa), vaihda itse ilmanvaihtokonehuoneessa (10 min).
  20 PATTERIT OVAT KYLMIA (ASUNTO 2), klo 00:00, KIIREELLINEN,
  VALINPITAMATON, LVI 220 €/75 min; moottorinsuoja lauennut, palauta
  itse sähköpääkeskuksessa (5 min).
- Paheneminen: seuraavalle yölle siirtyvä tehtävä saa worsened-
  merkinnän, tilaus maksaa +50 € ja huomiot kertovat siitä.
- Tallennus: HUOLTO-SAVE 2, kolme tallennuspaikkaa (HUOLTO.SAV,
  HUOLTO1.SAV, HUOLTO2.SAV), varmuuskopio *.BAK, v1-tallennusten
  luku. Uudet rivit: BESTNIGHT, DIFFICULTY, WORSE (7 arvoa), AUDIO,
  IV; TASK-rivejä 7 ja DEFS 0–20.
- Testattu: 18 moduulia, 0 varoitusta, TEST OK (`TEST nights=1`,
  `TEST extra=1 tools=1 diff=1 worse=1 save2=1 stats=1`), SHOTS OK
  (68 kuvaa), SMOKE.TXT 16/16 ja LOAD.TXT 8/8 RESULT OK.

## Versio 0.21.0: viides yö ja tallennus v3 (toteutettu 2026-12-24)

Käyttäjä hyväksyi kaikki jatkokehitys.md:n osion 5 ideat ja lisäsi
IV-koneen sähköviat (palanut sulake, hajonnut kontaktori).

- `SHIFT_NIGHTS` 5, `SHIFT_CAMPAIGN_TASKS` 32, `SHIFT_DEF_COUNT` 28.
  Yö 5:n mallipohja on `21 22 23 24 25 26 27`:
  21 IV-koneen sulake F1 palanut (asunto 5, SAHKOMIES 190 €/60 min;
  vaihda itse 5 min, fani pysähtyy),
  22 IV-koneen kontaktori rikki (asunto 11, SAHKOMIES 240 €/75 min;
  ei itse korjattava, fani pysähtyy),
  23 lämmitysverkon sihti tukossa (asunto 1, LVI 160 €/45 min;
  puhdista itse 10 min, virtaus ja teho 50 %),
  24 IV:n paine-eroanturin letku irti (asunto 7, LVI 140 €/45 min;
  kiinnitä itse 5 min; automaatio 240 Pa, todellinen 80 Pa),
  25 asunnon 4 vesivuoto/pääventtiili (HYSTERINEN, LVI 200 €/60 min;
  sulje pääventtiili itse 5 min),
  26 asukkaan oma patteriventtiili kiinni asunnossa 6 (ASUKAS ITSE,
  LVI 120 €/45 min; avaa itse 5 min),
  27 naapurin aiheeton ilmoitus asunnosta 10 (NAAPURI, LVI 130 €/
  45 min; kirjaus sulkee; soitto uudelleen 15 min kuluttua).
- Uudet kohteet: 22 LAMMITYKSEN SIHTI (lämmönjakohuone) ja 23
  ASUNNON PAANEVENTTIILI (asunto 4). IV-paneelista vaihdetaan sulake,
  kiinnitetään letku ja vaihdetaan suodatin; kontaktori vaatii
  sähkömiehen. Yleismittari (M paneelissa) kertoo IV-huoneessa
  sulakkeen tai kontaktorin tilan.
- Vakavat viat 21, 22 ja 25 (sekä vanhat 9, 12, 14): pelkkä kirjaus ei
  riitä, ja hoitamaton aiheuttaa yön lopussa lisälaskun (IV-katko
  60 €, asunnon vesivuoto 200 €).
- Ilmoitusajat: siemen (SEED) valitaan uudessa pelissä kellosta,
  skriptitilassa 4242; siemen 0 = vanhat ajat. Harjoittelutila:
  aloitusyö 1-5, vain yö 1 lisää tilastoihin. Tallennus HUOLTO-SAVE 3
  (lukee v1/v2/v3), tallennuspaikan valikossa yö, vaikeustaso, kello
  ja budjetti (save_slot_info).
- Testattu: 18 moduulia, 0 varoitusta, TEST OK, SHOTS OK (81 kuvaa),
  SMOKE.TXT 24/24 ja LOAD.TXT 10/10 RESULT OK.

## Versio 0.22.0: kuudes yö, anturivikojen vaihe 3 ja karttanäkymä
## (toteutettu 2026-12-24)

Käyttäjä valitsi 2026-12-24 aiemmasta prioriteettilistasta kohdat 2
(anturivikojen vaihe 3) ja 3 (karttanäkymä). Koska uudet viat
(28–30) jakavat tilamuuttujia aiempien vikojen kanssa, ne sijoitettiin
uudelle kuudennelle yölle.

- `SHIFT_NIGHTS` 6, `SHIFT_CAMPAIGN_TASKS` 39, `SHIFT_DEF_COUNT` 31.
  Yö 6:n mallipohja on `28 29 30 0 10 23 27`:
  28 paluuveden anturin johdinvika (asunto 8, AUTOMAATIOASENTAJA
  150 €/60 min),
  29 IV:n paine-eroanturi viallinen (asunto 9, LVI 140 €/45 min),
  30 paineanturi piilottaa matalan paineen (asunto 2, LVI 190 €/
  90 min),
  0 patteriventtiili kiinni (asunto 12, itse 5 min),
  10 pumppu seisoo (asunto 4, itse 5 min),
  23 lämmitysverkon sihti tukossa (asunto 1, itse 10 min),
  27 naapurin aiheeton ilmoitus (asunto 10).
- Ilmoitusajat siemenellä 0: 40, 80, 100, 0, 45, 40 ja 120 min.
  Pro-hinnat yhteensä 480 € (150 + 140 + 190).
- Tallennus HUOLTO-SAVE 4: IV-rivillä viides kenttä
  (`pressure_sensor_fault`) ja PLAYER-rivin jälkeen VISITED-rivi
  (käytyjen huoneiden maski). Lukee v1–v4.
- Karttanäkymä: uusi moduuli floormap.c/floormap.h, P-näppäin
  (myös Esc-valikon ohjeissa ja H-ohjeruudussa). Kerrospiirros:
  3., 2. ja 1. krs, kellari ja piha; käydyt huoneet värillisinä
  nimineen, käymättömät `?`-laatikoina; oma huone keltaisella
  reunalla ja tekstillä OLET TASSA; porrashuoneissa PORTAAT;
  avoimien tehtävien numerot huoneissaan. Käydyt huoneet
  tallentuvat VISITED-riville, ja uusi peli aloittaa tyhjällä
  kartalla (alkuhuone merkitään käydyksi).
- Testattu: 19 moduulia, 0 varoitusta, TEST OK, SHOTS OK (87 kuvaa),
  SMOKE.TXT 25/25 ja LOAD.TXT 11/11 RESULT OK.

## Valinnat ja vahvistus

Käyttäjä valitsi 2026-12-23: 3 yötä, 1000 €/yö siirtyvällä säästöllä,
automaattinen tallennus yön alussa + TALLENNA PELI Esc-valikosta,
uusia vikoja öihin 2 ja 3 sekä väsymys pois.

Agentti päätti 2026-12-23 toteuttaa 0.17.0:n itsenäisesti ja
laajensi uudet viat käyttäjän pyynnöstä kahdeksaan (U1–U8, neljä
kummallekin yölle). Toteutus on valmis ja testattu; käyttäjä voi
testata pelaamalla ja antaa palautetta.

## Muutosloki

- 2026-12-23: Suunnitelma kirjoitettu: 0.16.0 tallennus ja lataus,
  0.17.0 useampi yö. Odottaa käyttäjän valintoja ennen toteutusta.
- 2026-12-23: Käyttäjän valinnat kirjattu (3 yötä, 1000 €/yö
  siirtyvällä säästöllä, automaattinen + manuaalinen tallennus, uusia
  vikoja öille 2 ja 3, ei väsymystä). Suunnitelmaan lisätty
  tehtäväpaikkakohtaiset yömallipohjat, vikatyypit 0–9 (laajennettu
  myöhemmin 0–13), uusien vikojen ehdotus U1–U4 (laajennettu
  myöhemmin U1–U8), DEFS- ja HEAT-rivien päivitys
  tallennusmuotoon sekä päivitetyt testit ja kuvat. Odottaa uusien
  vikojen vahvistusta.
- 2026-12-23: Versio 0.15.0 käytettiin koko talon rakentamiseen, joten
  tallennus ja lataus siirrettiin versioon 0.16.0 ja usean yön
  kampanja versioon 0.17.0. Suunnitelman sisältö pysyy ennallaan.
- 2026-12-23: Versio 0.16.0 (tallennus ja lataus) toteutettu:
  save.c/save.h, HUOLTO.SAV (HUOLTO-SAVE 1), aloitusvalikko,
  Esc-valikon TALLENNA PELI, automaattitallennus, vahvistus ja
  tallennuksen poisto yhteenvedon jälkeen. Tilannekuvat shift-,
  heating-, world- ja player-moduuleihin; heating.c:ssä myös
  paluuveden anturivika ja anturitilat 0/1/2. Tallennuksen
  kirjoitusvirhe ei muuta vanhaa tallennusta, ja rikkinäinen
  tallennus hylätään muuttamatta nykyistä tilaa. Testattu:
  Open Watcom 14 moduulia (medium-malli -mm), TEST OK (uusi rivi
  "TEST save=1"), SHOTS OK (45 kuvaa; SHOT30, SHOT44 ja SHOT45
  tarkistettu). Öiden 2–3 vikojen ehdotus odottaa yhä käyttäjän
  vahvistusta 0.17.0:aa varten.
- 2026-12-23: 0.17.0 (usean yön kampanja) toteutettu agentin
  päätöksellä. Käyttäjä pyysi lisää uusia vikoja uusille öille,
  joten öiden 2 ja 3 mallipohjat ovat nyt `6 7 10 3 4 12` ja
  `0 11 2 13 8 9`: neljä uutta vikaa kummallakin yöllä (U1–U8).
  Uusina: U5 pumppu pysähtynyt (pelaaja voi käynnistää paneelista),
  U6 paluuveden anturi 25 C (tavoite 55 C), U7 käyttövesianturi
  45 C / vesi 75 C ja U8 menoanturi 60 C. heating.c:n anturitilat
  laajennettiin (meno 0–2, paluu 0–2, käyttövesi 0–3); tallennuksen
  HEAT-rivi ja DEFS (0–13) päivitettiin. U2 siirrettiin yön 2
  paikkaan 1 ja sen ilmoitusaika on 22:30. Testattu: 15 moduulia,
  TEST OK (`TEST nights=1`), SHOTS OK (57 kuvaa), skriptit SMOKE.TXT
  ja LOAD.TXT RESULT OK (skriptitilassa seinäkello pysäytetty,
  ADVANCE-komento). Kuvat SHOT44, SHOT46–SHOT57 ja skriptikuvat
  tarkistettiin.
- 2026-12-24: Versio 0.20.0 toteutettu: neljäs yö (mallipohja
  14 15 16 17 18 19 20), seitsemäs tehtäväpaikka, 25 tehtävää,
  vikatyypit 14–20, itse korjattavat viat, pahentuminen, tallennus
  HUOLTO-SAVE 2, kolme tallennuspaikkaa ja varmuuskopio. Testattu:
  TEST OK, SHOTS OK (68 kuvaa), SMOKE.TXT 16/16 ja LOAD.TXT 8/8
  RESULT OK. Ks. README.TXT ja VERSIOHISTORIA.TXT.
- 2026-12-24: Versio 0.21.0 toteutettu: viides yö (mallipohja
  21 22 23 24 25 26 27), vikatyypit 21-27 (IV-sulake, IV-kontaktori,
  lämmityksen sihti, IV:n anturin letku, asunnon vesivuoto, asukkaan
  oma venttiili, naapurin ilmoitus), vakavien vikojen seuraukset,
  siemenpohjaiset ilmoitusajat, sää, tallennus HUOLTO-SAVE 3,
  harjoittelutila, tilastoruutu ja historia, tallennuspaikan tiedot,
  sijaintivihje, äänenvoimakkuus ja taustaäänet. Testattu: TEST OK,
  SHOTS OK (81 kuvaa), SMOKE.TXT 24/24 ja LOAD.TXT 10/10 RESULT OK.
  Ks. README.TXT ja VERSIOHISTORIA.TXT.
- 2026-12-24: Versio 0.22.0 toteutettu: kuudes yö (mallipohja
  28 29 30 0 10 23 27), vikatyypit 28–30 (paluuveden anturin
  johdinvika, IV:n paine-eroanturi viallinen, paineanturi piilottaa
  matalan paineen), karttanäkymä (P, floormap.c/h), tallennus
  HUOLTO-SAVE 4 (IV:n viides kenttä ja VISITED-rivi), uudet testit
  ja kuvat. Testattu: 19 moduulia, 0 varoitusta, TEST OK, SHOTS OK
  (87 kuvaa), SMOKE.TXT 25/25 ja LOAD.TXT 11/11 RESULT OK.
  Ks. README.TXT ja VERSIOHISTORIA.TXT.

- 2026-12-24: Versio 0.23.0 toteutettu: seitsemas yo (mallipohja
  31 32 33 34 35 0 23, vikatyypit 31-35, kampanja 46 tehtavaa),
  tyokaveri apuun (A, 90 EUR, saapuu 50 min, raja 2/1/1),
  paivystyshaasteet (KOYHA YO, PUHDAS POYTA, KOKO KAMPANJA),
  aamun palaute, yoraportit ja paivakirja (J), tallennus
  HUOLTO-SAVE 6 (CHALLENGE, NREPORTS/NREPORT, COLLEAGUE/COL,
  HEAT 19 ja WORLD 6 kenttaa; lukee v1-v6) ja tilastot
  HUOLTO-STATS 3 (vaikeustaso, yot, paivamaara ja haaste).
  Testattu: 0 varoitusta, TEST OK (TEST v23=1), SHOTS OK (87
  kuvaa), SMOKE 25/25 ja LOAD 11/11 RESULT OK. Ks. README.TXT ja
  VERSIOHISTORIA.TXT.
