# Tallennus ja useampi yö – suunnitelma

Tila: suunniteltu 2026-12-23. Suunnitelma odottaa käyttäjän valintoja
ennen toteutusta (ks. Avoimet valinnat). Toteutus tehdään kahdessa
versiossa: 0.15.0 (tallennus ja lataus) ja 0.16.0 (useampi yö).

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
- Tässä vaiheessa ei lisätä uusia vikatyypejä, sääntöjä tai
  väsymystä. Uudet viat ovat myöhempi vaihe (anturiviat vaihe 3).
- Peli ei huijaa eikä käytä satunnaislukuja. Tallennus sisältää vain
  pelin tilan.
- Rikkinäinen tai vanhentunut tallennus ei saa kaataa peliä eikä
  muuttaa nykyistä tilaa. Tila otetaan käyttöön vasta, kun koko
  tiedosto on luettu ja tarkistettu.

## Suositellut valinnat

Nämä ovat agentin ehdotukset. Käyttäjältä kysytään vahvistus ennen
toteutusta (ks. Avoimet valinnat).

- Kolme yötä samassa talossa (Yö 1/3, 2/3 ja 3/3).
- Huoltobudjetti: jokainen yö tuo 1000 € lisää ja käyttämättä jäänyt
  raha siirtyy seuraavalle yölle. Yön 1 luvut pysyvät ennallaan.
- Tallennus: automaattinen tallennus jokaisen yön alussa ja erillinen
  TALLENNA PELI Esc-valikossa.
- Öinä 2–3 samat kuusi vikaa ja tehtävää uusina ilmoituksina. Kesken
  jääneet tehtävät jatkuvat kirjauksineen; korjatut viat palaavat
  uusina ilmoituksina.
- Pelaajan väsymys (kunto) jätetään pois.

## Vaihe 0.15.0: tallennus ja lataus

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
| shift.c | yönumero, kulunut aika, pumpun seuraava pysähdys, kuuden tehtävän kirjaukset, kuittaukset, tilaukset ja ajat, budjetit, kokonaisluvut ja siirretyt tehtävät |
| heating.c | vikakytkimet (pumppu seis, pumpun kolina, painevika, säätöventtiili jumissa, kolme anturivikaa) ja patteriventtiilin tila |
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
TASK 0 -1 1 0 -1 -1 0 0 0
TASK 1 -1 1 0 -1 -1 0 0 0
TASK 2 -1 1 0 -1 -1 0 0 0
TASK 3 -1 1 0 -1 -1 0 0 0
TASK 4 -1 1 0 -1 -1 0 0 0
TASK 5 -1 1 0 -1 -1 0 0 0
HEAT 0 1 1 0 1 1 1 0
WORLD 1 1
PLAYER 0 68 68 2
END
```

- `TASK i <log_opt> <report_acked> <order_state> <order_arrive>
  <order_finish> <order_price> <pro_event_pending> <carried>`.
  Kuusi riviä (i = 0..5).
- `HEAT <pump_stopped> <pump_noise_fault> <pressure_fault>
  <valve_stuck> <supply_sensor_fault> <outdoor_sensor_fault>
  <dhw_sensor_fault> <radiator_valve_open>`.
- `WORLD <cart_used> <has_thermometer>`.
- `PLAYER <room> <x> <y> <dir>`.
- Versio 1 sisältää jo kaikki 0.16.0:n kentät. Versiossa 0.15.0
  yönumero on 1, `HANDLED_TOTAL` on 0 ja `carried` on 0. Versiossa
  0.16.0 samat kentät ovat käytössä sellaisenaan, ja 0.15.0:n
  tallennus luetaan yön 1 tilana.
- Tarkistukset: otsikko ja versio, `END`-rivi ja arvot sallituilla
  väleillä. `NIGHT` 1–3 (eli 1–`SHIFT_NIGHTS`), `ELAPSED` 0–479,
  `PUMP_STOP` 0–30000, budjetit 0–100000 ja `HANDLED_TOTAL` 0–18.
  Tehtävä­rivillä `log_opt` -1/0/1,
  `report_acked`/`pro_event_pending`/`carried` 0/1, `order_state`
  0–2, `order_arrive`/`order_finish` -1–30000 ja `order_price`
  0–1000. `HEAT`- ja `WORLD`-arvot 0/1, `PLAYER`-huone 0–2,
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
  `heating_set_state()`. Lisäksi `heating_set_radiator_valve_open(int)`
  patteriventtiilin tilan palauttamiseen ja uuden yön vikaan.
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
    0.16.0:ssa perässä yönumero, esim. `JATKA PELIÄ (YO 2/3)`)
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
- Automaattinen tallennus: uuden pelin alussa ja (0.16.0:ssa)
  jokaisen uuden yön alussa. Jos automaattinen tallennus
  epäonnistuu, näytetään ilmoitus peliruudun päällä: "TALLENNUS
  EPAONNISTUI. TARKISTA LEVY JA KANSIO. ENTER = JATKA". Peli jatkaa
  vasta Enterin jälkeen.
- Yhteenveto ja pelin päätös toimivat 0.15.0:ssa kuten ennenkin.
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

## Vaihe 0.16.0: useampi yö

### Kampanja

- Oletus: kolme yötä samassa talossa: `YO 1/3`, `YO 2/3` ja
  `YO 3/3`. Yömäärä on vakio `SHIFT_NIGHTS` (3), jota voi muuttaa
  yhdestä paikasta.
- Jokainen yö on kello 22:00–06:00 ja sisältää kuusi tehtävää.
  Tehtävien nimet, ilmoitusajat, hinnat ja työajat ovat ennallaan
  (ks. [Anturiviat](anturiviat.md) ja shift.c).
- Yönvaihto tapahtuu vasta, kun pelaaja kuittaa yhteenvedon
  Enterillä. Esc yhteenvedossa lopettaa pelin DOSiin.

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
3. Jokaiselle kuudelle tehtävälle:
   - Jos vika on yhä päällä (tehtävä AVOIN, KIRJATTU tai
     LUOVUTETTU): vika ja tehtävä jatkuvat. Kirjaus ja tila
     säilyvät, `report_acked = 1` (uutta puhelinsoittoa ei tule) ja
     `carried = 1`. Tehtävä lasketaan saapuneeksi heti yön alussa,
     vaikka sen alkuperäinen ilmoitusaika olisi myöhemmin.
   - Jos vika on korjattu (VALMIS tai HOIDETTU, mukaan lukien
     päivällä valmistunut tilaus): tehtävä nollataan uudeksi (AVOIN,
     ei kirjausta, ei kuittausta, ei tilausta, `carried = 0`) ja
     vastaava vika asetetaan uudelleen päälle. Näin uusi ilmoitus
     tulee omalla ilmoitusajallaan.
     - Tehtävä 0: patteriventtiili suljetaan
       (`heating_set_radiator_valve_open(0)`).
     - Tehtävä 1: `heating_set_pressure_fault(1)`.
     - Tehtävä 2: `heating_set_pump_noise(1)`, pumppu käyntiin
       (`heating_set_pump_stopped(0)`), seuraava pysähdys 240 min
       (kello 02:00).
     - Tehtävät 3–5: vastaava anturivika päälle.
4. Pumpun ajastus: jos pumppuvika jatkuu ja pumppu käy,
   `next_pump_stop = 240` (kello 02:00). Jos pumppu on
   seisahtuneena, `next_pump_stop = NO_MORE_STOP`; uudelleen
   käynnistyksen jälkeen pysähdys 120 min kuluttua kuten ennenkin.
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
- Ei uusia vikatyypejä, sääntöjä tai huoneita. Yöt 2–3 käyttävät
  samoja kuutta vikaa ja ilmoitusta.
- Tallennus tehdään peliruudusta Esc-valikon kautta. Avaamattomat
  ilmoitukset ja asentajailmoitukset säilyvät tallennuksessa ja
  näytetään latauksen jälkeen.
- Ei useita tallennuspaikkoja eikä tallennuksen nimeämistä.

## Testaus ja kuvat

### 0.15.0

- `HUOLTO.EXE test`: uusi rivi `TEST save=1`. Testit käyttävät
  tiedostoa `HUOLTO.TST` ja poistavat sen lopuksi.
  - Tallennus ja lataus: aseta peliin osittainen tila (aika, patteri
    korjattu, lämpömittari, kirjaus, tilaus, budjetti, huone ja
    sijainti), tallenna, nollaa tila ja lataa. Tarkista kaikki
    palautuneet arvot.
  - Puuttuva tiedosto: `save_load()` palauttaa 0 eikä muuta tilaa.
  - Rikkinäinen tiedosto (väärä otsikko, tuntematon rivi, puuttuva
    `END`, arvo väärällä välillä): hylätään eikä tila muutu.
  - `save_valid()` on 0 ilman tallennusta ja 1 ehjän tallennuksen
    kanssa; `save_clear()` poistaa tiedoston.
  - Tallennuksen kirjoitusvirhe: aseta tiedostonimeksi kelvoton
    polku (esim. `EI_OLE\HUOLTO.SAV`), `save_game()` palauttaa 0
    eikä olemassa oleva tallennus muutu.
  - Uusi peli ja lataus: `world_reset()` nollaa työkalukärryn ja
    inventaarion; tallennettu tila palauttaa kärryn käytön ja
    lämpömittarin.
- `HUOLTO.EXE shots`: 30 -> 32 kuvaa. SHOT30 päivitetään (Esc-valikko,
  jossa nyt JATKA, TALLENNA PELI ja LOPETA). Uudet: SHOT31
  aloitusvalikko (tallennus olemassa, JATKA PELIÄ näkyvissä) ja
  SHOT32 Esc-valikko, jossa TALLENNA PELI ja tallennusviesti.
- Tarkistettavat kuvat: SHOT30, SHOT31 ja SHOT32.
- Käsin DOSBoxissa: tallenna Esc-valikosta, lopeta, käynnistä
  uudelleen ja jatka tallennuksesta. Varmista, että `HUOLTO.SAV`
  syntyy pelin kansioon.

### 0.16.0

- `HUOLTO.EXE test`: uusi rivi `TEST nights=1` (tai vastaava).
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
    tehtävänä, pumpun ajastus 240.
  - Kellon jatkuminen: odota yli sekunti ennen `shift_next_night()`-
    kutsua ja varmista, että uusi yö alkaa ajasta 0 eikä
    `shift_tick()` hyppäytä kelloa (`last_real` asetetaan uudelleen).
  - Usean yön tallennus: tallenna yön 2 tila, lataa ja varmista
    yönumero, siirretyt tehtävät ja budjetti.
  - 0.15.0:n tallennus (NIGHT 1) luetaan yön 1 tilana.
  - Vanhat testit (yön 1 alku, kuusi vikaa, budjetti 1000 €) toimivat
    ennallaan oletusbudjetilla.
- `HUOLTO.EXE shots`: 32 -> 34 kuvaa. Uudet: SHOT33 yön 2 alku tai
  yhteenveto `YO 1/3` ja siirretty tehtävä, SHOT34 loppuyhteenveto
  `URAN YHTEENVETO`. Tarkistetaan myös tehtävälista ja huoltokirja,
  joissa lukee `JATKUU EDELTA YOLTA`, sekä yönumero muissa
  näkymissä.
- Käsin DOSBoxissa: pelaa yö 1 loppuun (F:llä nopeasti), jatka
  yöhön 2, tarkista siirtyneet tehtävät ja budjetti, tallenna ja
  lataa kesken yön, pelaa yö 3 loppuun ja tarkista loppuyhteenveto.
- Automaattisesti ei voi testata valikkojen näppäilyä eikä koko pelin
  pelaamista; ne pyydetään käyttäjää kokeilemaan.

## Tiedostot, joihin tulee muutoksia

- Uusi: `HUOLTOMIES/src/save.c` ja `save.h`.
- `shift.c/h`: yönumero, siirretyt tehtävät, budjettimalli,
  kokonaisluvut, `shift_next_night()` ja tilannekuvat.
- `heating.c/h`: tilannekuvat ja patteriventtiilin tilan asetus.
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

## Avoimet valinnat (kysytään käyttäjältä ennen toteutusta)

1. **Yömäärä:** 3 yötä (suositus), 5 yötä vai muu määrä?
2. **Budjetti:** 1000 €/yö ja säästö siirtyy (suositus), yhteinen
   3000 € alusta vai 1000 €/yö ilman siirtoa?
3. **Tallennus:** automaattinen yön alussa ja TALLENNA PELI
   Esc-valikosta (suositus), vain automaattinen vai vain manuaalinen?
4. **Yöt 2–3:** samat kuusi vikaa uusina ilmoituksina ja kesken
   jääneet jatkuvat (suositus), vain kesken jääneet viat vai uusia
   vikoja (lisätyö)?
5. **Väsymys:** jätetään pois (suositus) vai otetaan mukaan?

## Muutosloki

- 2026-12-23: Suunnitelma kirjoitettu: 0.15.0 tallennus ja lataus,
  0.16.0 useampi yö. Odottaa käyttäjän valintoja ennen toteutusta.
