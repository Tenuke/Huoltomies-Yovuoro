HUOLTOMIES - YOVUORO
====================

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
I              : inventaario
K              : huoltokirja (tehtavan valinta ja kirjaus;
                 tehtavalistassa T = tilaa ammattilainen)
H              : ohjeruutu (sulje Enter tai Esc)
L              : esineen paneelissa mittaa kohteen lampotilan
                 lampomittarilla tai lampokameralla; mittarinakymassa
                 L mittaa meno- ja paluuputken lampotilan (vaatii
                 LAMPOMITTARIN tai LAMPOKAMERAN)
Esc            : sulje paneeli, mittarinakyma tai valikko
                 (valikossa JATKA / TALLENNA PELI / AANET: PAALLA
                 tai POIS / OHJEET / LOPETA)

Aloitusvalikko
--------------

Peli kaynnistyy aloitusvalikkoon. Valikon vaihtoehdot riippuvat
siita, onko tallennuksia:

- UUSI PELI: valitse ensin vaikeustaso (RAUHALLINEN, TAVALLINEN
  tai KIIREINEN), sitten tallennuspaikka (1, 2 tai 3). Jos
  valitussa paikassa on tallennus, peli kysyy vahvistuksen
  (ENTER = KYLLA, ESC = EI). Uusi peli aloittaa yon 1 alusta ja
  tallentaa tilan valittuun tallennuspaikkaan.
- JATKA PELIA: nakyy, kun jossakin tallennuspaikassa on ehja
  tallennus. Valitse tallennuspaikka. Jos lataus epaonnistuu, peli
  palaa aloitusvalikkoon ja nayttaa virheen.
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
  (200 EUR) huoltobudjetista. Ovi kellariin on alaseinan vasemmassa
  laidassa.
- ILMANVAIHTOKONEHUONE: ilmanvaihtokoneet. Jokainen kone avaa saman
  paneelin (ILMANVAIHTOKONE). Paneelista voi vaihtaa tukkeutuneen
  suodattimen (VAIHDA SUODATIN, 10 min). Ei mittarinakymaa.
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
seitseman yolla 4. Ilmoituksessa ja tehtavalistassa nakyy myos
ilmoittajan saevy: HYSTERINEN, VALINPITAMATON, TEKNINEN,
IKAANTYNYT tai JARJESTELMA (etavalvonta).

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

Aanet voi mykistaa Esc-valikosta (AANET: POIS). Mykistys ei muuta
pelitilaa ja se tallentuu tallennukseen (AUDIO-rivi).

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
ruudulle: asunto, kiireellisyysluokka, asukkaan oma kuvaus ja
ilmoitusta vastaava tehtava. Enter kuittaa ilmoituksen. Ilmoitukset
tulevat yon aikana tehtavakohtaisten ilmoitusaikojen mukaan. Yo 1:
kello 22:00, 22:10, 22:30, 23:00, 23:30 ja 00:00. Yo 2: 22:00,
22:30, 22:45, 23:00, 23:30 ja 00:00. Yo 3: 22:00, 22:20, 22:30,
23:00, 23:30 ja 00:00.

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
   2 tunnin kuluttua. Kirjaus tai muu tyo ei estä pysahtymista.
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

Peli kestaa nelja yota (YO 1/4 - 4/4). Yot 1-3 on kuvattu tassa
osiossa ja yo 4 kohdassa Yo 4 ja uudet viat. Yo alkaa klo 22:00
ja paattyy klo 06:00. Jokainen yo tuo 1000 EUR lisaa
huoltobudjettia (vaikeustasosta riippuen 900-1200 EUR); kayttamatta
jaanyt raha siirtyy seuraavalle yolle. Kun yo paattyy, yhteenveto
nayttaa yon tehtavat, huomiot ja arvion. Yoilla 1-3 Enter aloittaa
seuraavan yon (peli tallentaa sen automaattisesti) ja Esc lopettaa
pelin tallennus jaa voimaan. Yo 4:n yhteenvedon Enter avaa
loppuyhteenvedon URAN YHTEENVETO (hoidetut tehtavat, kaytetty
raha, jaljella oleva budjetti ja arvio); sen Enter paivittaa
tilastot (HUOLTO.REC), poistaa tallennuksen ja lopettaa pelin.
Esc yo 4:n yhteenvedosta jattaa tallennuksen, joten yo 4:n voi
pelata uudelleen.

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

Itse korjattavat viat
---------------------

Pelaaja voi hoitaa itse (Enter kohteen edessa):

- PATTERI (ASUNTO 12): avaa tai sulje patteriventtiili, 5 min.
  Avaus korjaa kylman patterin (tehtava 1 yoilla 1 ja 3).
  Sulku lopettaa vuodon (patteriventtiili vuotaa, yo 4).
- KIERTOVESIPUMPPU: kaynnista pumppu, 5 min. Kaynnistys hoitaa
  pysahtyneen pumpun (yo 2) ja hiljentaa kolinan kasin (pumppu
  pysahtyy silti uudelleen 2 tunnin kuluttua). Jos moottorinsuoja
  on lauennut, paneeli neuvoo tarkistamaan sahkopaakeskuksen.
- ILMANVAIHTOKONE: vaihda suodatin, 10 min (yo 4).
- SAHKOPAAKESKUS: palauta moottorinsuoja, 5 min. Pumppu
  kaynnistyy samalla (yo 4).

Itse tehdyista toimenpiteista ei mene huoltobudjetin maksua.

Erikoistyokalut
---------------

TYOKALUKARRYSTA (lammanjakohuone) saa edelleen LAMPOMITTARIN.
Siita voi ostaa myos kaksi erikoistyokalua huoltobudjetista:

- LAMPOKAMERA, 300 EUR: kosketon lampotilamittaus. Mittaa
  patterit, pumppuputket ja meno- ja paluuputket samalla
  L-nappaimella kuin lampomittari. Nayttaa saman lampotilan kuin
  lampomittari ja toimii myos muiden asuntojen pattereille.
- YLEISMITTARI, 200 EUR: tarkistaa menoanturin piirin (L tai
  paneelin komento). Nayttaa "YLEISMITTARI: MENOANTURIN PIIRI
  AUKI. JOHDINVIKA." tai "YLEISMITTARI: MENOANTURIN PIIRI EHJA."
  Silla voi varmentaa menoanturin johdinvian (yo 4, tehtava 4).

Ostokset maksetaan yon huoltobudjetista (shift_spend_tools), ja
ne tallentuvat (WORLD-rivi). Ilman tyokaluja vian voi silti
selvittaa mittarinakyman ja analogisten mittareiden ristiintarkistuksella.

Vaikeustasot
------------

Uuden pelin alussa valitaan vaikeustaso. Peli ei kayta
satunnaislukuja, joten taso on aina sama mutta saannot ja luvut
vaihtelevat:

- RAUHALLINEN (indeksi 0): budjetti 1200 EUR/yo, asentaja saapuu
  45 min kuluttua.
- TAVALLINEN (indeksi 1): budjetti 1000 EUR/yo, asentaja saapuu
  60 min kuluttua. Ennallaan oleva perustaso.
- KIIREINEN (indeksi 2): budjetti 900 EUR/yo, asentaja saapuu
  90 min kuluttua ja ilmoitukset tulevat puolta nopeammin
  (esim. yo 1:n toinen ilmoitus klo 22:05 eika 22:10).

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
  ennen tilausta pitää perushinnan.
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

Peli kayttaa kolmea tallennuspaikkaa (0.20.0). Tiedostot ovat pelin
kansiossa (DOSin nykyisessa hakemistossa):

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
- Esc-valikko: JATKA, TALLENNA PELI, AANET: PAALLA/POIS, OHJEET ja
  LOPETA. TALLENNA PELI kysyy tallennuspaikan ja tallentaa nykyisen
  tilan; viesti "PELI TALLENNETTU." tai virhe "TALLENNUS
  EPAONNISTUI.". LOPETA ei tallenna itse. Jos tallennuspaikassa on
  jo tallennus, se korvataan (vanha jaa .BAK-tiedostoon).
- Tallennukseen tulevat: yo, kulunut aika, pumpun ajastus,
  huoltobudjetti, seitseman tehtavapaikan kirjaukset, kuittaukset,
  tilaukset ja hinnat, pahentumismerkinnat, vaikeustaso, paras
  yotulos, anturitilat, ilmanvaihdon suodatin, patteriventtiili ja
  vuoto, tyokalut ja lampomittari, aanen mykistys seka huone, hahmon
  sijainti ja suunta. Nopeutettu kello ei tallennu: lataus alkaa aina
  1x-nopeudella.
- Tallennus on tekstitiedosto (otsikko HUOLTO-SAVE 2, rivit NIGHT,
  ELAPSED, PUMP_STOP, BUDGET_LEFT, BUDGET_SPENT, SPENT_TOTAL,
  HANDLED_TOTAL, BESTNIGHT, DIFFICULTY, DEFS, seitseman TASK-rivia,
  WORSE, HEAT, AUDIO, WORLD, IV, PLAYER ja END).
- Vanha 0.16.0-0.17.0 tallennus (HUOLTO-SAVE 1) ladataan yha:
  puuttuvat uudet kentat saavat oletusarvot (vaikeustaso TAVALLINEN,
  aanet paalla, uudet tyokalut ja viat 0, pahentumismerkinnat 0).
- Rikkinainen, puuttuva tai vaaralla arvolla oleva tallennus
  hylataan eika nykyinen tila muutu. Tarkistus tehdaan ensin
  valiaikaiseen rakenteeseen.

Tilastot
--------

Valmiit kampanjat tallennetaan tiedostoon HUOLTO.REC (otsikko
HUOLTO-STATS 1). Tiedosto sisaltaa valmiiden kampanjoiden maaran
(CAMPAIGNS), suurimman hoidettujen tehtavien maaran (BEST_HANDLED),
parhaan yhden yon tuloksen (BEST_NIGHT) ja pienimman kampanjan
kokonaiskulun euroina (LOWEST_SPENT). Aloitusvalikko nayttaa
tiivisteen ("TILASTOT: KAMPPANJOITA n PARAS x/25 PARAS YO y
HALVIN z EUR"), jos kampanjoita on. Rikkinainen tiedosto ohitetaan
eika estä pelaamista. Kirjoitus tehdaan valiaikaistiedoston
(HUOLTO.STX) kautta.

Tiedostot
---------

src/main.c        ohjelman alku, pelisilmukka ja testit
src/video.c       VGA Mode 12h ja piirtaminen
src/font.c        5 x 7 pikselin kirjasin (skaalaus 1 ja 2)
src/input.c       nappaimiston luku
src/audio.c       AdLib/OPL2-aanet, pumpun hurina ja mykistys
src/map.c         huoneet, kartat, ovet ja tormaystarkistus
src/player.c      pelihahmo ja liikkuminen
src/ui.c          kayttoliittymapaneelit
src/world.c       esineet, inventaario ja tehtavat
src/heating.c     lammanjakokeskuksen simulaatio
src/meter_view.c  mittarinakyma ja kiekkomittarit
src/shift.c       yovuoron kello, viat (21 vikatyyppia), tehtavien
                  tilat, kirjaukset, ammattilaistilaukset,
                  huoltobudjetti, vaikeustasot ja paheneminen
src/shift_view.c  huoltokirja, ilmoitusnakyma, ammattilaisen
                  tilausnakyma, ASENTAJA KAYNYT -ilmoitus ja yhteenvetonakyma
src/iv.c          ilmanvaihtokoneen suodatin ja paine-ero
src/help.c        ohjeruutu (H ja OHJEET)
src/stats.c       kampanjatilastot (HUOLTO.REC)
src/save.c        tallennus ja lataus (3 tallennuspaikkaa, v2 ja v1,
                  varmuuskopio), tilannekuvat
src/script.c      skriptattu pelitestaus (HUOLTO.EXE play)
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
tilat, 22 kohdetta, myos kaikki saman tilan koneet, kaapit ja hyllyt)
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
kaikkien 25 tehtavan neljan yon kampanjan seka loppuyhteenvedon
arvosanan. Lisatesti (uusi rivi "TEST extra=1 tools=1 diff=1
worse=1 save2=1 stats=1") kattaa 0.20.0:n: vikatyyppien 14-20
aloitustilat, itse korjattavat kohteet (venttiilin sulku, suodattimen
vaihto, moottorinsuojan palautus, aiheettoman ilmoituksen kirjaus),
erikoistyokalut (lampokamera, yleismittari ja ostot budjetista),
vaikeustasot (budjetit, asentajan saapumisajat, KIIREINEN puolittaa
ilmoitusajat), pahenemisen (50 EUR lisamaksu ja huomiot),
tallennuksen v2-kierroksen, kolme tallennuspaikkaa, varmuuskopion,
v1-tallennuksen yhteensopivuuden seka tilastotiedoston HUOLTO.REC.

    HUOLTO.EXE play <skripti>

Ajaa pelia skriptatulla nappaimisto-ohjauksella (esim. SMOKE.TXT)
ja kirjoittaa tuloksen tiedostoon PLAY.LOG. Skripti voi painaa
nappaimia, odottaa ruutuja, siirtaa kelloa (ADVANCE), ottaa kuvia
(RAW), kirjoittaa tilan (DUMP) ja tarkistaa pelin arvoja (CHECK).
Skriptitilassa seinakello ei juokse, joten ajo on toistettava.
Ohjeet: muistiot/ai-testaus.md.

    HUOLTO.EXE shots

Piirtaa kuusikymmentakahdeksan nayttokuvaa tiedostoihin SHOT1.RAW -
SHOT68.RAW. Kuvat 1-30: lammanjakohuone, tehtavalista, inventaario,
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
(SHOT30: JATKA, TALLENNA PELI, LOPETA). Uudet kuvat 31-43: piha ja talon julkisivu
(SHOT31), piha sisaankaynti A:n edessa (SHOT32), porrashuone B
1. kerros (SHOT33), asunnot 1-4 (SHOT34-SHOT37), asunnon 1 muun
patterin paneeli (SHOT38), asunto 6 (SHOT39), kellari (SHOT40),
ilmanvaihtokonehuone (SHOT41), sahkopaakeskus (SHOT42) ja varasto
(SHOT43). Kuvat 44-45: aloitusvalikko tallennuksen kanssa
(SHOT44: UUSI PELI, JATKA PELIA, LOPETA) ja Esc-valikko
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
ja yo 4:n yhteenveto (SHOT68).
