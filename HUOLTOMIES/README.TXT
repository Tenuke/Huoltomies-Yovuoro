HUOLTOMIES - YOVUORO
====================

Versio 0.23.0: seitsemas yo, tyokaveri, paivystyshaasteet, palaute ja
paivakirja.

Peli kestaa nyt seitseman yota (YO 1/7 - 7/7) ja kampanjassa on 46
tehtavaa. Yo 7 tuo seitseman tehtavaa ja uudet pienet huoltotyot
(vikatyypit 31-35):
  1. PATTERI ON YLHAALTA KYLMAA (ASUNTO 3), LVI-ASENTAJA 110 EUR /
     45 min. Patterissa on ilmaa: ilmaus (ILMAA PATTERI, 4 min)
     asunnon 3 patterista.
  2. PORRASHUONEEN LAMPPU ON PIMEA, SAHKOMIES 90 EUR / 30 min.
     Porrashuoneen B 1. kerroksen lamppu on palanut. Vaihda lamppu
     itse (5 min, varaosa 12 EUR budjetista).
  3. LAMMIN VESI VIIVYTTAA (ASUNTO 5), LVI-ASENTAJA 110 EUR /
     45 min. Kayttovesikieron pumppu seisoo; kaynnista se
     lammanjakohuoneesta (5 min).
  4. SAHKOT POIS PAALTA (ASUNTO 9), SAHKOMIES 120 EUR / 45 min.
     Asunnon 9 sulake on palanut; palauta se sahkopaakeskuksesta
     (PALAUTA SULAKE, 5 min).
  5. KELLARIN VALO ON VAARAN VARINEN, saevy PUHELIAS. SAHKOMIES
     90 EUR / 30 min. Aiheeton ilmoitus: valo palaa normaalisti,
     kirjaus sulkee tehtavan.
  6. PATTERI ON KYLMA (ASUNTO 12), itse avattava patteriventtiili.
  7. PATTERIT OVAT HAALEITA (ASUNTO 1), itse puhdistettava sihti.
Yo 7:n mallipohja on 31 32 33 34 35 0 23. Yoilla 1-6 on edelleen
6, 6, 6, 7, 7 ja 7 tehtavaa.

Muut uudet asiat:
- Tyokaveri apuun: huoltokirjassa A soittaa tyokaverille (puhelu
  90 EUR budjetista). Han hoitaa vain
  yksinkertaisia itse korjattavia tehtavia (ei sahko- eika
  automaatiovikoja), saapuu 50 min kuluttua ja ehtii yossa
  rauhallisella 2, tavallisella ja kiireisella 1 tehtavan.
- Paivystyshaasteet (aloitusvalikon HAASTEET): KOYHA YO (yo 4,
  budjetti 400 EUR, hoida 6/7), PUHDAS POYTA (yo 5 ilman yhtaan
  lisalaskua) ja KOKO KAMPANJA (7 yota, hoida 43/46, kulut enintaan
  3500 EUR). Haasteissa on kiinteat ilmoitusajat (siemen 0) ja tulos
  kirjataan aina tilastoihin.
- Aamun palaute ja paivakirja: yon jalkeen naytetaan asukkaiden
  kommentit (2-4 kpl) ja sanalliset arviot (asukkaat, talon kunto).
  J avaa paivakirjan myos kesken pelin; loppuyhteenvedossa on koko
  kampanjan paivakirja ja haasteen tulos ONNISTUI / EI ONNISTUNUT.
- Elavammat visuaaliset vihjeet: pimea porrasvalo, lammikot
  vuotavien patteriventtiilien alla (asunto 12 ja asunnon 4
  paaventtiili), tukkeutunut IV-suodatin ja pysahtynyt IV-puhallin
  konehuoneessa seka automaation paneelin ja sahkoppakeskuksen
  merkkivalot nayttavat tilansa peliruudussa. Automaation paneelin
  halytysvalo palaa, kun lammityspuolella on vika tai varoitus.
- Tallennusmuoto on HUOLTO-SAVE 6 (uudet rivit CHALLENGE, NREPORTS/
  NREPORT ja COLLEAGUE/COL, HEAT 19 kenttaa ja WORLD 6 kenttaa).
  Vanhat tallennukset (v1-v5) luetaan edelleen.
- Tilastot HUOLTO-STATS 3: kampanjat eritellaan vaikeustason, yojen
  maaran, paivamaaran ja haasteen nimella (KOYHA YO, PUHDAS POYTA,
  KOKO KAMPANJA).
- Kayttoehdot (KAYTTOEHDOT.TXT), paivitetty README, ZIP-paketti ja
  DOSBox-X-ohjeet.

Edellinen versio 0.22.0 toi kuudennen yon, anturivikojen vaiheen 3 ja
karttanakyman; ks. VERSIOHISTORIA.TXT.

Versio 0.20.0: kymmenen kehitysideaa ja neljas yo.
Peli kestaa nyt nelja yota (YO 1/4 - 4/4). Yo 4 tuo seitseman
tehtavaa ja uudet vikatyypit 14-20:
  1. Patteriventtiili vuotaa (asunto 12, 150 EUR / 60 min, itse
     suljettava: sulje venttiili patterin paneelista, 5 min).
  2. Paineanturin vika (asunto 7, LVI-asentaja 190 EUR / 60 min):
     automaatio nayttaa painetta 0.7 bar ja halyttaa, mutta
     analoginen painemittari nayttaa 1.4 bar ja verkko on kylma.
  3. Virtauskytkimen vika (etavalvonta, LVI-asentaja 150 EUR /
     45 min): pumppu kay ja patterit ovat lampimia, mutta automaatio
     valittaa PUMPPU SEISOO.
  4. Menoanturin johdinvika (asunto 3, automaatioasentaja 170 EUR /
     60 min): automaatio nayttaa menovedeksi 0 C, mittari 22 C.
     Yleismittari nayttaa menoanturin piirin auki.
  5. Aiheeton ilmoitus (asunto 9, automaatioasentaja 160 EUR /
     45 min): tarkistus osoittaa, etta vikaa ei ole. Kirjaa
     tarkistus (lyhyt tai tarkka kirjaus) sulkee tehtavan.
  6. Ilmanvaihdon suodatin tukossa (asunto 6, LVI-asentaja 180 EUR /
     60 min, itse vaihdettava: vaihda suodatin
     ilmanvaihtokonehuoneessa, 10 min). Paine-ero 240 Pa.
  7. Moottorinsuoja lauennut (asunto 2, LVI-asentaja 220 EUR /
     75 min, itse palautettava: palauta suojus sahkopaakeskuksessa,
     5 min). Pumppu seisoo; pumpun paneeli neuvoo tarkistamaan
     sahkopaakeskuksen.
Yoilla 1-3 on edelleen kuusi tehtavaa. Uusi yo alkaa aina tuoreilla
tehtavilla, jotka korvaavat korjatut paikat. Koko kampanjassa on 25
tehtavaa. Yo 4:n jalkeen loppuyhteenveto nayttaa 25 tehtavan
yhteenvedon.

Muut uudet asiat:
- Asukkaiden saevyt: ilmoituksessa ja tehtavalistassa nakyy
  ilmoittajan tyyppi: HYSTERINEN, VALINPITAMATON, TEKNINEN,
  IKAANTYNYT tai JARJESTELMA.
- Laiminlyonnin seuraukset: hoitamatta jaaanyt tehtava siirtyy
  seuraavalle yolle merkinnalla VIKA PAHENTUNUT. Ammattilaisen
  tilaus maksaa silloin 50 EUR enemman, ja myos huomiot kertovat
  pahentuneesta viasta.
- Erikoistyokalut: tyokalukarrysta voi ostaa huoltobudjetista
  LAMPOKAMERAN (300 EUR) ja YLEISMITTARIN (200 EUR). Lampokamera
  mittaa kohteen myos ilman kosketusta ja yleismittari tarkistaa
  menoanturin piirin. Ilman niita vian voi yha selvittaa.
- Aanten mykistys: Esc-valikosta AANET: PAALLA / POIS.
- Vaikeustasot uuden pelin alussa: RAUHALLINEN (1200 EUR/yo,
  asentaja 45 min), TAVALLINEN (1000 EUR/yo, asentaja 60 min) ja
  KIIREINEN (900 EUR/yo, asentaja 90 min, ilmoitukset tulevat
  puolta nopeammin). Valinta tallentuu peliin.
- Ohjeruutu: H pelissa seka OHJEET aloitus- ja Esc-valikossa.
- Tallennus: kolme tallennuspaikkaa (HUOLTO.SAV, HUOLTO1.SAV,
  HUOLTO2.SAV), varmuuskopio HUOLTO.BAK ja muoto HUOLTO-SAVE 2.
  Vanhat 0.16.0-0.17.0 tallennukset (HUOLTO-SAVE 1) ladataan yha.
- Tilastot: HUOLTO.REC tallentaa valmiit kampanjat ja niiden
  parhaan tuloksen; aloitusvalikko nayttaa tilastot.

Versio 0.17.0: usean yon kampanja ja kahdeksan uutta vikaa.
Peli kestaa kolme yota (YO 1/3 - 3/3). Yo 1 on entinen vuoro. Yoilla
2 ja 3 on kummallakin nelja uutta vikaa ja kaksi vanhaa vikaa:
  Yo 2: U1 saatoventtiili jumissa (asunto 6), U2 paluuveden anturi
  45 C (asunto 2), U5 pumppu pysahtynyt (asunto 4) ja U7
  kayttovesianturi 45 C / vesi 75 C (asunto 10) seka vanhat viat
  menoanturi 45 C (asunto 5) ja ulkoanturi +10 C (asunto 8).
  Yo 3: U6 paluuveden anturi 25 C (asunto 4), U8 menoanturi 60 C
  (asunto 7), U3 ulkoanturi -25 C (asunto 11) ja U4 kayttovesianturi
  22 C / vesi 75 C (asunto 1) seka vanhat viat patteriventtiili
  kiinni (asunto 12) ja pumpun kolina (asunto 9).
Kesken jaaneet tehtavat, kirjaukset ja saastynyt huoltobudjetti
siirtyvat seuraavalle yolle (1000 EUR/uusi yo). Yhteenvedon jalkeen
Enter aloittaa seuraavan yon ja tallentaa pelin; kolmannen yon
yhteenvedon Enter avaa loppuyhteenvedon URAN YHTEENVETO ja poistaa
tallennuksen. Yo 1-2 yhteenvedosta Esc lopettaa pelin ja tallennus
jaa voimaan. Lisaksi HUOLTO.EXE play <skripti> -tila agentin
skriptattuun pelitestaukseen (ks. muistiot/ai-testaus.md).

Versio 0.16.0: tallennus ja lataus. Peli kaynnistyy nyt
aloitusvalikkoon (UUSI PELI / JATKA PELIA / LOPETA). JATKA PELIA
nakyy vain, jos ehja tallennus HUOLTO.SAV on olemassa. Uusi peli
tallentaa tilan automaattisesti yon alussa, ja Esc-valikosta voi
valita TALLENNA PELI. Tallennus sisaltaa huoneen ja hahmon
sijainnin, kellon, tehtavat, kirjaukset, tilaukset, budjetin, viat,
anturitilat ja tyokalut. Rikkinainen tallennus ei kaada pelia eika
muuta nykyista tilaa. Muut ominaisuudet ovat ennallaan.

Versio 0.15.0: koko talo. Peliin on rakennettu 24 huonetta: piha ja
kolmikerroksisen tiilitalon julkisivu, kaksi porrashuonetta (A ja B,
kerrokset 1-3), 12 asuntoa (ovissa asunnon numero 1-12), kellari,
lammanjakohuone, ilmanvaihtokonehuone, sahkopaakeskus ja varasto.
Asunnoissa on kolmea pohjaratkaisua (A, B ja C) peilikuvineen:
eteinen, olohuone, keittio, makuuhuone ja kylpyhuone seka kalusteet,
matot, ikkunat ja patterit. Asunnon 12 patteri on edelleen tehtava 1.
Muiden asuntojen patterit ovat tarkasteltavia kohteita: paneeli
kertoo, ovatko ne lampimia, haaleita vai kylmia, ja L-nappain mittaa
niiden lampotilan. Ilmanvaihtokonehuoneessa on ILMANVAIHTOKONE ja
sahkopaakeskuksessa SAHKOPAAKESKUS. Pihalla on talon julkisivu,
lumiset polut, kaksi puuta ja lumiukko, ja sisaan paasee
sisaankayntien A ja B kautta. Porrashuoneissa on portaat kerroksiin,
ja porrashuoneesta A 1. kerroksesta paasee kellariin. Kaytava on
korvattu porrashuoneilla. Mukana myos aiemmat
ominaisuudet: huoneen nimi, AdLib/OPL2-aanet, useampi huone,
ammattilaisen tilaaminen, vikailmoitukset puhelimitse,
kiireellisyysluokat, yovuoro kello 22:00-06:00, huoltokirja ja vuoron
yhteenveto. Nayttotila on VGA Mode 12h (640 x 480, 16 varia). Mukana
liikkuminen, interaktiiviset esineet, tehtavalista, inventaario,
lampojarjestelman simulaatio, mittarinakyma, anturiviat ja
testinopeutus. Versiohistoria on tiedostossa VERSIOHISTORIA.TXT.

Ohjaus
------

Nuolinappaimet : liikkuminen
Shift + nuoli  : liikkuminen nelinkertaisella nopeudella
F              : nopea aika paalle/pois (kello kuluu 8x; alapalkissa
                 merkinta "F = NOPEA AIKA x8")
Enter          : tutki esine, jonka edessa seisot; oven edessa
                 siirry toiseen huoneeseen
                 (paneelissa: tee korjaustoimenpide, jos sellainen on;
                  mittaritaulu, rakennusautomaatio ja mittarit avaavat
                  yhteisen mittarinakyman)
M              : tehtavalista, vikailmoitukset ja kiireellisyys
                 (K avaa huoltokirjan)
P              : karttanakyma (kaydyt huoneet, oma sijainti, portaat
                 ja avoimet tehtavat; sulje P, Enter tai Esc)
I              : inventaario
K              : huoltokirja (tehtavan valinta ja kirjaus;
                 T = tilaa ammattilainen ja A = soita tyokaverille)
J              : paivakirja (kampanjan paivakirja ja palaute;
                 sulje Enter tai Esc)
H              : ohjeruutu (sulje Enter tai Esc)
L              : esineen paneelissa mittaa kohteen lampotilan
                 lampomittarilla tai lampokameralla; mittarinakymassa
                 L mittaa meno- ja paluuputken lampotilan (vaatii
                 LAMPOMITTARIN tai LAMPOKAMERAN)
Esc            : sulje paneeli, mittarinakyma tai valikko
                 (valikossa JATKA / TALLENNA PELI / PAIVAKIRJA /
                 AANET: PAALLA tai POIS / VOIMAKKUUS: HILJAINEN,
                 NORMAALI tai KOVA / OHJEET / LOPETA)

Aloitusvalikko
--------------

Peli kaynnistyy aloitusvalikkoon. Valikon vaihtoehdot riippuvat
siita, onko tallennuksia:

- UUSI PELI: valitse ensin vaikeustaso (RAUHALLINEN, TAVALLINEN
  tai KIIREINEN), sitten tallennuspaikka (1, 2 tai 3). Jos
  valitussa paikassa on tallennus, peli kysyy vahvistuksen
  (ENTER = KYLLA, ESC = EI). Uusi peli aloittaa yon 1 alusta,
  valitsee ilmoitusaikojen siemenen kellosta ja tallentaa tilan
  valittuun tallennuspaikkaan. Tallennuspaikan valinnassa naytetaan
  jokaisen paikan tallennuksen yo, vaikeustaso, kello, budjetti ja
  mahdollinen HARJOITTELU- tai HAASTE-merkinta (haasteen nimi).
- JATKA PELIA: nakyy, kun jossakin tallennuspaikassa on ehja
  tallennus. Valitse tallennuspaikka. Jos lataus epaonnistuu, peli
  palaa aloitusvalikkoon ja nayttaa virheen.
- HARJOITTELU: aloita harjoitus valitsemalla vaikeustaso,
  tallennuspaikka, aloitusyo (1-7) ja siemen. Harjoitus alkaa
  valitun yon alusta ja jatkuu kampanjan loppuun. Harjoitusta ei
  lasketa tilastoihin.
- HAASTEET: valitse KOYHA YO, PUHDAS POYTA tai KOKO KAMPANJA.
  Haaste alkaa kiinteilla asetuksilla (aloitusyo, vaikeustaso
  TAVALLINEN, siemen 0) ja tulos kirjataan aina tilastoihin
  haasteen nimella. Haasteessa naytetaan tavoite ja lopussa
  ONNISTUI / EI ONNISTUNUT.
- TILASTOT: avaa tilastoruudun, joka nayttaa HUOLTO.RECin
  historian (20 viimeista kampanjaa, myos haasteet) ja ennatykset.
- OHJEET: avaa ohjeruudun (sama kuin H pelissa).
- LOPETA: poistuu DOSiin.

Valikossa liikutaan ylos- ja alasnuolilla, ENTER valitsee ja ESC
palauttaa. Alareunassa naytetaan tilastot (HUOLTO.REC), jos valmiita
kampanjoita on. HUOLTO.EXE test ja HUOLTO.EXE shots eivat avaa
aloitusvalikkoa.

Huoneet ja ovet
---------------

Huoneen nimi nakyy peliruudun ylareunan keskella. Talossa on 24
huonetta:

- PIHA: kolmikerroksisen tiilitalon julkisivu, lumiset polut, kaksi
  puuta, lumiukko ja kaksi sisaankayntia. Ovi A (vasemmalla) johtaa
  porrashuoneeseen A 1. kerrokseen ja ovi B (oikealla)
  porrashuoneeseen B 1. kerrokseen.
- PORRASH. A 1.-3. KRS ja PORRASH. B 1.-3. KRS: porrashuoneet, joissa
  on portaat, ovet kerrosten valilla, asuntojen ovet (numero 1-12) ja
  ikkunat. Porrashuoneesta A 1. kerrokseen (A1) paasee kellariin.
- ASUNTO 1-12: kaksitoista asuntoa. Pohjaratkaisuja on kolmea tyyppia
  (A, B ja C) ja niista on peilikuvat, joten asunnot nayttavat
  hieman eri kohdista taloa samalta perusratkaisulta. Asunnoissa on
  eteinen, olohuone, keittio, makuuhuone ja kylpyhuone seka
  kalusteet, matot, ikkunat ja patteri. Asunnossa 12 on tehtavan 1
  PATTERI (ASUNTO 12). Muissa asunnoissa on PATTERI (ASUNTO n),
  jonka paneeli kertoo patterin tilan (ks. kohta Lampomittari
  tutkimisessa).
- KELLARI: kellarikerros, josta on ovet lammanjakohuoneeseen,
  ilmanvaihtokonehuoneeseen, sahkopaakeskukseen ja varastoon seka
  porrashuoneeseen A 1. kerrokseen.
- LAMMONJAKOHUONE: sama kuin ennenkin. Oikeassa reunassa ovat
  KIERTOVESIPUMPPU, RAKENNUSAUTOMATIO, MENOVEDEN LAMPOMITTARI,
  PALUUVEDEN LAMPOMITTARI, PAINEMITTARI ja alimpana MITTARITAULU.
  Vasemmassa alakulmassa on TYOKALUKARRY, josta saa LAMPOMITTARIN
  inventaarioon ja voi ostaa LAMPOKAMERAN (300 EUR) ja YLEISMITTARIN
  (200 EUR) huoltobudjetista. Huoneessa on myos LAMMITYKSEN SIHTI
  (0.21.0), jonka voi puhdistaa itse. Ovi kellariin on alaseinan
  vasemmassa laidassa.
- ILMANVAIHTOKONEHUONE: ilmanvaihtokoneet. Jokainen kone avaa saman
  paneelin (ILMANVAIHTOKONE). Paneelista voi vaihtaa tukkeutuneen
  suodattimen (VAIHDA SUODATIN, 10 min), vaihtaa palaneen sulakkeen
  F1 (VAIHDA SULAKE, 5 min) ja kiinnittaa irronneen anturin letkun
  (KIINNITA ANTURIN LETKU, 5 min). Rikki olevaa kontaktoria ei voi
  vaihtaa itse; yleismittari (M paneelissa) kertoo, onko vika
  sulakkeessa vai kontaktorissa. Ei mittarinakymaa.
- SAHKOPAAKESKUS: sahkopaakeskuksen kaapit. Jokainen kaappi avaa
  saman paneelin (SAHKOPAAKESKUS). Paneelista voi palauttaa
  lauenneen moottorinsuojan (PALAUTA MOOTTORINSUOJA, 5 min). Ei
  mittarinakymaa.
- VARASTO: varastohyllyt. Hyllyn edessa Enter avaa paneelin
  VARASTON HYLLYT. Ei toimenpiteita eika mittarinakymaa.

Ovi on seinassa oleva ovi. Seiso oven edessa ja paina Enter, niin
hahmo siirtyy toiseen huoneeseen oven luo. Alapalkki kertoo oven
kohdalla, minne ovi johtaa (esim. ENTER = SIIRRY: PORRASH. A, 1. KRS).
Asuntojen ovissa on asunnon numero.

Lampomittari tutkimisessa
-------------------------

TYOKALUKARRYSTA saatava LAMPOMITTARI on kosketusmittari. Kun seisot
koneen tai patterin edessa ja painat Enter, avautuu paneeli. Jos
lampomittari on inventaariossa, paneelissa naytetaan vihje
"L = MITTAA LAMPOTILA". Painamalla L saat kohteen pintalampotilan:

- PATTERI: venttiilin ollessa kiinni patterin pinta on 22 C
  (huoneenlampo). Venttiilin ollessa auki pinta on meno- ja
  paluuveden keskilampotila, terveessa tilassa 40 C.
- PATTERI (ASUNTO n), muut asunnot: pinta on meno- ja paluuveden
  keskilampotila, terveessa tilassa 40 C. Paneeli kertoo myos
  sanallisesti: PATTERI ON LAMMIN (vahintaan 35 C), PATTERI ON
  HAALEA (vahintaan 27 C) tai PATTERI ON KYLMAA. Terveessa tilassa
  paneelissa lukee myos EI TOIMENPITEITA; kylmalla tai haalealla
  patterilla paneeli neuvoo TARKISTA LAMMITYSVERKKO. Muiden asuntojen
  patterille ei voi tehda toimenpiteita.
- KIERTOVESIPUMPPU: pumpun runko seuraa paluuvetta, terveessa
  tilassa 38 C. Kun pumppu seisoo, runko on 22 C.

Mittaus on ilmaista eika vie peliaikaa. Tulos naytetaan paneelissa.

Mittarinakymassa (mittaritaulu, rakennusautomaatio tai mittarit) L
mittaa lampomittarilla menoveden ja paluuveden putkien
pintalampotilan todellisesta tilasta. Tulos naytetaan alareunassa
(esimerkiksi "MITTAUS: MENOVESI 22 C PALUUVESI 22 C"). Vihje
"L = MITTAA KOSKETUSMITTARILLA" nakyy, kun lampomittari on mukana.

Vikailmoituksia tulee tehtavalistalle (M) kuusi yoilla 1-3 ja
seitseman yoilla 4-7. Ilmoituksessa ja tehtavalistassa nakyy
myos ilmoittajan saevy: HYSTERINEN, VALINPITAMATON, TEKNINEN,
IKAANTYNYT, JARJESTELMA (etavalvonta), ASUKAS ITSE tai NAAPURI.

Aanet (AdLib / OPL2)
--------------------

Peli soittaa aanet AdLib-yhteensopivalle OPL2-piirille (portit 0x388
ja 0x389). Aanitiedostoja ei tarvita. Jos koneessa ei ole AdLib-
yhteensopivaa aanta, peli toimii silti ilman aania.

- Askeleet: lyhyt matala tumpahdus liikkuessa, noin 0.25 s valein.
- Ovi: matala tumahdus ja salvan klikahdus, kun siirryt huoneesta
  toiseen.
- Pumppu: pehmea hurina (64 Hz ja 128 Hz) ja poikkeava kolina noin
  sekunnin valein. Ne kuuluvat vain lammanjakohuoneessa, kun pumppu
  kay. Kun pumppu pysahtyy, aani lakkaa.
- Puhelinilmoitus: kaksisavelinen halytys (korkea savel, sitten
  matalampi).
- Asentajan valmistuminen: lyhyt kilahdus (ASENTAJA KAYNYT -ilmoitus).
- Taustamusiikkia ei ole.

Aanet voi mykistaa Esc-valikosta (AANET: POIS) ja aanenvoimakkuus
valitaan samasta valikosta (VOIMAKKUUS: HILJAINEN, NORMAALI tai
KOVA). Kumpikaan ei muuta pelitilaa, ja ne tallentuvat tallennukseen
(AUDIO-rivi).

Taustaaanet (0.21.0): ilmanvaihtokonehuoneessa kuuluu koneen hurina
(ja se lakkaa, kun kone seisoo) ja pihalla tuulen humina.

Mittaristo ja mittarinakyma
---------------------------

Lammanjakokeskus on kaukolampotalon yhteinen laitteisto. Sen
mittarinakyma on jaettu kolmeen osaan:

- KAUKOLAMPO (ENSIO): kaukolammon tulon ja paluun lampomittarit,
  paine-eromittari, lampoenergiamittari (teho, virtaus, energia) ja
  merkinta lamman siirtimesta.
- LAMMITYSVERKKO (TOISIO): menoveden ja paluuveden lampomittarit,
  painemittari (rajat 1.0 ja 1.8 bar) ja saatoventtiilin ohjauksen
  saatoautomatiikan naytto (tavoite, anturalukemat, saatoventtiilin
  asento, ulkolampotila, pumpputila ja halytykset).
- KAYTTOVESI: lampiman kayttoveden lampomittari, tavoitearvo ja oma
  lamman siirrin.

Mittaustieto
------------

- Analogiset mittarit nayttavat jarjestelman todellista tilaa.
  Automaation naytto nayttaa anturien ja logiikan lukemat.
- Pumppu nayttaa vain tilansa (kay/seisoo ja aanen). Siina ei ole
  mittareita.
- Kaikki lukemat johdetaan samasta simulaatiosta. Esimerkiksi
  ulkolampotila ohjaa menoveden tavoiteta. Pumpun pysahtyminen,
  paineen lasku, saatoventtiilin asento ja lamman siirrin vaikuttavat
  lampotiloihin.
- Mittarit nayttavat vain oman lukemansa ja asteikkonsa. Pelaaja
  paattelee itse, onko tilanne kunnossa.
- Anturivika: automaation anturalukema voi poiketa todellisesta
  tilasta. Viallinen menoveden lampotila-anturi nayttaa 45 C, vaikka
  todellinen menovesi olisi 22 C. Automaatio saataa saatoventtiilia
  anturalukeman perusteella, joten vika naykyy myos todellisessa
  tilassa: venttiili sulkeutuu ja verkko jaahtyy. Ristiriita selviaa
  vertaamalla automaation nayttoa, analogisia mittareita ja
  kosketusmittausta. Kun anturi on kunnossa, anturalukemat vastaavat
  todellista tilaa.
- Ulkolampotila-anturin vika: anturi jumittuu +10 C:een, vaikka
  todellinen ulkolampotila on -5 C. Automaatio valitsee saatokayran
  mitatusta ulkolampotilasta, joten menoveden tavoite on vain 30 C
  (terveella anturilla 42 C). Menovesi on 30 C, paluuvesi 26 C ja
  patterin pinta 28 C: patterit jaavat haaleiksi. Ristiriita selviaa
  vertaamalla automaation nayttoa (ULKOLAMPO 10 C, TAVOITE 30 C)
  ulkona olevaan pakkaseen ja analogisiin mittareihin.
- Kayttoveden lampotila-anturin vika: anturi jumittuu tavoitearvoon
  58 C:een, vaikka todellinen kayttovesi on 22 C. Automaatio luulee
  veden olevan riittavan lamminna ja sulkee kayttoveden venttiilin.
  Mittarinakyman KAYTTOVESI-laatikossa LAMPOTILA nayttaa automaation
  anturalukemaa 58 C, kun taas kiekkomittari nayttaa todellista
  lampotilaa 22 C.

Simulaation esimerkkilukemat terveessa tilassa:
- Kaukolammon tulo 85 C, paluu 45 C, paine-ero 0.8 bar.
- Lammin verkon meno 42 C, paluu 38 C, paine 1.4 bar.
- Kayttovesi 58 C (tavoitearvo 58 C).
- Ulkolampotila -5 C.

Patteriventtiili on kiinni. Avaa se patterin paneelista (Enter).
Silloin patteri alkaa lammeta ja tehtava 1 merkitaan valmiiksi.

Alareunan sininen palkki nayttaa kellon ja komennot. Kun seisot
esineen tai oven edessa, palkki nayttaa myos Enter-komennon.

Liikkuminen on tasaista: nuolinappaimen pitaminen liikuttaa hahmoa
pienin askelin ja hahmo piirretaan nopeasti ilman valkkumista.

Vikailmoitukset ja kiireellisyys
--------------------------------

Asukkaat ilmoittavat vioista puhelimitse. Ilmoitus tulee koko
ruudulle: asunto, kiireellisyysluokka, asukkaan oma kuvaus,
sijaintivihje (porrashuone ja kerros tai huone) ja ilmoitusta
vastaava tehtava. Enter kuittaa ilmoituksen. Ilmoitukset tulevat
yon aikana siemenen mukaan vaihteleviin aikoihin (0.21.0):
ensimmainen 0-20 min alusta, valit 12-41 min ja myohaisin n. klo
02:26. Sama siemen toistaa aina samat ajat, ja KIIREINEN puolittaa
ne. Siemen 0 kayttaa vanhoja kiinteita aikoja (yo 1: 22:00, 22:10,
22:30, 23:00, 23:30 ja 00:00; yo 2: 22:00, 22:30, 22:45, 23:00,
23:30 ja 00:00; yo 3: 22:00, 22:20, 22:30, 23:00, 23:30 ja 00:00).
Vakavan vian (9, 12, 14, 21, 22 ja 25) ilmoituksessa lukee
VALITON VAARA, KIRJAUS EI RIITA: pelkka kirjaus ei riita, vaan
vika pitaa korjata tai tilata ammattilainen. Hoitamatta jaanyt
vakava vika aiheuttaa yon lopussa lisalaskun budjetista (ks. Yo 5
ja uudet viat).

Kiireellisyysluokat ovat VALITON, KIIREELLINEN, NORMAALI ja EI
KIIREELLINEN. Luokka naytetaan seka tekstina etta varina: VALITON
punaisena, KIIREELLINEN keltaisena, NORMAALI valkoisena ja EI
KIIREELLINEN harmaana.

Luokka on asukkaan alustava arvio, ei vian todellinen vakavuus.
Asukas voi liioitella tai vahatella. Pelaaja paattelee tilanteen
itse mittareista ja laitteista. Esimerkiksi asunto 7 ilmoittaa
patterien tuntuvan viileilta (NORMAALI), mutta todellisuudessa
lammitysverkon paine on laskenut. Asunto 9 ilmoittaa kovasta
kolinasta (VALITON), mutta aanen aiheuttaa koliseva
kiertovesipumppu.

Tehtavalista (M) ja huoltokirja (K) nayttavat kullekin tehtavalle
kiireellisyyden, ilmoitusajan ja asukkaan kuvauksen. Tehtava nakyy
listoissa vasta, kun ilmoitus on tullut. Tehtavan nimi tulee
ilmoituksesta, ei suoraan viasta.

Yovuoro, viat ja huoltokirja
---------------------------

Vuoro alkaa klo 22:00 ja paattyy klo 06:00. Yksi reaalisekunti on
yksi peliminuutti, joten vuoro kestaa noin 8 minuuttia. Kello nakyy
alapalkin vasemmassa reunassa.

Vuoron alussa on kuusi vikaa:

1. PATTERI (ASUNTO 12) on kylma. Avaa patteriventtiili paneelista
   (Enter). Toimenpide vie 5 minuuttia.
2. LAMMITYSVERKON PAINE on laskenut (0.7 bar). Automaatio antaa
   painehalytyksen. Pelaaja ei voi korjata painetta itse; asia
   kirjataan huoltokirjaan. Paine alhaalla heikentaa lamman siirtoa
   koko yon.
3. KIERTOVESIPUMPPU pitaa poikkeavaa aanta (kolinaa). Pumppu
   pysahtyy itsestaan klo 02:00. Paneelista sen voi kaynnistaa
   uudelleen (KAYNNISTA PUMPPU, 5 min). Se pysahtyy uudelleen
   2 tunnin kuluttua. Kirjaus tai muu tyo ei esta pysahtymista.
4. MENOVEDEN LAMPOTILA-ANTURI on viallinen. Se nayttaa 45 C, vaikka
   todellinen menovesi on 22 C. Automaatio luottaa anturiin, sulkee
   saatoventtiilin (0 %) ja talo jaahtyy. Paneeli ei auta: pelaaja
   kirjaa havainnon huoltokirjaan ja tilaa AUTOMAATIOASENTAJA.
   Asukas ilmoittaa asiasta kello 23:00 (ASUNTO 5).
5. ULKOLAMPOTILA-ANTURI on viallinen. Se nayttaa +10 C, vaikka
   todellinen ulkolampotila on -5 C. Automaatio laskee saatokayran
   vaarasta lukemasta: menoveden tavoite on 30 C (terveella anturilla
   42 C). Menovesi on 30 C, paluuvesi 26 C ja patterit jaavat
   haaleiksi (patterin pinta 28 C). Paneeli ei auta: kirjaa havainto
   ja tilaa AUTOMAATIOASENTAJA. Asukas ilmoittaa asiasta kello 23:30
   (ASUNTO 8).
6. KAYTTOVEDEN LAMPOTILA-ANTURI on viallinen. Se jumittuu
   tavoitearvoon 58 C:een, vaikka todellinen kayttovesi on 22 C.
   Automaatio luulee veden olevan lamminna ja sulkee kayttoveden
   venttiilin, joten hanasta tulee vain kylmaa vetta. Paneeli ei
   auta: kirjaa havainto ja tilaa AUTOMAATIOASENTAJA. Asukas
   ilmoittaa asiasta kello 00:00 (ASUNTO 3).

Usean yon kampanja
------------------

Peli kestaa seitseman yota (YO 1/7 - 7/7). Yot 1-3 on kuvattu tassa
osiossa, yo 4 kohdassa Yo 4 ja uudet viat, yo 5 kohdassa Yo 5 ja
uudet viat, yo 6 kohdassa Yo 6 ja anturiviat, vaihe 3 ja yo 7
kohdassa Yo 7 ja uudet huoltotyot. Yo alkaa klo 22:00 ja paattyy klo
06:00. Jokainen yo tuo 1000 EUR lisaa huoltobudjettia
(vaikeustasosta riippuen 900-1200 EUR); kayttamatta jaanyt raha
siirtyy seuraavalle yolle. Kun yo paattyy, yhteenveto nayttaa yon
tehtavat, aamun kuulumiset, huomiot, arviot ja arvosanan. Yoilla
1-6 Enter aloittaa seuraavan yon (peli tallentaa sen automaattisesti)
ja Esc lopettaa pelin tallennus jaa voimaan. Yo 7:n yhteenvedon Enter
avaa loppuyhteenvedon URAN YHTEENVETO (yot palveltu, hoidetut
tehtavat, paras yo, kulut, jaljella oleva budjetti, kampanjan
paivakirja, arviot ja haasteessa haasteen tulos); sen Enter
paivittaa tilastot (HUOLTO.REC), poistaa tallennuksen ja lopettaa
pelin. Esc yo 7:n yhteenvedosta jattaa tallennuksen, joten yo 7:n
voi pelata uudelleen.

Seuraavalle yolle siirtyvat keskeneraiset tehtavat (AVOIN,
KIRJATTU ja LUOVUTETTU) kirjauksineen; ne nakyvat listassa heti
ja niissa on merkinta JATKUU EDELTA YOLTA. Hoitamatta jaanyt tehtava
pahenee (VIKA PAHENTUNUT): sen ammattilaistilaus maksaa 50 EUR
enemman ja yhteenvedon huomiot kertovat siita. Korjatut
tehtavapaikat saavat uuden yon vian. Viat ovat aina omissa paikoissaan, joten
siirretty vanha vika ja uusi vika eivat koskaan osu samaan
anturiin, pumppuun tai venttiiliin.

Yon 1 kuusi tehtavaa ja perushinnat (150 + 190 + 250 + 160 + 140
+ 110 = 1000 EUR) ovat ennallaan. Uudet viat ja yojen mallipohjat:

Yo 2 (paikat 1-6):
1. U1: Saatoventtiili jumissa, asunto 6, LVI-asentaja 150 EUR /
   60 min. PATTERIT EIVAT LAMPEA (ASUNTO 6).
2. U2: Paluuveden anturi nayttaa 45 C, asunto 2,
   AUTOMAATIOASENTAJA 110 EUR / 45 min. PATTERIT OVAT HAALEITA
   (ASUNTO 2). Ilmoitus klo 22:30.
3. U5: Kiertovesipumppu pysahtynyt, asunto 4, LVI-asentaja
   250 EUR / 90 min. PUMPPU SEISOO (ASUNTO 4). Pelaaja voi
   kaynnistaa pumpun itse pumpun paneelista (5 min); silloin
   tehtava on VALMIS eika pumppu pysahdy enaa uudelleen.
4. Vanha: Menoanturi 45 C, asunto 5, AUTOMAATIOASENTAJA 160 EUR /
   60 min.
5. Vanha: Ulkoanturi +10 C, asunto 8, AUTOMAATIOASENTAJA
   140 EUR / 60 min.
6. U7: Kayttovesianturi nayttaa 45 C, todellinen vesi 75 C,
   asunto 10, AUTOMAATIOASENTAJA 190 EUR / 75 min. KUUMA VESI
   POLTTAA (ASUNTO 10).

Yo 3 (paikat 1-6):
1. Vanha: Patteriventtiili kiinni, asunto 12 (avaa itse).
2. U6: Paluuveden anturi nayttaa 25 C, asunto 4,
   AUTOMAATIOASENTAJA 150 EUR / 60 min. PATTERIT LIIAN KUUMIA
   (ASUNTO 4). Automaatio nostaa menoveden tavoitteen 55 C:een.
3. Vanha: Pumpun kolina, asunto 9, LVI-asentaja 250 EUR / 150 min.
4. U8: Menoanturi nayttaa 60 C, asunto 7, AUTOMAATIOASENTAJA
   200 EUR / 90 min. PATTERIT OVAT KYLMIA (ASUNTO 7).
5. U3: Ulkoanturi nayttaa -25 C, asunto 11, AUTOMAATIOASENTAJA
   140 EUR / 60 min. PATTERIT HEHKUVAT (ASUNTO 11).
6. U4: Kayttovesianturi nayttaa 22 C, todellinen vesi 75 C,
   asunto 1, AUTOMAATIOASENTAJA 110 EUR / 45 min. KUUMA VESI
   POLTTAA (ASUNTO 1).

Uusien vikojen tarkat lukemat ja kirjaukset ovat muistiossa
muistiot/useampi-yo.md.

Yo 4 ja uudet viat (0.20.0)
----------------------------

Neljas yo (YO 4/4) tuo seitseman tehtavaa. Tehtavapaikka 7 on
ensimmaista kertaa kaytossa; yoilla 1-3 se on tyhja. Uudet
vikatyypit 14-20:

1. PATTERIVENTTIILI VUOTAA (ASUNTO 12), klo 22:00, KIIREELLINEN,
   saevy HYSTERINEN. LVI-asentaja 150 EUR / 60 min. Patterin
   paneelista voit sulkea venttiilin itse (5 min), jolloin tehtava
   on VALMIS. Automaatio ei valita vuodosta.
2. PATTERIT OVAT HAALEITA (ASUNTO 7), klo 22:20, NORMAALI,
   saevy VALINPITAMATON. LVI-asentaja 190 EUR / 60 min.
   Paineanturin vika: automaatio nayttaa painetta 0.7 bar ja antaa
   painehalytyksen, mutta analoginen painemittari nayttaa 1.4 bar.
   Verkko on kylma, koska automaatio luulee paineen olevan alhaalla.
   Asentaja vaihtaa paineanturin.
3. PUMPPU SEISOO -HALYTYS (ETAVALVONTA), klo 22:40, KIIREELLINEN,
   saevy JARJESTELMA. LVI-asentaja 150 EUR / 45 min.
   Virtauskytkimen vika: pumppu kay ja patterit ovat lampimia,
   mutta automaatio nayttaa, ettei virtauskytkin nae virtausta.
   Asentaja vaihtaa virtauskytkimen.
4. PATTERIT OVAT KYLMIA (ASUNTO 3), klo 23:00, KIIREELLINEN,
   saevy IKAANTYNYT. Automaatioasentaja 170 EUR / 60 min.
   Menoanturin johdinvika: automaatio nayttaa menovedeksi 0 C,
   analoginen mittari nayttaa 22 C. Yleismittari (jos ostettu)
   nayttaa, etta menoanturin piiri on auki. Asentaja korjaa
   johdon.
5. PATTERIT OVAT KYLMIA (ASUNTO 9), klo 23:20, NORMAALI,
   saevy IKAANTYNYT. Automaatioasentaja 160 EUR / 45 min (turha).
   Aiheeton ilmoitus: patterit ovat lampimia ja verkko kunnossa,
   vikaa ei ole. Kirjaa tarkistus huoltokirjaan (lyhyt kirjaus
   riittaa), niin tehtava on VALMIS eika maksa mitaan.
6. ILMA TUNTUU TUKEVALTA (ASUNTO 6), klo 23:40, NORMAALI,
   saevy VALINPITAMATON. LVI-asentaja 180 EUR / 60 min.
   Ilmanvaihtokoneen suodatin on tukossa: paine-ero 240 Pa
   (terveessa tilassa 80 Pa). Vaihda suodatin itse
   ilmanvaihtokonehuoneessa (VAIHDA SUODATIN, 10 min).
7. PATTERIT OVAT KYLMIA (ASUNTO 2), klo 00:00, KIIREELLINEN,
   saevy VALINPITAMATON. LVI-asentaja 220 EUR / 75 min.
   Moottorinsuoja on lauennut sahkopaakeskuksessa: pumppu seisoo.
   Pumpun paneeli neuvoo tarkistamaan sahkopaakeskuksen. Palauta
   moottorinsuoja sahkopaakeskuksen paneelista (PALAUTA
   MOOTTORINSUOJA, 5 min), niin pumppu kaynnistyy ja tehtava on
   VALMIS.

Yo 5 ja uudet viat (0.21.0)
---------------------------

Viides yo (YO 5/5) tuo seitseman uutta tehtavaa ja vikatyypit
21-27. Ilmoitusajat vaihtelevat siemenen mukaan; skriptitilassa
(siemen 4242) yo 5:n ilmoitukset tulevat klo 22:11, 22:40, 22:56,
23:09, 23:21, 23:54 ja 00:32.

1. ILMA ON TUKEVA (ASUNTO 5), NORMAALI, saevy VALINPITAMATON.
   SAHKOMIES 190 EUR / 60 min. Ilmanvaihtokoneen sulake F1 on
   palanut: kone seisoo eika aaneta kuulu. Paneelista voit vaihtaa
   sulakkeen itse (VAIHDA SULAKE, 5 min), jolloin kone kaynnistyy
   ja tehtava on VALMIS. Yleismittari (M paneelissa) nayttaa
   sulakkeen tilan.
2. ILMANVAIHTO SEISOO (ASUNTO 11), KIIREELLINEN, saevy TEKNINEN.
   SAHKOMIES 240 EUR / 75 min. Ilmanvaihtokoneen kontaktori on
   rikki: kone seisoo, sulake on ehja. Kontaktoria ei voi vaihtaa
   itse; paneeli ja yleismittari kertovat, etta kontaktori ei veda.
   Tehtava on KIIREELLINEN ja hoitamaton aiheuttaa
   ilmanvaihtokatkon.
3. PATTERIT OVAT HAALEITA (ASUNTO 1), KIIREELLINEN, saevy
   IKAANTYNYT. LVI-asentaja 160 EUR / 45 min. Lammitysverkon sihti
   on tukossa: virtaus ja teho ovat 50 %. Puhdista sihti itse
   lammanjakohuoneessa (PUHDISTA SIHTI, 10 min).
4. ILMA TUNTUU TUKEVALTA (ASUNTO 7), NORMAALI, saevy TEKNINEN.
   LVI-asentaja 140 EUR / 45 min. IV:n paine-eroanturin letku on
   irti: automaatio nayttaa paine-eroksi 240 Pa ja suodatin nayttaa
   tukkeutuneelta, vaikka suodatin on puhdas ja todellinen paine-ero
   on 80 Pa. Kiinnita letku itse ilmanvaihtokonehuoneessa
   (KIINNITA ANTURIN LETKU, 5 min).
5. VETTA LATTIALLA (ASUNTO 4), VALITON, saevy HYSTERINEN. LVI-
   asentaja 200 EUR / 60 min. Asunnon paaneventtiili vuotaa:
   kylpyhuoneessa on vetta lattialla. Sulje asunnon paaneventtiili
   itse asunnossa 4 (5 min), jolloin vuoto lakkaa ja tehtava on
   VALMIS. Hoitamaton vika aiheuttaa asunnon vesivuodon (200 EUR).
6. PATTERI ON KYLMAA (ASUNTO 6), NORMAALI, saevy ASUKAS ITSE.
   LVI-asentaja 120 EUR / 45 min. Asukas on itse sulkenut oman
   patteriventtiilinsa. Avaa patteriventtiili itse asunnossa 6
   (PATTERI (ASUNTO 6), 5 min).
7. NAAPURIN ILMOITUS (ASUNTO 10), NORMAALI, saevy NAAPURI.
   LVI-asentaja 130 EUR / 45 min. Naapuri ilmoittaa toisen asunnon
   puolesta; tarkistus osoittaa, etta vikaa ei ole. Kirjaus sulkee
   tehtavan. Jos asiaa ei ole kirjattu 15 min kuluttua, naapuri
   soittaa uudelleen (SOITTO UUDELLEEN).

Yo 7 ja uudet huoltotyot (0.23.0)
---------------------------------

Seitsemas yo (YO 7/7) on kampanjan viimeinen yo. Sen mallipohja on
31 32 33 34 35 0 23 ja ilmoitusajat (siemen 0) ovat 10, 30, 50, 70,
90, 0 ja 40 min yon alusta. Uudet vikatyypit:

1. PATTERI ON YLHAALTA KYLMAA (ASUNTO 3), NORMAALI, saevy
   IKAANTYNYT. LVI-ASENTAJA 110 EUR / 45 min. Patterissa on ilmaa:
   ylhaalta kylma, alhaalta hieman lampimampi. Ilmaa patteri
   asunnossa 3 (ILMAA PATTERI, 4 min).
2. PORRASHUONEEN LAMPPU ON PIMEA, EI KIIREELLINEN, saevy
   IKAANTYNYT. SAHKOMIES 90 EUR / 30 min. Porrashuoneen B 1.
   kerroksen valaisin on palanut. Vaihda lamppu itse (VAIHDA LAMPPU,
   5 min, varaosa 12 EUR budjetista).
3. LAMMIN VESI VIIVYTTAA (ASUNTO 5), NORMAALI, saevy
   VALINPITAMATON. LVI-ASENTAJA 110 EUR / 45 min. Kayttovesikieron
   pumppu seisoo ja lammin vesi jaahtyy putkiin. Kaynnista pumppu
   lammanjakohuoneesta (KAYNNISTA KAYTTOVESIPUMPPU, 5 min).
4. SAHKOT POIS PAALTA (ASUNTO 9), NORMAALI, saevy
   VALINPITAMATON. SAHKOMIES 120 EUR / 45 min. Asunnon 9 sulake on
   palanut. Palauta sulake sahkopaakeskuksesta (PALAUTA SULAKE,
   5 min).
5. KELLARIN VALO ON VAARAN VARINEN, EI KIIREELLINEN, saevy
   PUHELIAS. SAHKOMIES 90 EUR / 30 min. Asukas valittaa kellarivalon
   varista. Valo palaa normaalisti eika vikaa ole: kirjaus sulkee
   tehtavan.
6. PATTERI ON KYLMA (ASUNTO 12), itse avattava patteriventtiili.
7. PATTERIT OVAT HAALEITA (ASUNTO 1), itse puhdistettava sihti.

Tyokaveri, paivystyshaasteet, palaute ja paivakirja (0.23.0)
-----------------------------------------------------------

- Tyokaveri apuun: huoltokirjassa A soittaa paivystavalle
  tyokaverille. Puhelu maksaa 90 EUR huoltobudjetista,
  tyokaveri saapuu 50 min kuluttua ja hoitaa tehtavan 5 minuutissa
  (sihti ja IV:n anturin letku 10 min). Han hoitaa vain
  yksinkertaisia itse korjattavia tehtavia ja aiheettomia
  tarkistuksia; sahko-, automaatio- ym. ammattilaisvikoihin han ei
  koske. Yossa han ehtii hoitaa rauhallisella 2, tavallisella ja
  kiireisella 1 tehtavan. Kun han valmistuu, peli nayttaa
  TYOKAVERI KAYVI -ilmoituksen ja asukas kiittaa.
- Paivystyshaasteet: aloitusvalikon HAASTEET avaa valikon, jossa on
  kolme kiinteaa haastetta:
  - KOYHA YO: yo 4, budjetti 400 EUR, hoida vahintaan 6/7 tehtavaa.
  - PUHDAS POYTA: yo 5, ei yhtaan lisalaskua (ei seuraamusta
    hoitamattomasta vakavasta viasta).
  - KOKO KAMPANJA: 7 yota, hoida vahintaan 43/46 tehtavaa, kulut
    enintaan 3500 EUR.
  Haasteissa on kiinteat ilmoitusajat (siemen 0), vaikeustaso
  TAVALLINEN ja tulos kirjataan tilastoihin haasteen nimella.
- Aamun palaute ja paivakirja: yon yhteenveto nayttaa tehtavien
  lisaksi asukkaiden palautteen (2-4 kommenttia) ja sanalliset
  arviot asukkaista (VALITTAVIA / KAHDEN VAILILLA / TYYTYVAISIA /
  KIITTELEVIA) ja talon kunnosta (HEIKENTYNYT / VALITTAVA / HYVA).
  J avaa paivakirjan, jossa on yhteenveto menneista oista ja
  loppuyhteenvedossa koko kampanjan paivakirja seka haasteen tulos
  ONNISTUI / EI ONNISTUNUT.
- Visuaaliset vihjeet: porrashuoneen pimea lamppu, lammikot vuotavan
  patteriventtiilin alla (asunto 12) ja asunnon 4 paaventtiilin luona,
  ilmanvaihtokoneen puhallin pyorii tai pysahtyy ja suodatin tummuu
  konehuoneessa seka rakennusautomaation paneelin ja sahkoppakeskuksen
  merkkivalot. Automaation paneelin halytysvalo palaa, kun
  lammityspuolella on vika tai varoitus.

Yo 6 ja anturiviat, vaihe 3 (0.22.0)
------------------------------------

Yo 6 (0.22.0) toi anturiviat, niiden johdinviat ja uudet huoltotyot.
Sen mallipohja on
28 29 30 0 10 23 27 ja ilmoitusajat (siemen 0) ovat 40, 80, 100,
0, 45, 40 ja 120 min yon alusta. Uudet vikatyypit:

1. PATTERIT HEHKUVAT (ASUNTO 8), NORMAALI, saevy IKAANTYNYT.
   AUTOMAATIOASENTAJA 150 EUR / 60 min. Paluuveden anturin
   johdinvika: automaatio lukee paluuvedeksi 0 C ja nostaa
   menoveden tavoitteen 80 C:een. Mittari nayttaa todellisen
   paluuveden ja yleismittari kertoo, etta piiri on auki.
2. ILMA TUNTUU TUKEVALTA (ASUNTO 9), NORMAALI, saevy
   VALINPITAMATON. LVI-ASENTAJA 140 EUR / 45 min. IV:n paine-
   eroanturi on viallinen: automaatio nayttaa 240 Pa ja halyttaa,
   vaikka suodatin on puhdas ja letku kiinni. Todellinen paine-ero
   on 80 Pa.
3. PATTERIT OVAT HAALEITA (ASUNTO 2), KIIREELLINEN, saevy
   VALINPITAMATON. LVI-ASENTAJA 190 EUR / 90 min. Paineanturi
   piilottaa matalan paineen: automaatio nayttaa 1.4 bar ilman
   halytysta, mutta mittari nayttaa 0.7 bar ja patterit ovat
   haaleita.
4. PATTERI ON KYLMA (ASUNTO 12): avaa patteriventtiili itse
   (5 min).
5. PUMPPU SEISOO (ASUNTO 4): kaynnista pumppu itse (5 min).
6. LAMMITYSVERKON SIHTI ON TUKOSSA (ASUNTO 1): puhdista sihti
   itse (10 min).
7. NAAPURIN ILMOITUS (ASUNTO 10): aiheeton tarkistus, kirjaus
   sulkee tehtavan.

Paluuanturin johdinvian aikana automaatio nayttaa paluuvedeksi 0 C
ja menoveden tavoite on 80 C (todellinen meno 80 C ja paluu 76 C).
Paineanturin piilottaessa matalan paineen automaatio nayttaa
1.4 bar (ei halytysta), mutta todellinen paine on 0.7 bar:
lamponsiirto on 60 % ja patterit haaleita. IV:n viallinen paine-
eroanturi nayttaa 240 Pa, vaikka todellinen paine-ero on 80 Pa.

Karttanakyma (P)
----------------

P avaa karttanakyman pelin aikana. Kartta nayttaa kerrospiirroksena
3., 2. ja 1. kerroksen, kellarikerroksen ja pihan. Jokainen huone
on oma laatikko:

- Kaydyt huoneet nayttavat huoneen nimen (esim. ASUNTO 12,
  LAMMONJAKOHUONE, KELLARI).
- Kaymattomat huoneet nayttavat "?".
- Oma huone on kehystetty keltaisella ja siina lukee OLET TASSA.
- Porrashuoneet nayttavat sanan PORTAAT.
- Avoimien tehtavien numerot (1-7) nayttavat huoneen, jossa vika
  on. Numeron vari kertoo kiireellisyyden tai sen, etta tehtava on
  jo kirjattu tai tilattu.

Kartta suljetaan painamalla P, Enter tai Esc. Kaydyt huoneet
merkittyvat aina, kun astut huoneeseen, ja ne tallentuvat
VISITED-riville. Uusi peli aloittaa kartan tyhjasta ja merkitsee
lammanjakohuoneen kaydyksi.

Itse korjattavat viat
---------------------

Pelaaja voi hoitaa itse (Enter kohteen edessa):

- PATTERI (ASUNTO 12): avaa tai sulje patteriventtiili, 5 min.
  Avaus korjaa kylman patterin (tehtava 1 yoilla 1 ja 3).
  Sulku lopettaa vuodon (patteriventtiili vuotaa, yo 4).
- KIERTOVESIPUMPPU: kaynnista pumppu, 5 min. Kaynnistys hoitaa
  pysahtyneen pumpun (yo 2 ja yo 6) ja hiljentaa kolinan kasin
  (pumppu pysahtyy silti uudelleen 2 tunnin kuluttua). Jos
  moottorinsuoja on lauennut, paneeli neuvoo tarkistamaan
  sahkopaakeskuksen.
- ILMANVAIHTOKONE: vaihda suodatin, 10 min (yo 4); vaihda
  palanut sulake F1, 5 min (yo 5); kiinnita irronnut anturin letku,
  5 min (yo 5).
- SAHKOPAAKESKUS: palauta moottorinsuoja, 5 min. Pumppu
  kaynnistyy samalla (yo 4).
- LAMMITYKSEN SIHTI (lammanjakohuone): puhdista sihti, 10 min
  (yo 5 ja yo 6).
- ASUNNON PAANEVENTTIILI (asunto 4): sulje paaneventtiili, 5 min
  (yo 5).
- PATTERI (ASUNTO 6): avaa asukkaan sulkema patteriventtiili, 5 min
  (yo 5).

Itse tehdyista toimenpiteista ei mene huoltobudjetin maksua.

Erikoistyokalut
---------------

TYOKALUKARRYSTA (lammanjakohuone) saa edelleen LAMPOMITTARIN.
Siita voi ostaa myos kaksi erikoistyokalua huoltobudjetista:

- LAMPOKAMERA, 300 EUR: kosketon lampotilamittaus. Mittaa
  patterit, pumppuputket ja meno- ja paluuputket samalla
  L-nappaimella kuin lampomittari. Nayttaa saman lampotilan kuin
  lampomittari ja toimii myos muiden asuntojen pattereille.
- YLEISMITTARI, 200 EUR: tarkistaa anturien piirit (L tai
  paneelin komento). Nayttaa "YLEISMITTARI: MENOANTURIN PIIRI
  AUKI. JOHDINVIKA." tai "YLEISMITTARI: MENOANTURIN PIIRI EHJA."
  Silla voi varmentaa menoanturin johdinvian (yo 4) ja paluuveden
  anturin johdinvian (yo 6: "YLEISMITTARI: PALUUANTURIN PIIRI AUKI.
  JOHDINVIKA."). Viallisesta paine- tai paine-eroanturista se
  kertoo "YLEISMITTARI: PAINEANTURI VIALLINEN." tai
  "YLEISMITTARI: PAINE-EROANTURI VIALLINEN.".
  Ilmanvaihtokonehuoneessa yleismittari (M paneelissa) kertoo
  myos, onko koneen sulake ehja vai onko kontaktori rikki (yo 5).

Ostokset maksetaan yon huoltobudjetista (shift_spend_tools), ja
ne tallentuvat (WORLD-rivi). Ilman tyokaluja vian voi silti
selvittaa mittarinakyman ja analogisten mittareiden ristiintarkistuksella.

Vaikeustasot
------------

Uuden pelin alussa valitaan vaikeustaso. Viat ja mittaukset ovat
aina samoja eika niissa ole satunnaislukuja; vain ilmoitusajat
vaihtelevat tallennetun siemenen mukaan (0.21.0). Tasot:

- RAUHALLINEN (indeksi 0): budjetti 1200 EUR/yo, asentaja saapuu
  45 min kuluttua.
- TAVALLINEN (indeksi 1): budjetti 1000 EUR/yo, asentaja saapuu
  60 min kuluttua. Ennallaan oleva perustaso.
- KIIREINEN (indeksi 2): budjetti 900 EUR/yo, asentaja saapuu
  90 min kuluttua ja ilmoitukset tulevat puolta nopeammin.

Taso tallentuu tallennukseen (DIFFICULTY-rivi) ja nakyy pelin
valikoissa. Uusi peli valitsee aina vaikeustason ennen
tallennuspaikkaa.

Tallennus ja lataus

Menoveden lampotila-anturin vian huomaa ristiriidasta: automaation
naytto nayttaa MENOVESI 45 C ja VENTTIILI 0 %, mutta analogiset
mittarit nayttavat MENOVESI 22 C ja PALUUVESI 22 C seka tehon
0 kW. Kosketusmittarilla mitattuna putket ovat 22 C. Paluuvesi
22 C ja venttiili 0 % kertovat, etta automaatio on sulkenut
venttiilin vaaran anturalukeman takia. Anturin vaihtaa
AUTOMAATIOASENTAJA.

Ulkolampotila-anturin vian huomaa ristiriidasta: automaatio nayttaa
ULKOLAMPO 10 C ja TAVOITE 30 C, mutta ulkona on pakkanen ja
analogiset mittarit nayttavat MENOVESI 30 C ja PALUUVESI 26 C
(terveessa tilassa 42 C ja 38 C).

Kayttoveden lampotila-anturin vian huomaa ristiriidasta: automaation
KAYTTOVESI-laatikko nayttaa LAMPOTILA 58 C ja TAVOITE 58 C, mutta
kayttoveden kiekkomittari nayttaa todellista lampotilaa 22 C.

Huoltokirja (K): valitse tehtava nuolinappaimilla ja paina Enter.
Valitse kirjaus:
- LYHYT KIRJAUS, 1 MIN
- TARKKA LUOVUTUSKIRJAUS, 3 MIN (havainto, toimenpide ja
  jatkotoimenpide seuraavalle vuorolle)

Tehtavan tila on AVOIN, VALMIS (korjattu), KIRJATTU (lyhyt kirjaus),
LUOVUTETTU (tarkka luovutuskirjaus), TILATTU (asentaja tilattu,
tyo kesken) tai HOIDETTU (asentaja korjasi vian). Kirjaaminen ei
pysayta vian pahenemista.

Ammattilaisen tilaaminen
------------------------

Huoltokirjan tehtavalistassa T avaa ammattilaisen tilausnakyman
valitulle tehtavalle. Tehtavalle on yksi sopiva ammattilainen:
LVI-asentaja tai automaatioasentaja. Tilauksen hinta maksetaan
huoltobudjetista, jonka koko on 1000 EUR. Budjettia naytetaan
tilausnakymassa ja vuoron yhteenvedossa.

- Patteri (asunto 12): 150 EUR, tyo 60 min. Turha, koska pelaaja voi
  avata venttiilin itse 5 minuutissa.
- Lammitysverkon paine (asunto 7): 190 EUR, tyo 120 min. Asentaja
  lisaa vetta ja etsii vuodon. Paine palaa normaaliksi.
- Kiertovesipumppu (asunto 9): 250 EUR, tyo 150 min. Asentaja
  korjaa pumpun. Kolina loppuu eika pumppu enaa pysahdy.
- Menoveden lampotila-anturi (asunto 5): 160 EUR, tyo 60 min.
  AUTOMAATIOASENTAJA vaihtaa anturin. Saato toimii jalleen ja verkko
  lampenee.
- Ulkolampotila-anturi (asunto 8): 140 EUR, tyo 60 min.
  AUTOMAATIOASENTAJA vaihtaa anturin. Saatokayra toimii jalleen ja
  patterit lampenevat.
- Kayttoveden lampotila-anturi (asunto 3): 110 EUR, tyo 45 min.
  AUTOMAATIOASENTAJA vaihtaa anturin. Kayttovesi lampenee.

Perushinnat yhteensa 150 + 190 + 250 + 160 + 140 + 110 = 1000 EUR.
Kaikki kuusi tehtavaa voi tilata, kun kirjaukset ovat kunnossa. Yksi
puutteellinen kirjaus nostaa hintaa 50 EUR, jolloin kaikkia tehtavia
ei voi tilata.

Vianrajaus:
- Tarkka luovutuskirjaus (tai korjatun patterin lyhyt kirjaus)
  ennen tilausta pitaa perushinnan.
- Ilman kunnollista kirjausta hintaan lisataan 50 EUR selvityslisa.

Asentaja saapuu noin 60 min kuluttua tilauksesta ja tyo kestaa
45-150 min tehtavan mukaan. Asentajan saapumista ei tarvitse odottaa:
peli ilmoittaa, kun tyo on valmis (ASENTAJA KAYNYT). Ennen
saapumista tilauksen voi perua (C), jolloin maksu palautetaan.
Enter vahvistaa tilauksen. Peruttu tilaus ei maksa mitaan.

Kun kello on 06:00, peli nayttaa yhteenvedon: tehtavien tilat,
huomiot (esim. pysahtynyt pumppu, alhainen paine, puutteellinen
kirjaus) ja sanallisen arvion. Katso kohta Usean yon kampanja:
Enter jatkaa seuraavaan yoon (tai avaa loppuyhteenvedon yo 3:n
jalkeen) ja Esc lopettaa pelin. Tallennus poistetaan vasta
loppuyhteenvedon jalkeen.

Tallennus ja lataus
-------------------

Peli kayttaa kolmea tallennuspaikkaa (0.20.0; tallennusmuoto on
HUOLTO-SAVE 6 versiosta 0.23.0, ja v1-v5-tallennukset luetaan
edelleen). Tiedostot ovat pelin kansiossa
(DOSin nykyisessa hakemistossa):

- paikka 1: HUOLTO.SAV (varmuuskopio HUOLTO.BAK)
- paikka 2: HUOLTO1.SAV (varmuuskopio HUOLTO1.BAK)
- paikka 3: HUOLTO2.SAV (varmuuskopio HUOLTO2.BAK)

Tallennus kirjoitetaan ensin valiaikaiseen tiedostoon (*.TMP). Kun
kirjoitus on onnistunut, vanha tallennus kopioidaan varmuuskopioksi
(*.BAK) ja uusi tiedosto nimetetaan paikalleen. Jos kirjoitus
epaonnistuu, vanha tallennus jaa paikalleen.

- Automaattinen tallennus: uuden pelin alussa ja jokaisen uuden yon
  alussa valittuun tallennuspaikkaan. Jos tallennus epaonnistuu, peli
  nayttaa ilmoituksen "TALLENNUS EPAONNISTUI. TARKISTA LEVY JA
  KANSIO." ja jatkaa vasta Enterin jalkeen.
- Esc-valikko: JATKA, TALLENNA PELI, PAIVAKIRJA, AANET: PAALLA/POIS,
  VOIMAKKUUS: HILJAINEN / NORMAALI / KOVA, OHJEET ja LOPETA.
  TALLENNA PELI kysyy tallennuspaikan ja tallentaa nykyisen tilan;
  viesti "PELI TALLENNETTU." tai virhe "TALLENNUS EPAONNISTUI.".
  LOPETA ei tallenna itse. Jos tallennuspaikassa on jo tallennus, se
  korvataan (vanha jaa .BAK-tiedostoon).
- Tallennukseen tulevat: yo, aloitusyo, ilmoitusaikojen siemen ja
  ajat, kulunut aika, pumpun ajastus, huoltobudjetti, seitseman
  tehtavapaikan kirjaukset, kuittaukset, tilaukset ja hinnat,
  pahentumismerkinnat, vakavien vikojen seuraukset, vaikeustaso, paras
  yotulos, anturitilat (myos paluuveden johdinvika ja paineanturin
  tila), ilmanvaihdon tila (suodatin, sulake, kontaktori, letku ja
  paine-eroanturi), lampoverkon sihti, asunnon paaneventtiili ja
  vuoto, tyokalut ja lampomittari, aanen mykistys ja voimakkuus,
  paivakirjan yoraportit (NREPORTS/NREPORT), haasteen tila
  (CHALLENGE), tyokaverin soitot (COLLEAGUE ja seitseman COL-rivia),
  porrasvalon ja asuntokeskuksen sulakkeen tila (WORLD 6 kenttaa)
  seka kaydyt huoneet (VISITED), huone, hahmon sijainti ja suunta.
  Nopeutettu kello ei tallennu: lataus alkaa aina 1x-nopeudella.
- Tallennus on tekstitiedosto (otsikko HUOLTO-SAVE 6, rivit NIGHT,
  ELAPSED, PUMP_STOP, BUDGET_LEFT, BUDGET_SPENT, SPENT_TOTAL,
  HANDLED_TOTAL, BESTNIGHT, DIFFICULTY, STARTNIGHT, SEED, CHALLENGE,
  DEFS, seitseman TASK-rivia, WORSE, REPORT, CONSEQ, NREPORTS ja
  NREPORT-rivit, COLLEAGUE ja seitseman COL-rivia, HEAT (19 kenttaa),
  AUDIO, WORLD (kuusi kenttaa: karry, lampomittari, lampokamera,
  yleismittari, porrasvalo ja asuntokeskuksen sulake), IV (viisi
  kenttaa), PLAYER, VISITED ja END).
- Vanhat tallennukset ladataan yha: 0.16.0-0.17.0 (HUOLTO-SAVE 1),
  0.20.0 (HUOLTO-SAVE 2), 0.21.0 (HUOLTO-SAVE 3), 0.22.0
  (HUOLTO-SAVE 4) ja 0.23.0:n ensimmainen muoto (HUOLTO-SAVE 5).
  Puuttuvat kentat saavat oletusarvot (aloitusyo 1, siemen 0,
  seuraukset 0, uudet viat 0, paine-eroanturi 0, kaydyt huoneet
  tyhjat, ei haastetta, ei yoraportteja, ei tyokaverin soittoja).
- Rikkinainen, puuttuva tai vaaralla arvolla oleva tallennus
  hylataan eika nykyinen tila muutu. Tarkistus tehdaan ensin
  valiaikaiseen rakenteeseen.

Tilastot
--------

Valmiit kampanjat tallennetaan tiedostoon HUOLTO.REC (0.23.0:ssa
otsikko HUOLTO-STATS 3). Tiedosto sisaltaa valmiiden kampanjoiden
maaran (CAMPAIGNS), suurimman hoidettujen tehtavien maaran
(BEST_HANDLED), parhaan yhden yon tuloksen (BEST_NIGHT),
pienimman kampanjan kokonaiskulun euroina (LOWEST_SPENT) ja
20 viimeisimman kampanjan historian (HISTORY ja CAMPAIGN-rivit:
hoidetut, paras yo, kulut, vaikeustaso, yojen maara, paivamaara ja
haasteen koodi KOYHA_YO / PUHDAS_POYTA / KOKO_KAMPANJA). Aloitusvalikko nayttaa tiivisteen
("TILASTOT: KAMPPANJOITA n PARAS x/46 PARAS YO y HALVIN z EUR"),
jos kampanjoita on, ja TILASTOT-valinta avaa koko historian ja
ennatykset sisaltavan tilastoruudun. Vanhat HUOLTO-STATS 1 ja 2
-tiedostot luetaan yha. Harjoittelutilassa (aloitusyo 2-7) pelattua
kampanjaa ei lisata tilastoihin; tavallinen yon 1 alusta aloitettu
peli ja kaikki haasteet lisataan. Rikkinainen tiedosto ohitetaan eika esta
pelaamista. Kirjoitus tehdaan valiaikaistiedoston (HUOLTO.STX)
kautta.

Tiedostot
---------

src/main.c        ohjelman alku, pelisilmukka ja testit
src/video.c       VGA Mode 12h ja piirtaminen
src/font.c        5 x 7 pikselin kirjasin (skaalaus 1 ja 2)
src/input.c       nappaimiston luku
src/audio.c       AdLib/OPL2-aanet, pumpun hurina, mykistys,
                  aanenvoimakkuus ja taustaaanet
src/map.c         huoneet, kartat, ovet ja tormaystarkistus
src/player.c      pelihahmo ja liikkuminen
src/ui.c          kayttoliittymapaneelit
src/world.c       esineet, inventaario ja tehtavat (27 kohdetta)
src/heating.c     lammanjakokeskuksen simulaatio, sihti, asunnon
                  paaneventtiili, patterin ilmalukko,
                  kayttovesikieron pumppu ja saan muutos
src/meter_view.c  mittarinakyma ja kiekkomittarit
src/shift.c       yovuoron kello, viat (36 vikatyyppia, 7 yota),
                  tehtavien tilat, kirjaukset, ammattilaistilaukset,
                  huoltobudjetti, vaikeustasot, paheneminen,
                  siemenpohjaiset ilmoitusajat, seuraukset,
                  tyokaveri, paivystyshaasteet, yoraportit ja palaute
src/shift_view.c  huoltokirja, ilmoitusnakyma, ammattilaisen
                  tilausnakyma, ASENTAJA KAYNYT -ilmoitus,
                  tyokaverin ilmoitus, paivakirja ja yhteenvetonakyma
src/iv.c          ilmanvaihtokoneen suodatin, paine-ero, sulake,
                  kontaktori ja anturin letku
src/help.c        ohjeruutu (H ja OHJEET)
src/stats.c       kampanjatilastot ja historia (HUOLTO.REC, STATS 3)
src/save.c        tallennus ja lataus (3 tallennuspaikkaa, save v6,
                  lukee v1-v6, varmuuskopio, tallennuspaikan tiedot),
                  tilannekuvat
src/script.c      skriptattu pelitestaus (HUOLTO.EXE play)
src/test23.c      0.23.0:n testit (yo 7, tyokaveri, haasteet, palaute,
                  paivakirja, tallennus v6, tilastot v3)
KAYTTOEHDOT.TXT   kayttoehdot (viihdekaytto, ei takuuta, vastuu)
scripts/          esimerkkiskriptit SMOKE.TXT ja LOAD.TXT
Makefile          kaannos (Open Watcom, medium-malli -mm)
build/            kaannoksen tulos (HUOLTO.EXE)

Kaannos (Linux, Open Watcom 2.x)
--------------------------------

Asenna Open Watcom 2.x esimerkiksi hakemistoon /tmp/watcom.
Sitten:

    cd HUOLTOMIES
    make

Valmis ohjelma: build/HUOLTO.EXE.

Jos Watcom on muualla, anna polku:

    make WATCOM=/polku/watcom

Ajo DOSBoxissa
--------------

Kopioi build/HUOLTO.EXE esimerkiksi hakemistoon C:\HUOLTOMIES.
Kaynnista DOSBox (esim. DOSBox-Staging) ja kirjoita:

    HUOLTO.EXE

Jos piirto tuntuu hitaalta, aseta DOSBoxin suoritinsyklit suuriksi
(cycles=max). Aanet kuuluvat, jos DOSBoxin aani on paalla (AdLib/OPL2
on oletuksena kaytossa).

Paketti HUOLTOMIES-V0.23.0.ZIP sisaltaa tiedostot HUOLTO.EXE,
README.TXT, VERSIOHISTORIA.TXT, KAYTTOEHDOT.TXT ja LICENSE. DOSBox-X
toimii samalla tavalla: asenna DOSBox-X, luo hakemisto C:\HUOLTOMIES,
kopioi tiedostot siihen, kaynnista DOSBox-X ja kirjoita C: -> cd
\HUOLTOMIES -> HUOLTO.EXE. Jos aani puuttuu, valitse DOSBox-X:n
aanilaitteeksi AdLib/OPL2 tai Sound Blaster.

Automaattiset testit
--------------------

    HUOLTO.EXE test

Testi kayttaa hahmon seiniin ja esteisiin, tarkistaa esineen
tunnistuksen, tavaroiden poimimisen, mittaritaulun avaamisen,
koko talon (24 huonetta, kaikki 46 ovilinkkia, ovien kohdehuoneet
ja saapumispaikat, huonekohtaiset kohteet, ruutujen tormaykset ja
kavelyreitit pihalta porrashuoneisiin A ja B, asuntoihin 1, 6, 11
ja 12, kellariin, lammanjakohuoneeseen, ilmanvaihtokonehuoneeseen,
sahkopaakeskukseen ja varastoon, muiden asuntojen patterit ja niiden
tilat, 24 kohdetta, myos kaikki saman tilan koneet, kaapit ja hyllyt)
seka lammanjakokeskuksen simulaation (terve tila, pysahtynyt pumppu,
matala paine, jumittunut saatoventtiili seka viallinen menoveden,
ulkolampotilan ja kayttoveden lampotila-anturi). Lisaksi se
tarkistaa yovuoron aloitustilan (kello 22:00 ja kuusi vikaa),
nopean liikkumisen ja nopean ajan (F, 8x), pumpun pysahtymisen
klo 02:00, uudelleenkaynnistyksen ja uuden
pysahtymisen, vuoron paattymisen klo 06:00 seka kirjausten
ajankayton, tehtavien tilat ja vikailmoitukset (saapumisajat,
kiireellisyydet, asuntojen 5, 8 ja 3 ilmoitukset ja kuittaus) seka
ammattilaisen tilaamisen (hinta vianrajauksella ja ilman, budjetti
1000 EUR, peruutus ennen saapumista, korjaukset, tehtavat 5 ja 6,
ilmoitus ja yhteenvedon huomiot),
lampomittarin (saanti, mitattavat kohteet, patterin mittaus ennen ja
jalkeen venttiilin avaamisen, pumpun mittaus kaydessa ja seistessa
seka meno- ja paluuputken mittaus mittarinakymassa) seka
aani-moduulin savutestin (OPL2-kirjoitukset eivat jumita). Tulostaa
TEST OK tai
TEST FAIL ja kirjoittaa kuvan tiedostoon TESTIMG.RAW (640x480 tavua).
Tallennuksen testit kayttavat tiedostoa HUOLTO.TST ja
tallennuspaikkatestit nimia HT.SAV, HT1.SAV ja HT2.SAV
(varmuuskopioineen); tilastotestit kayttavat tiedostoa HUOLTO.TSR.
Testit poistavat kayttamansa tiedostot lopuksi eivatka koske pelaajan
tallennuksiin. Ne tarkistavat tallennuksen ja latauksen, puuttuvan ja
rikkinaisen tiedoston (vaara otsikko, tuntematon rivi, puuttuva END,
vaara arvo, puuttuva DEFS-rivi, vaara tai kahdesti oleva vikakoodi,
HEAT-rivin anturitila 3), save_valid- ja save_clear-toiminnot,
kirjoitusvirheen seka uuden pelin nollauksen (uusi rivi
"TEST save=1"). Usean yon testit (uusi rivi "TEST nights=1")
tarkistavat yon paattamisen ja idempotenttisuuden, keskeneraisen
tilauksen valmistumisen, siirretyt tehtavat, yon 2 ja 3 tuoreet
mallipohjat (DEFS 6 7 10 3 4 12 ja 0 11 2 13 8 9), viat U1-U8,
kirjaukset, hinnat, korjaukset, huomiot, budjetin, kellon
nollauksen, usean yon tallennuksen ja latauksen, 0.16.0-tallennuksen,
kaikkien 46 tehtavan seitseman yon kampanjan (myos yo 5:n viat 21-27,
yo 6:n viat 28-30, itse korjaukset ja yo 6:n loppuyhteenveto) seka
loppuyhteenvedon arvosanan. Lisatesti (uusi rivi "TEST extra=1 tools=1 diff=1
worse=1 save2=1 stats=1") kattaa 0.20.0:n: vikatyyppien 14-20
aloitustilat, itse korjattavat kohteet (venttiilin sulku, suodattimen
vaihto, moottorinsuojan palautus, aiheettoman ilmoituksen kirjaus),
erikoistyokalut (lampokamera, yleismittari ja ostot budjetista),
vaikeustasot (budjetit, asentajan saapumisajat, KIIREINEN puolittaa
ilmoitusajat), pahenemisen (50 EUR lisamaksu ja huomiot),
tallennuksen v2-kierroksen, kolme tallennuspaikkaa, varmuuskopion,
v1-tallennuksen yhteensopivuuden seka tilastotiedoston HUOLTO.REC.
Saman lisatestin 0.21.0-osuus kattaa ilmoitusaikojen siemenen (siemen
0 = kiinteat ajat, muut siemenet vaihtelevat ajat ja kuittaukset),
saan muutoksen (-5 -> -18 C ja menoveden tavoite), vikatyypit 21-27
ja niiden itse korjaukset, vakavien vikojen seuraukset (kirjaus ei
riita, nelja lisalaskutyyppia), harjoittelutilan (aloitusyo 1-7, vain
yo 1 ja haasteet tilastoihin), aanenvoimakkuuden, tallennuksen v4-kierroksen,
tallennuspaikan tiedot (save_slot_info), v2- ja v3-tallennusten
yhteensopivuuden seka HUOLTO-STATS 2:n historian ja vanhan
v1-tilastotiedoston. Lisaksi 0.22.0:n testit kattavat paluuveden
anturin johdinvian (automaatio 0 C, tavoite 80 C, todellinen meno
80 C ja paluu 76 C), paineanturin piilottaman matalan paineen
(automaatio 1.4 bar, todellinen 0.7 bar, teho 30 kW), IV:n
viallisen paine-eroanturin (80 Pa / 240 Pa), uusien vikojen
huomiot, yleismittarin uudet ilmoitukset, yo 6:n tehtavat ja
loppuyhteenvedon, kartan kaydyt huoneet (map_visit_room,
visited-maski, tallennus ja lataus) seka tallennuksen
ehdot (vaara paluuanturin tila, paineanturin tila, IV:n anturilipuke
ja kaytyjen huoneiden maski).

Uusi testirivi "TEST v23=1" (src/test23.c) kattaa 0.23.0:n: yo 7:n
uudet viat 31-35 ja niiden itse korjaukset (ilmaaminen, lampun
vaihto 12 EUR, kayttovesipumpun kaynnistys, sulakkeen palautus,
aiheeton kellarivaloilmoitus), tyokaverin soitot, rajat ja palkkiot,
paivystyshaasteet (KOYHA YO, PUHDAS POYTA, KOKO KAMPANJA seka
niiden onnistuminen ja epaonnistuminen), aamun palautteen ja
yoraportit, paivakirjan tekstit, tallennuksen v6-kierroksen
(haaste, yoraportit, tyokaverin soitot) ja v5-tallennuksen
lukemisen (ei COLLEAGUE- eika COL-riveja), tilastotiedoston
HUOLTO-STATS 3:n haastetiedot seka lammityksen ja talon uudet
tilat.

    HUOLTO.EXE play <skripti>

Ajaa pelia skriptatulla nappaimisto-ohjauksella (esim. SMOKE.TXT)
ja kirjoittaa tuloksen tiedostoon PLAY.LOG. Skripti voi painaa
nappaimia, odottaa ruutuja, siirtaa kelloa (ADVANCE), ottaa kuvia
(RAW), kirjoittaa tilan (DUMP) ja tarkistaa pelin arvoja (CHECK).
Skriptitilassa seinakello ei juokse, joten ajo on toistettava.
Ohjeet: muistiot/ai-testaus.md.

    HUOLTO.EXE shots

Piirtaa kahdeksankymmentaseitseman nayttokuvaa tiedostoihin SHOT1.RAW -
SHOT87.RAW. Kuvat 1-30: lammanjakohuone, tehtavalista, inventaario,
pumpun paneeli, patterin paneeli asunnossa 12 ennen korjausta ja
korjauksen jalkeen, mittarinakyma terveessa tilassa, mittarinakyma
matalalla paineella, mittarinakyma pysahtyneella pumpulla, huoltokirjan
tehtavalista, kirjausvaihtoehdot, vuoron yhteenveto, kaksi
puhelinilmoitusta, tehtavalista kuuden ilmoituksen jalkeen,
ammattilaisen tilausnakyma ilman vianrajausta, ASENTAJA KAYNYT
-ilmoitus, vuoron yhteenveto ammattilaiskulujen jalkeen, porrashuone
A 1. kerros (SHOT19), asunto 12 (SHOT20), mittarinakyma anturivian
aikana (SHOT21: automaatio nayttaa menovedeksi 45 C, mittarit 22 C),
mittarinakyma kosketusmittauksen tuloksella (SHOT22), puhelinilmoitus
tehtavasta 4 (SHOT23), huoltokirja neljalla tehtavalla klo 23:00
(SHOT24), mittarinakyma ulkolampotila-anturin vian aikana (SHOT25:
automaatio nayttaa ULKOLAMPO 10 C ja TAVOITE 30 C, mittarit 30/26 C),
mittarinakyma kayttoveden lampotila-anturin vian aikana (SHOT26:
kiekkomittari 22 C, automaation LAMPOTILA 58 C), puhelinilmoitus
tehtavasta 5 (SHOT27), huoltokirja kuudella tehtavalla (SHOT28),
peliruutu nopean ajan merkinnalla (SHOT29) ja Esc-valikko
(SHOT30: JATKA, TALLENNA PELI, AANET, OHJEET, LOPETA). Uudet kuvat 31-43: piha ja talon julkisivu
(SHOT31), piha sisaankaynti A:n edessa (SHOT32), porrashuone B
1. kerros (SHOT33), asunnot 1-4 (SHOT34-SHOT37), asunnon 1 muun
patterin paneeli (SHOT38), asunto 6 (SHOT39), kellari (SHOT40),
ilmanvaihtokonehuone (SHOT41), sahkopaakeskus (SHOT42) ja varasto
(SHOT43). Kuvat 44-45: aloitusvalikko tallennuksen kanssa
(SHOT44: UUSI PELI, JATKA PELIA, HARJOITTELU, TILASTOT, OHJEET,
LOPETA) ja Esc-valikko
tallennusviestilla "PELI TALLENNETTU." (SHOT45). Huonekuvissa nakyy
huoneen nimi. Suunnitelmassa olleet SHOT31 ja SHOT32 siirtyivat
kuviksi SHOT44 ja SHOT45, koska versio 0.15.0 kaytti kuvat 31-43. SHOT3 (inventaario) ja
SHOT4 (pumpun paneeli) nayttavat lampomittarin kaytto-ohjeen.
Kuvat 46-57 (0.17.0): yon 2 tehtavalista siirretyilla tehtavilla
(SHOT46), huoltokirja yon 2 alussa (SHOT47), U1: saatoventtiili
jumissa (SHOT48), U2: paluuveden anturi 45 C (SHOT49), U3:
ulkoanturi -25 C (SHOT50), U4: kayttovesianturi 22 C ja vesi 75 C
(SHOT51), loppuyhteenveto URAN YHTEENVETO (SHOT52), yon 2 tuore
mallipohja 6 7 10 3 4 12 (SHOT53: U1, U2, U5 ja U7), U5: pumppu
pysahtynyt (SHOT54), U6: paluuveden anturi 25 C (SHOT55), U7:
kayttovesianturi 45 C ja vesi 75 C (SHOT56) ja U8: menoanturi 60 C
ja todellinen meno 22 C (SHOT57). Aloitusvalikon JATKA PELIA
-rivilla on myos yonumero (YO 1/4). Kuvat 58-68 (0.20.0):
tallennuspaikan valinta (SHOT58), vaikeustason valinta (SHOT59),
ohjeruutu (SHOT60), Esc-valikko aanet mykistettyna (SHOT61),
tyokalukarry lampokameran oston jalkeen (SHOT62), paineanturin vika
mittarinakymassa (SHOT63), yo 4:n ilmoitus seitsemasta tehtavasta
(SHOT64), yo 4:n tehtavalista seitsemalla tehtavalla (SHOT65), yo 4:n
huoltokirja (SHOT66), huoltokirja kolmen tilauksen jalkeen (SHOT67)
ja yo 4:n yhteenveto (SHOT68). Kuvat 69-81 (0.21.0): harjoittelun
aloitusyovalikko (SHOT69), aloitusvalikko harjoittelu- ja
tilastovalinnoilla (SHOT70), yo 5:n ilmoitus asunnon 4 vesivuodosta
(SHOT71), yo 5:n tehtavalista (SHOT72), yo 5:n huoltokirja (SHOT73),
IV-koneen palanut sulake (SHOT74), IV-koneen rikki kontaktori
(SHOT75), lammitysverkon tukkeutunut sihti mittarinakymassa
(SHOT76), asunnon 4 vesivuoto ja paaneventtiili (SHOT77), asukkaan
oma suljettu patteriventtiili asunnossa 6 (SHOT78), pakkanen -18 C
ja menoveden tavoite 52 C (SHOT79), tilastoruutu historiolla
(SHOT80) ja yo 5:n yhteenveto hoitamattomien vakavien vikojen
seurauksineen (SHOT81). Kuvat 82-85 (0.22.0): karttanakyma
kaydyilla huoneilla ja avoimilla tehtavilla (SHOT82), mittarinakyma
paluuveden anturin johdinvian aikana (SHOT83: automaatio PALUUVESI
0 C ja TAVOITE 80 C), mittarinakyma paineanturin piilottamalla
matalalla paineella (SHOT84: automaatio PAINE 1.4 bar ilman
halytysta, mittari 0.7 bar), IV:n viallinen paine-eroanturi
(SHOT85: KONE KAYNNISSA. AUTOMAATIO HALYTTAA. ja yleismittarin
ilmoitus PAINE-EROANTURI VIALLINEN.) (SHOT85). Kuvat 86-87
(0.23.0): yo 7:n tehtavalista uusine vikoineen (SHOT86) ja yo 7:n
yhteenveto kaikilla seitsemalla tehtavalla (SHOT87).
