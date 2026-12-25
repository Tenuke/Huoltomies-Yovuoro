# DOS-peli – projektin muistio

Tämä tiedosto on projektin yhteinen muisti. Pidä se ajan tasalla, kun
suunnitelmat muuttuvat. Kun muutat jotain aiemmin sovittua, kysy
käyttäjältä ensin varmistus.

## Tavoite

- Rakennetaan DOS-peli **Huoltomies – Yövuoro**.
- Pelissä pelaaja on kiinteistöhuollon päivystäjä yövuorossa suuressa
  asuinkiinteistössä. Pelaaja etsii vikoja, tulkitsee mittareita ja
  korjaa järjestelmiä, ennen kuin talo jäätyy.
- Tavoite pelissä: selvitä yövuorosta mahdollisimman hyvin.
- Pelaajan tavoite on selvitä lopulta useampi yö.
- Pelin pitää olla hauska yhdistelmä simulaatiota, ongelmanratkaisua
  ja pientä huumoria.
- Tavoite on viihdyttävä peli, ei realistinen työnohjausohjelma.
- Kiinteistötekniikan ja yleisen teknisen ymmärryksen pitää auttaa
  pelaajaa pärjäämään.
- Tausta: tekijä opiskelee tällä hetkellä kiinteistönhuoltajaksi.
  Peli saa inspiraationsa tästä.

## Muistiot

- [Konsepti](muistiot/konsepti.md) – pelin idea, kulku ja esimerkki.
- [Talousmalli](muistiot/talousmalli.md) – resurssit ja talouden periaatteet.
- [Haaste](muistiot/haaste.md) – aika, priorisointi ja vastuun kantaminen.
- [Kiireellisyys](muistiot/kiireellisyys.md) – kiireellisyysluokat ja miten pelaaja tunnistaa kiireellisyyden.
- [Tekniikka](muistiot/tekniikka.md) – kohdealusta, työkalut, ohjaus, rakenne ja suunnitelma: Mode 12h ja mittarinäkymä.
- [MVP](muistiot/mvp.md) – ensimmäisen pelattavan version tavoitteet.
- [Ammattilaiset](muistiot/ammattilaiset.md) – ammattilaisten hinnat, kestot ja vianrajaus.
- [Jatkokehitys](muistiot/jatkokehitys.md) – ideoita tuleviin versioihin: äänten viilaus, useampi yö ja tallennus sekä anturiviat ja mittausten ristiintarkistus. Osion 4 kymmenen ideaa toteutettiin 0.20.0:ssa ja osion 5 kaikki ideat seka IV-koneen sähköviat 0.21.0:ssa (2026-12-24). Osio 6 sisältää uudet kehitysideat 0.22.0:n pohjalta (arvio 2026-12-24); osion 6 kohdat 1–6 ja 8:n ei-ääniosat toteutettiin 0.23.0:ssa (2026-12-24), toinen talo ja äänten viilaus jäivät myöhemmäksi.
- [Anturiviat](muistiot/anturiviat.md) – kehityssuunta 3: anturiviat ja mittausten ristiintarkistus (vaiheet 1 ja 2 toteutettu versioissa 0.12.0 ja 0.13.0, vaihe 3 versiossa 0.22.0).
- [Useampi yö ja tallennus](muistiot/useampi-yo.md) – tallennus ja lataus (0.16.0), usean yön kampanja (0.17.0), neljäs yö (0.20.0), viides yö seka tallennus v3 (0.21.0), kuudes yö seka tallennus v4 (0.22.0) ja seitsemäs yö seka tallennus v6 (0.23.0) toteutettu; öiden 2–7 uudet viat.
- [AI-agentin pelitestaus](muistiot/ai-testaus.md) – ohjeet ja työkalut agentille pelin itsenäiseen testaamiseen (skriptattu pelisilmukka, tilaloki ja kuvat).

## Päätökset

Seuraavat asiat on kirjattu suunnitelmaan. Osa odottaa vielä
vahvistusta:

- Pelin nimi: Huoltomies – Yövuoro (alustava).
- Pelaaja liikkuu rakennuksessa omalla hahmollaan.
- Teknisten järjestelmien tutkiminen ja korjaaminen tapahtuu
  erillisissä käyttöliittymissä.
- Tutkiminen perustuu mittareihin ja päättelyyn, ei pelkkään
  korjausnappiin.
- Aika kuluu, ja uusia vikailmoituksia tulee.
- Tavoite on viihdyttävä peli, ei realistinen työnohjausohjelma.
- Asukkaat ilmoittavat vioista puhelimitse. Kaikki ilmoitukset eivät
  ole kiireellisiä, mutta jotkut ovat.
- Rakennuksessa on asuntoja ja porraskäytäviä, lämmönjakohuone,
  ilmanvaihtokonehuone, sähköpääkeskus, kellaritiloja ja varastoja
  sekä piha-alue.
- Aluksi pelaaja työskentelee yksin.
- Pelaaja selviää lopulta useampi yö. Raha ja työkalut liittyvät tähän.
- Kolmen yön kampanja (0.17.0, päätetty 2026-12-23): öillä 2 ja 3 on
  uusia vikoja, yhteensä kahdeksan uutta vikatyppiä (U1–U8, neljä
  kummallekin yölle). Agentti toteutti ne itsenäisesti käyttäjän
  pyydettyä lisää vikoja uusille öille.
- Neljän yön kampanja ja 0.20.0:n kymmenen ideaa (päätetty
  2026-12-24, käyttäjä valitsi "Toteuta kaikki"): neljäs yö
  (7 tehtävää, vikatyypit 14–20, yhteensä 25 tehtävää), asukassävyt,
  itse korjattavat viat, uudet vikatyypit, erikoistyökalut
  (lämpökamera 300 €, yleismittari 200 €), laiminlyönnin seuraukset
  (pahentuminen +50 €), äänten mykistys, vaikeustasot
  (rauhallinen/tavallinen/kiireinen), tallennuksen varmuuskopio,
  kolme tallennuspaikkaa, tilastot (HUOLTO.REC) ja ohjeruutu.
  Alkuperäiset yöt 1–3 ja 6 tehtävää/yö säilyvät ennallaan.
- Resurssit: työaika, huoltobudjetti, rakennuksen kunto,
  asukastyytyväisyys ja työkalut. Tarkat kuvaukset ovat
  talousmalli-tiedostossa.
- Huoltobudjetti on taloyhtiön rahaa, ei pelaajan omaa rahaa.
- Työkalut kuuluvat peliin. Perustyökalut ovat mukana autossa.
  Erikoistyökalut (esim. lämpökamera) paljastavat tarkempia havaintoja
  ja ostetaan huoltobudjetista. Ilman niitä vian voi silti selvittää,
  mutta se vie enemmän aikaa. Ulkopuolinen palvelu on vaihtoehto, ja
  se maksaa huoltobudjetista. Ideaa voi muokata myöhemmin.
- Pelissä yritetään noudattaa tosielämää monelta osin.
- Diagnoosi: pelaaja ei tiedä vikaa heti. Hän saa havaintoja ja
  päättelee diagnoosin. Asukkaiden ilmoitukset ovat epätarkkoja.
  Hyvä tutkiminen säästää rahaa ja ehkäisee turhia korjauksia.
- Pelin haaste on kolme asiaa: aika, priorisointi ja vastuun
  kantaminen. Yövuoron aika ei riitä kaikkiin ongelmiin, joten pelaaja
  valitsee, mikä on kiireellistä.
- Pelaaja voi hoitaa vian itse, rajata vian ja tehdä turvallisen
  väliaikaisen ratkaisun, tilata ammattilaisen tai jättää asian
  seuraavalle työvuorolle kirjattuna.
- Kiireellisyysjärjestelmä: neljä luokkaa (välitön, kiireellinen,
  normaali, ei kiireellinen). Vikailmoituksessa on alustava
  kiireellisyys, asukkaan kuvaus ja ilmoitusaika. Asukas voi liioitella
  tai vähätellä. Pelimaailma antaa lisävihjeitä. Pelaaja tekee lopullisen
  arvion.
- Peli ei saa vaatia arvaamista eikä rangaista tiedosta, jota pelaajalla
  ei ole ollut mahdollisuutta saada. Kiireellisyysjärjestelmä pidetään
  erillään vikojen simulaatiologiikasta.
- Asukas voi vähätellä myös erittäin vakavaa vikaa. Asukkaan luonne
  vaikuttaa ilmoitustapaan (hysteerinen, välinpitämätön, tekninen,
  ikääntynyt). Pelaajalle ei koskaan anneta väärää teknistä
  mittaustietoa; vain asukkaan kuvaus voi olla epätarkka.
- Kiireellisyysluokat näkyvät vikailmoituksissa sekä tekstinä että
  värinä. Näytetty luokka on alkuperäinen arvio. Pelaajalle ei näytetä
  erillistä "todellinen kiireellisyys" -tietoa; sen pelaaja päättelee
  havainnoista.
- Asukkaan ilmoittama kiireellisyys ja vian todellinen vakavuus ovat
  kaksi eri asiaa.
- Laiminlyönnin seuraukset johtuvat itse viasta, eivät
  pistevähennyksestä. Välitön: vahinko laajenee. Kiireellinen:
  olosuhteet heikkenevät. Normaali: mukavuus heikkenee, valituksia.
  Ei kiireellinen: pieni haitta jatkuu.
- Tehtävän siirto seuraavalle vuorolle kirjataan sähköiseen
  huoltokirjaan: mitä havaittiin, mitä tehtiin, miksi kesken, mitä
  seuraavan pitää tehdä. Välittömän vaaran tehtävää ei voi siirtää
  pelkällä kirjauksella; tilanne pitää tehdä turvalliseksi tai
  hälyttää apua.
- Anturien, mittareiden ja automaation virhetilanteet sekä
  mittaustietojen ristiintarkistus ovat jatkokehitysidea. Rakenne
  suunnitellaan niin, että todellinen tila, järjestelmän ilmoittama
  tila ja pelaajan havainnot pidetään erillään alusta asti.
- Jokaisella vialla on vakavuus, pahenemisnopeus ja seuraukset.
  Seuraukset riippuvat vikatyypistä ja näkyvät pelimaailmassa.
  Pahenemisnopeus on pelaajalle näkymätön (välitön, nopea, hidas,
  vakaa). Olosuhteet, kuten pakkanen, vaikuttavat nopeuteen.
- Tutkiminen ja mittaaminen ovat ilmaisia. Pelaajan sallittu huoltotyö
  voi kuluttaa varaosia ja aikaa. Ammattilainen maksaa huoltobudjetista
  ja vie aikaa.
- Kirjaus kuluttaa 1–3 peliminuuttia ja auttaa seuraavaa vuoroa.
  Kirjaaminen ei pysäytä vian pahenemista eikä korvaa välitöntä
  turvallisuustoimenpidettä.
- Ammattilaisen tilaaminen ilman kunnollista vianrajausta maksaa
  enemmän, koska asentaja joutuu selvittämään vian. Hyvä kirjaus
  pienentää kustannusta.
- Pelaaja saa onnistua myös silloin, kun hän ei itse korjaa vikaa:
  hän tunnistaa ongelman, tekee tilanteen turvalliseksi, hankkii
  oikean avun ja jättää hyvän luovutuskirjauksen.
- Peliluvut ovat pelitasapainotusta, eivät tosielämän kustannus- tai
  aika-arvioita.
- Kohdealusta on oikea MS-DOS, ei Windows-peli joka näyttää DOS-peliltä.
  Kieli C, kääntäjä Open Watcom 2.x, 16-bittinen DOS-ohjelma
  HUOLTO.EXE, VGA Mode 12h (640 × 480, 16 väriä kerrallaan 256 värin
  paletista), äänet AdLib/OPL2, testaus DOSBox-X, näppäimistöohjaus.
  (Päätetty 2026-12-22; aiempi suunnitelma oli Mode 13h 320 × 200.)
- Mittarit ja automaation näyttö luetaan yhdestä mittaritaulusta
  lämmönjakohuoneessa. Erilliset laitekohteet säilyvät, ja niiden
  yhteinen näkymä avautuu Enterillä. Pelaajan ei tarvitse kävellä
  mittarilta toiselle. Graafinen mittarinäkymä toteutetaan
  kehitysideana.
- Kohde on suomalainen kerrostalo (useita asuntoja ja
  porrashuoneet), jossa on yhteinen lämmönjakokeskus (ei omaa
  lämmityskattilaa). Mittaristo jaetaan kolmeen osaan:
  kaukolämpö (ensiö), lämmitysverkko (toisio) ja käyttövesi.
  Ensiö: kaukolämmön tulo ja paluu, paine-ero, lämpöenergiamittari
  (energia ja virtaus) ja lämmönsiirrin. Toisio: menoveden ja
  paluuveden lämpötila, verkoston paine, kiertovesipumppu,
  säätöventtiili ja säätöautomatiikka. Käyttövesi: oma
  lämmönsiirrin, lämpimän käyttöveden lämpötila ja tavoitearvo.
- Mittarit kuvaavat samaa simuloitua järjestelmää. Lukemia ei
  kovakoodata erikseen: ulkolämpötila ohjaa menoveden tavoitetta,
  ja pumppu, paine, säätöventtiili ja lämmönsiirrin vaikuttavat
  lämpötiloihin. Mittari näyttää vain oman lukemansa; automaation
  näyttö on erillinen kerros.
- 0.5.0:n esimerkkilukemat: kaukolämmön meno 85 °C, paluu 45 °C,
  paine-ero 0.8 bar; lämmitysverkon meno 42 °C, paluu 38 °C,
  paine 1.4 bar (rajat 1.0 ja 1.8 bar, rakennuskohtaiset);
  käyttövesi 58 °C (tavoite 58 °C); ulkolämpötila -5 °C.
  Luvut ovat pelikohteen esimerkkejä, eivät yleispäteviä
  suunnitteluarvoja.
- Vialliset anturit, virheelliset mittarilukemat, mittausten
  vertailu eri välineillä, säätöautomatiikan monimutkaisemmat viat
  sekä anturien johdotus- ja liitosviat jäävät myöhempiin
  versioihin. Rakenne suunnitellaan niin, että ne voidaan lisätä
  hallitusti.
- Pelinäkymä on ylhäältä kuvattu 2D-pikseligrafiikka. Laitteiden
  käyttöliittymät näyttävät toimintaa graafisilla elementeillä, eivät
  pelkkinä tekstivalikoina.
- Ensimmäinen versio (MVP): yksi rakennus, yksi yövuoro (10–15 min),
  yksi hahmo, muutama huone ja käytävä, yksi tekninen tila, kolme
  vikatilannetta, tehtävälista, inventaario, yksi tekninen
  käyttöliittymä ja yhteenveto. Ks. [MVP](muistiot/mvp.md).
- Pelaaja ei saa tehdä kaikkia töitä itse. Turvallisuus, osaaminen ja
  pätevyysrajoitukset huomioidaan.
- Kustannuksia syntyy varaosista, materiaaleista, ammattilaisista ja
  laiminlyönnin vahingoista. Mielivaltaisia pistemenetyksiä ei käytetä.
- Koodi pidetään modulaarisena ja pelilogiikka erillään grafiikasta.
  Kehitys tehdään vaiheittain ja testataan DOSBox-X:ssä.
- Pelin tarkoitus on viihde, ei opetus. Pelissä ei vaadita tarkkoja
  määräyksiä eikä työntekijän lupia; yksityiskohtia saa yksinkertaistaa
  ja ottaa vapauksia. Peli voi silti mallintaa tosielämää, ja joku voi
  oppia siitä jotain. Käyttöehdoissa (kirjoitetaan myöhemmin) rajataan
  vastuu tiukasti ja todetaan selvästi, ettei peli ole tarkoitettu
  opetuskäyttöön.
- Agentti toimii apusuunnittelijana: se saa käyttää kaikkea omaa
  tietoaan ja hakea tarvittaessa uutta tietoa mm. internetistä.
- Käyttäjä ei ymmärrä GitHubin käytöstä koodin kehityksessä käytännössä
  mitään. Agentin tehtävä on käyttää GitHubia ja versioiden hallintaa
  hyvien tapojen mukaan käyttäjän puolesta (commitit, haarat, pull
  requestit, tagit). Ohje on tiedostossa [AGENTS.md](AGENTS.md).
- Commitit puskataan GitHubiin heti niiden tekemisen jälkeen, ja
  pull request avataan heti ensimmäisen pushin jälkeen. Myöhemmät
  commitit samaan haaraan näkyvät samassa pull requestissa.
  Käyttäjä ei osaa itse tarkistaa koodimuutoksia; hän testaa uutta
  versiota pelaamalla ja antaa palautetta ja korjausehdotuksia.
  Pull request on siis paikka, josta uutta versiota testataan, ja se
  pidetään avoinna kunnes käyttäjä on tyytyväinen. Muutokset ja
  testaus kerrotaan selkeästi suomeksi pull requestissa ja
  loppuvastauksessa.
- Mittaustiedon lähde ja näyttötapa ovat erillisiä asioita kaikilla
  suureilla (lämpötila, paine, virtaus, sähkövirta, pinnankorkeus,
  käyntiaika jne.). Laite näyttää vain oman tilansa (käy/seisoo, ääni,
  tärinä, merkkivalo). Mittausarvo luetaan erillisestä mittarista
  (analoginen viisari tai digitaalinen mittalaite) tai automaation
  näytöltä. Automaation luku on anturin ja logiikan ilmoittama tieto,
  ei sama asia kuin järjestelmän todellinen tila.
- Äänet (AdLib/OPL2) lisätään vasta, kun perusrakenne toimii.

- Yövuoro (0.6.0): kello 22:00–06:00. Yksi peliminuutti vastaa yhtä
  reaalisekuntia (vuoro kestää noin 8 minuuttia). Kello näkyy alapalkin
  vasemmassa reunassa.
- Kolme vikaa ovat voimassa vuoron alussa: patteriventtiili on kiinni
  (asunto 12), lämmitysverkon paine on laskenut (0.7 bar,
  painehälytys) ja kiertovesipumppu pitää poikkeavaa ääntä.
- Pelaaja voi avata patteriventtiilin (5 min). Poikkeavaa ääntä pitävä pumppu pysähtyy itsestään
  klo 02:00. Pelaaja voi käynnistää pumpun uudelleen pumpun
  paneelista (5 min); se pysähtyy uudelleen 2 tunnin kuluttua.
  Verkon painetta ei voi korjata itse; se siirretään kirjauksella.
- Huoltokirja (K): tehtävän tila on AVOIN, VALMIS, KIRJATTU tai
  LUOVUTETTU. Kirjaus on joko lyhyt (1 min) tai tarkka
  luovutuskirjaus seuraavalle vuorolle (3 min). Kirjaaminen ei
  pysäytä vian pahenemista.
- Vuoron päätyttyä (klo 06:00) näytetään yhteenveto: tehtävien tilat,
  huomiot (mm. pysähtynyt pumppu, alhainen paine, puutteellinen
  kirjaus) ja sanallinen arvio. Erillisiä pistemenetyksiä ei ole.
- Vikailmoitukset (0.7.0): asukkaat ilmoittavat vioista puhelimitse
  kello 22:00, 22:10 ja 22:30. Ilmoituksessa näkyvät asunto, asukkaan
  oma kuvaus ja alustava kiireellisyysluokka (VALITON, KIIREELLINEN,
  NORMAALI, EI KIIREELLINEN) tekstinä ja värinä. Luokka on asukkaan
  arvio, ei vian todellinen vakavuus. Tehtävä tulee listoihin vasta
  ilmoituksen jälkeen, ja tehtävän nimi tulee ilmoituksesta.
  Tehtävälista (M) ja huoltokirja (K) näyttävät kiireellisyyden,
  ilmoitusajan ja asukkaan kuvauksen.
- Ammattilaiset (0.8.0): huoltokirjan tehtävälistasta painetaan T,
  joka avaa valitun tehtävän tilausnäkymän. Jokaiselle tehtävälle on
  yksi sopiva ammattilainen (LVI-asentaja) ja perushinta: patteri
  150 €, verkon paine 190 €, pumppu 250 € (pelin tasapainotusta).
  Tarkka luovutuskirjaus (tai korjatun patterin lyhyt kirjaus) ennen
  tilausta pitää perushinnan; ilman vianrajausta lisätään 50 €
  selvityslisä. Huoltobudjetti on 1000 € (nostettu 750 €:oon
  versiossa 0.12.0 ja 1000 €:oon versiossa 0.13.0) ja hinta
  maksetaan tilattaessa. Asentaja saapuu noin 60 min kuluttua; ennen saapumista
  tilauksen voi perua (C) ilman kuluja. Asentajan saapumista ei
  tarvitse odottaa: työ valmistuu taustalla ja peli ilmoittaa siitä.
  Asentajan työ korjaa vian (paine palautuu tai pumppu korjataan).
  Tehtävän tila on silloin TILATTU tai HOIDETTU. Tilatut ja hoidetut
  tehtävät lasketaan hoidetuiksi vuoron yhteenvedossa, joka näyttää
  myös ammattilaiskulut ja jäljellä olevan budjetin.
- Huoneet ja ovet (0.9.0): rakennuksessa on lämmönjakohuone,
  käytävä ja asunto 12. Huoneiden välillä siirrytään oven kohdalla
  Enterillä; alapalkki kertoo, minne ovi johtaa. Kohteet ovat
  huonekohtaisia, ja asunto 12:n patteri on asunnossa 12.
- Äänet (0.10.0): AdLib/OPL2-äänet syntetisoidaan suoraan piirille
  (portit 0x388/0x389), ei äänitiedostoja eikä DMA:ta. Ääniä ovat
  askeleet, oven ääni, pumpun hurina ja kolina (vain
  lämmönjakohuoneessa) sekä hälytykset puhelinilmoituksesta ja
  asentajan valmistumisesta. Taustamusiikkia ei ole. Äänten voimakkuutta
  nostettiin 0.10.1:ssä (OPL2-TL-arvot pienemmiksi).
- Pienet viimeistelyt (0.11.0): huoneen nimi näkyy peliruudun
  yläreunassa. Työkalukärrystä saa LÄMPÖMITTARIN, jolla voi mitata
  patterin ja kiertovesipumpun pintalämpötilan esineen paneelista
  (L). Mittaus luetaan todellisesta tilasta: patterin pinta on
  venttiilin ollessa kiinni huoneenlämpöinen (22 °C) ja auki meno- ja
  paluuveden keskilämpötila (40 °C); pumpun runko seuraa paluuvettä
  (38 °C, pumppu seisoo -> 22 °C). Mittaaminen on ilmaista eikä vie
  aikaa.
- Anturiviat ja mittausten ristiintarkistus (0.12.0): automaatio
  säätää säätöventtiiliä mitatun menoveden perusteella, joten
  anturivika vaikuttaa todelliseen tilaan. Menoveden lämpötila-anturi
  voi olla jumissa 45 °C:ssa: automaatio sulkee venttiilin ja verkko
  jäähtyy 22 °C:een, vaikka automaatio näyttää 45 °C. Analogiset
  mittarit ja kosketusmittari näyttävät todellisen tilan.
  Huoltokirjassa on nyt neljä tehtävää: asunto 5 ilmoittaa kello
  23:00 kylmistä pattereista, ja vian korjaa AUTOMAATIOASENTAJA
  (160 €, 60 min). Huoltobudjetti on 750 €. Mittarinäkymässä L
  mittaa kosketusmittarilla meno- ja paluuputken. Tarkemmat tiedot:
  [Anturiviat](muistiot/anturiviat.md).
- Lisää anturivikoja (0.13.0): ulkolämpötila-anturi voi jumittua
  +10 °C:een, jolloin automaatio laskee säätökäyrän väärästä
  lukemasta ja patterit jäävät haaleiksi (meno 30 °C, paluu 26 °C,
  venttiili 15 %). Käyttöveden lämpötila-anturi voi jumittua
  tavoitearvoon 58 °C:een, jolloin todellinen käyttövesi on 22 °C ja
  automaation näyttö väittää 58 °C. Huoltokirjassa on nyt kuusi
  tehtävää: asunto 8 ilmoittaa kello 23:30 haaleista pattereista ja
  asunto 3 kello 00:00 kylmästä vedestä. Molemmat korjaa
  AUTOMAATIOASENTAJA (140 € / 60 min ja 110 € / 45 min).
  Huoltobudjetti on 1000 €. Tarkemmat tiedot:
  [Anturiviat](muistiot/anturiviat.md).
- Testinopeutus (0.14.0): Shift + nuolinäppäin liikuttaa hahmoa
  nelinkertaisella nopeudella. F-näppäin kytkee nopean ajan (8x)
  päälle ja pois; kello kuluu silloin kahdeksan kertaa nopeammin ja
  alapalkkiin tulee merkintä "F = NOPEA AIKA x8". Valikossa on
  ohjeet molemmista. Uudet kuvat SHOT29 ja SHOT30 (yhteensä 30).
- Koko talo (0.15.0): käyttäjän palautteen mukaan asunnot ja muut
  tilat puuttuivat eikä talo näyttänyt talolta. Rakennuksessa on nyt
  24 huonetta: piha ja kolmikerroksisen tiilitalon julkisivu, kaksi
  porrashuonetta (A ja B, kerrokset 1–3), 12 asuntoa (kolme
  pohjaratkaisua A, B ja C peilikuvineen), kellari,
  lämmönjakohuone, ilmanvaihtokonehuone, sähköpääkeskus ja varasto.
  Käytävä poistettiin ja korvattiin porrashuoneilla. Asuntojen ovissa
  on numerot 1–12. Asunnossa 12 on edelleen tehtävän 1 patteri;
  muiden asuntojen patterit (PATTERI (ASUNTO n)) ovat tarkasteltavia
  kohteita, joiden paneeli kertoo tilan (LAMMIN / HAALEA / KYLMAA) ja
  jotka voi mitata lämpömittarilla. Ilmanvaihtokonehuoneessa on
  ILMANVAIHTOKONE ja sähköpääkeskuksessa SAHKOPAAKESKUS sekä
  varastossa VARASTON HYLLYT; kaikki saman tilan koneet, kaapit ja
  hyllyt avaavat saman paneelin, eikä niissä ole toimenpiteitä.
  Pihalla on talon julkisivu, sisäänkäynnit A ja B, lumiset polut,
  puut ja lumiukko. Uudet kuvat SHOT31–SHOT43 (yhteensä 43).
- Tallennus ja lataus (0.16.0): peli käynnistyy aloitusvalikkoon
  (UUSI PELI / JATKA PELIA / LOPETA; JATKA PELIA näytetään vain,
  kun ehjä tallennus on olemassa). Uusi peli aloittaa yön 1 alusta ja
  tallentaa tilan automaattisesti. Esc-valikossa on nyt JATKA /
  TALLENNA PELI / LOPETA, ja valikko muistuttaa tallentamisesta.
  TALLENNA PELI kirjoittaa tiedoston HUOLTO.SAV (ensin HUOLTO.TMP,
  sitten vanha poistetaan ja uusi nimetään); virheessa vanha
  tallennus jää paikalleen. Uusi peli vanhan tallennuksen päälle
  kysyy vahvistuksen. JATKA PELIA palauttaa huoneen, hahmon
  sijainnin ja suunnan, kellon, tehtävät, kirjaukset, tilaukset,
  budjetin, viat, anturitilat, työkalukärryn ja lämpömittarin.
  Tiedosto on puhdasta tekstiä (muoto HUOLTO-SAVE 1) ja sisältää jo
  0.17.0:n kentät (NIGHT, DEFS, TASK, HEAT, WORLD, PLAYER).
  Rikkinäinen tai puuttuva tallennus ei muuta nykyistä tilaa eikä
  kaada peliä. 0.17.0:ssa tallennus poistetaan vasta loppuyhteenvedon
  sulkemisen jälkeen. Yöllä 1 peli on ennallaan.
  Uudet kuvat SHOT30 (Esc-valikko), SHOT44 (aloitusvalikko
  tallennuksella) ja SHOT45 (Esc-valikko tallennusviestillä);
  yhteensä 45 kuvaa. Kääntö siirtyi medium-malliin (-mm), koska
  ohjelmakoodi ylitti 64 kt:n small-mallin rajan.
- Usean yön kampanja (0.17.0, toteutettu 2026-12-23): kolme yötä
  samassa talossa; huoltobudjetti 1000 €/yö ja säästö siirtyy
  seuraavalle yölle; tallennus automaattisesti yön alussa ja TALLENNA
  PELI Esc-valikosta tiedostoon HUOLTO.SAV. Yönvaihto siirtää
  hoitamattomat tehtävät ja kirjaukset seuraavalle yölle, ja
  loppuyhteenveto (URAN YHTEENVETO) kokoaa 18 tehtävää. Öiden 2 ja 3
  tuoreet mallipohjat ovat `6 7 10 3 4 12` ja `0 11 2 13 8 9`, eli
  kummallakin yöllä on neljä uutta vikaa ja kaksi vanhaa. Uudet viat:
  U1 säätöventtiili jumissa, U2 paluuveden anturi 45 C, U3 ulkoanturi
  -25 C, U4 käyttövesianturi 22 C / vesi 75 C, U5 pumppu pysähtynyt
  (pelaaja voi käynnistää paneelista), U6 paluuveden anturi 25 C
  (tavoite 55 C), U7 käyttövesianturi 45 C / vesi 75 C ja U8
  menoanturi 60 C (venttiili 0 %, verkko kylmä). Väsymys (kunto)
  jätettiin pois. Ks. [Useampi yö ja tallennus](muistiot/useampi-yo.md).
- Kymmenen kehitysideaa ja neljäs yö (0.20.0, toteutettu
  2026-12-24): kaikki muistion jatkokehitys.md osion 4 ideat
  toteutettiin samassa versiossa. Uudet moduulit iv.c
  (IV-suodatin), help.c (ohjeruutu) ja stats.c (tilastot
  HUOLTO.REC). Tallennus HUOLTO-SAVE 2, kolme tallennuspaikkaa
  (HUOLTO.SAV, HUOLTO1.SAV, HUOLTO2.SAV), varmuuskopio (*.BAK) ja
  tuki vanhalle v1-tallennukselle. Yö 4: tehtäväpaikka 7,
  vikatyypit 14–20. Ks. README.TXT ja VERSIOHISTORIA.TXT.
- Osion 5 ideat, viides yö ja IV-koneen sähköviat (0.21.0, toteutettu
  2026-12-24, käyttäjä hyväksyi kaikki ja pyysi myös IV-koneen
  sähkövikoja): viides yö (7 tehtävää, vikatyypit 21–27, yhteensä 32
  tehtävää), IV-koneen palanut sulake ja hajonnut kontaktori,
  lämmitysverkon sihti, IV:n anturin letku irti, asunnon vesivuoto ja
  pääventtiili, asukkaan oma patteriventtiili, naapurin ilmoitus ja
  soitto takaisin. Ilmoitusaikojen siemenpohjainen vaihtelu (siemen
  tallentuu; siemen 0 = vanhat ajat), vakavien vikojen seuraukset
  (lisälasku 60–200 € budjetista, pelkkä kirjaus ei riitä), sää
  (-5 -> -18 C), tallennuspaikan tiedot, tilastoruutu ja historia
  (HUOLTO-STATS 2, 20 kampanjaa), harjoittelutila (aloitusyö 1–5, ei
  tilastoihin), sijaintivihje, äänenvoimakkuus (hiljainen/normaali/
  kova), taustaäänet (IV-hurina, tuuli), uudet asukassävyt ASUKAS ITSE
  ja NAAPURI. Tallennus HUOLTO-SAVE 3 (lukee v1/v2/v3). Öiden 1–3
  sisältö, 6 tehtävää/yö ja aiemmat säännöt säilyvät ennallaan.
- Anturivikojen vaihe 3 ja karttanäkymä (0.22.0, toteutettu
  2026-12-24, käyttäjä valitsi prioriteettilistan kohdat 2 ja 3):
  uudet vikatyypit 28 (paluuveden anturin johdinvika, automaatio lukee
  0 C ja nostaa tavoitteen 80 C:een), 29 (IV:n paine-eroanturi
  viallinen, 80 Pa / 240 Pa) ja 30 (paineanturi piilottaa matalan
  paineen, todellinen 0.7 bar / automaatio 1.4 bar). Uudet viat
  sijoitettiin kuudennelle yölle (mallipohja 28 29 30 0 10 23 27),
  koska ne jakavat tilamuuttujia aiempien vikojen kanssa:
  SHIFT_NIGHTS 6, SHIFT_DEF_COUNT 31, SHIFT_CAMPAIGN_TASKS 39.
  Karttanäkymä (P, uusi moduuli floormap.c/h): kerrospiirros,
  käydyt huoneet nimineen, käymättömät ?-laatikoina, oma sijainti
  keltaisella reunalla (OLET TASSA), porrashuoneissa PORTAAT ja
  avoimien tehtävien numerot huoneissaan; käydyt huoneet tallentuvat
  VISITED-riville. Tallennus HUOLTO-SAVE 4 (lukee v1–v4).
  Käyttäjän aiemmin sopimat säännöt (yöt 1–3, 6 tehtävää/yö,
  vikojen deterministisyys, hinnat ja budjetti) säilyvät ennallaan.

## Työkaveri apuun (toteutettu 0.23.0:ssa)

Käyttäjä valitsi 2026-12-24 kaikki osion 6 ideat. Päivystävä
työkaveri toteutettiin: pelaaja soittaa työkaverille huoltokirjasta
(A). Puhelu maksaa 90 € huoltobudjetista,
työkaveri saapuu 50 min kuluttua ja hoitaa vain yksinkertaisia itse
korjattavia tehtäviä ja aiheettomia tarkistuksia (ei sähkö- eikä
automaatiovikoja). Yössä hän ehtii hoitaa rauhallisella 2,
tavallisella ja kiireisellä 1 tehtävän.

## Avoimet kysymykset

Tulevat kehityssuunnat on koottu muistioon
[Jatkokehitys](muistiot/jatkokehitys.md): äänten viilaus, useampi yö ja
tallennus sekä anturiviat ja mittausten ristiintarkistus. Uudet ideat
0.22.0:n pohjalta ovat saman muistion osiossa 6 (arvio 2026-12-24):
asukkaiden palaute ja huumori, yöraportit ja tilastot, elävä talo
(visuaaliset vihjeet), arjen pienet huoltotyöt, työkaveri apuun eli
delegointi, päivystyshaasteet, toinen talo tai kausi 2 sekä äänet ja
1.0-valmistelu. Käyttäjä pyysi 2026-12-24 "Toteuta kaikki": kohdat
1–6 ja 8:n ei-ääniosat (käyttöehdot, README, ZIP, DOSBox-X-ohjeet,
tagi ja viimeinen testikierros) toteutettiin versiona 0.23.0.
Toinen talo (kohta 7) ja äänten viilaus (kohta 8) jäivät odottamaan
käyttäjän palautetta; verkon paineen itse nosto jätettiin pois,
koska se muuttaisi aiemmin sovittua 0.6.0:n päätöstä ja vaatisi
käyttäjän varmistuksen.

Kehityssuunta 3 (anturiviat ja mittausten ristiintarkistus) on
aloitettu: vaihe 1 toteutettiin versiossa 0.12.0, vaihe 2
versiossa 0.13.0 ja vaihe 3 versiossa 0.22.0 (ks.
[Anturiviat](muistiot/anturiviat.md)). Paluuvesianturin johdinvika,
paineanturin piilottama matala paine ja IV:n paine-eroanturi on nyt
toteutettu; monimutkaisemmat anturiviat ovat yhä ideoita.

Tallennus ja lataus (0.16.0), usean yön kampanja (0.17.0), osion 4
ideat ja neljäs yö (0.20.0), osion 5 ideat, viides yö ja IV-koneen
sähköviat (0.21.0), anturivikojen vaihe 3, kuudes yö ja
karttanäkymä (0.22.0) sekä osion 6 ideat, seitsemäs yö, työkaveri,
päivystyshaasteet, palaute, päiväkirja ja visuaaliset vihjeet
(0.23.0) on toteutettu. Käyttäjä hyväksyi 2026-12-24 kaikki
muistion [Jatkokehitys](muistiot/jatkokehitys.md) osion 5 ideat ja
pyysi lisäksi IV-koneen sähkövikoja (palanut sulake, hajonnut
kontaktori); ne toteutettiin versiona 0.21.0 (ks. README.TXT ja
VERSIOHISTORIA.TXT). Ilmoitusaikojen vaihtelu toteutettiin
siemenpohjaisella deterministisellä generaattorilla: siemen
tallennetaan peliin (SEED), skriptitilassa siemen on kiinteä 4242 ja
siemen 0 säilyttää vanhat kiinteät ajat. Vioilla ja mittauksilla ei
yhä ole satunnaislukuja. Seuraava kehitys odottaa käyttäjän
palautetta ja valintoja.

Agentin oma pelitestausmenetelmä on käytössä:
`HUOLTO.EXE play <skripti>`, CHECK- ja DUMP-komennot sekä SMOKE.TXT
ja LOAD.TXT (ks. [AI-agentin pelitestaus](muistiot/ai-testaus.md)).

Peli ja tekniikka:

- Tallennuspaikat: kolme tallennuspaikkaa (HUOLTO.SAV, HUOLTO1.SAV,
  HUOLTO2.SAV) ja varmuuskopio *.BAK (0.20.0).
- Kuka tekee grafiikan ja äänet?
- Miten peli jaetaan? (ladattava tiedosto GitHubissa)

Pelisuunnittelu:

- Miten korjaaminen toimii käyttöliittymässä?
- Pelaajan väsymys (kunto) jätetään pois (päätetty 2026-12-23).
- Mitä vikoja milläkin työkalulla voi tutkia? Tarkentuu myöhemmin.
- Miten resurssit vaikuttavat toisiinsa? Miten yövuoron tulos siirtyy
  seuraaviin öihin?
- Miten puutteellinen kirjaus näkyy pelissä konkreettisesti?
  (0.8.0: puutteellinen kirjaus nostaa ammattilaisen hintaa 50 €.)
- Useat yöt: seitsemän yötä samassa talossa (0.23.0; 0.22.0:ssa
  kuusi, 0.21.0:ssa viisi ja 0.20.0:ssa neljä yötä).
- Vaikeustasot: rauhallinen, tavallinen ja kiireinen (0.20.0,
  päätetty 2026-12-24). Peli ei käytä satunnaislukuja.
- Yövuoron tulos siirtyy seuraavaan yöhön: budjetin säästö ja
  hoitamattomat tehtävät jatkuvat; korjatut viat palaavat uusina
  (päätetty 2026-12-23).
- Työkaveri apuun: toteutettu 0.23.0:ssa (päivystävä työkaveri,
  puhelu 90 € budjetista, rajattu tehtävävalikoima ja 1–2 tehtävää
  yössä; ks. [Jatkokehitys](muistiot/jatkokehitys.md) osio 6,
  kohta 5).
- Tarkistetaan pelin termilista, kun peli on valmis. Osa termeistä
  voi olla pelin kontekstissa OK (esim. säätöautomatiikka vai
  rakennusautomaatio). Silloin päätetään mahdollisista muutoksista.

## Muutosloki

- 2026-12-22: Muistio luotu. Ei vielä pelisuunnitelmaa.
- 2026-12-22: Konseptin ensimmäinen hahmotelma kirjattu.
- 2026-12-22: Tavoitteeksi kirjattu viihdyttävä peli, ei realistinen
  työnohjausohjelma. Taustaksi kirjattu kiinteistönhuoltajan opinnot.
- 2026-12-22: Lisätty rakennuksen tilat, puhelimitse tulevat
  vikailmoitukset, yövuoron tavoite ja resurssit (aika, kunto, raha,
  maine, työkalut).
- 2026-12-22: Vahvistettu tavoite selvitä useampi yö. Työkaverit ja
  tehtävien delegointi kirjattu avoimeksi ideaksi.
- 2026-12-22: Lisätty diagnoosi-idea ja alustava talousmalli
  (työaika, huoltobudjetti, rakennuksen kunto, asukastyytyväisyys).
- 2026-12-22: Vahvistettu, että huoltobudjetti on taloyhtiön rahaa ja
  työkalut kuuluvat peliin. Työkalujen vaikutus ja hankintatapa
  avoimiksi.
- 2026-12-22: Työkaluidea hyväksytty (perustyökalut, erikoistyökalut,
  ulkopuolinen palvelu). Väsymys (kunto) jäi avoimeksi.
- 2026-12-22: Pelin haaste kirjattu: aika, priorisointi ja vastuun
  kantaminen. Kirjaus seuraavalle työvuorolle jäi avoimeksi.
- 2026-12-22: Kiireellisyysjärjestelmä kirjattu: neljä luokkaa,
  alustava kiireellisyys, asukkaan epätarkka kuvaus ja pelimaailman
  vihjeet. Pelaaja tekee lopullisen arvion.
- 2026-12-22: Päätetty: asukas voi vähätellä vakavaa vikaa. Luokat
  näkyvät tekstinä ja värinä. Seuraukset johtuvat viasta. Huoltokirja
  kirjaa siirrot. Anturiviat kirjattu jatkokehitykseen.
- 2026-12-22: Päätetty vikojen seuraukset ja pahenemisnopeudet,
  kirjauksen ajankäyttö ja ammattilaisten hinnat. Luvut ovat
  pelitasapainotusta.
- 2026-12-22: Tekniset lähtökohdat kirjattu: C, Open Watcom 2.x,
  16-bittinen DOS, HUOLTO.EXE, VGA Mode 13h, 320 × 200, 256 väriä,
  AdLib/OPL2, DOSBox-X ja näppäimistöohjaus.
- 2026-12-22: MVP:n tavoitteet, ohjaus, äänet, hakemistorakenne ja
  kehitysjärjestys kirjattu. Päätetty, ettei mielivaltaisia
  pistemenetyksiä käytetä.
- 2026-12-22: Vaihe 1 toteutettu: HUOLTOMIES/src, Makefile ja
  README.TXT. HUOLTO.EXE kääntyy Open Watcomilla ja toimii
  DOSBox-Stagingissa (VGA 13h ja paluu tekstinäyttöön).
- 2026-12-22: Vaihe 2 toteutettu: testihuone, pelihahmo, nuolinäppäin-
  liikkuminen ja törmäykset. Testiajo (HUOLTO.EXE test) meni läpi
  DOSBox-Stagingissa.
- 2026-12-22: Versiohistoria aloitettu tiedostoon
  HUOLTOMIES/VERSIOHISTORIA.TXT. Versiointi X.Y.Z: 0.1.0 = VGA-testi,
  0.2.0 = testihuone ja liikkuminen.
- 2026-12-22: Versio 0.2.1: poistettu hahmon vilkkuminen (osittainen
  uudelleenpiirto ja pystytahdistus) ja parannettu näppäinten
  tunnistusta.
- 2026-12-22: Vaihe 3 toteutettu (versio 0.3.0): interaktiiviset
  esineet, käyttöliittymä (HUD, tehtävälista, inventaario, esinepaneeli,
  valikko) ja oma 5 x 7 kirjasin. Testattu DOSBox-Stagingissa.
- 2026-12-22: Versio 0.3.1: alapalkki piirretään vain, kun sen teksti
  muuttuu, jotta se ei välähdä joka liikkeellä.
- 2026-12-22: Versio 0.3.2: piirto suoraan näyttömuistiin (nopeampi
  suorakaide, sprite, kirjaimet ja tyhjennys). Poistaa uudelleenpiirron
  nykimisen.
- 2026-12-22: Päätetty: peli on viihdettä, ei opetusta. Määräyksistä
  ja luvista voidaan ottaa vapauksia. Vastuu rajataan käyttöehdoissa,
  jotka kirjoitetaan myöhemmin.
- 2026-12-22: Agentin rooli kirjattu: apusuunnittelija, joka käyttää
  omaa tietoaan ja hakee lisätietoa tarvittaessa. Realismihuomio
  kirjattu: pumppu ei näytä lämpötiloja; analogiset mittarit ja
  automaation anturit ja näytöt ovat eri asioita.
- 2026-12-22: Vaihe 4 toteutettu (versio 0.4.0): lämmitysjärjestelmän
  simulaatio (heating.c) ja ensimmäinen vika, patterin suljettu
  termostaattiventtiili. Pumppu, mittarit ja automaation näyttö ovat
  erillisiä kohteita. Testattu DOSBox-Stagingissa.
- 2026-12-22: Kehitysideaksi kirjattu erillinen graafinen
  mittarinäkymä. Nykyinen malli, jossa pelaaja kävelee mittarilta
  toiselle, ei tunnu hyvältä.
- 2026-12-22: Päätetty: mittarit avautuvat yhdestä mittaritaulusta
  lämmönjakohuoneessa. Laitekohteet säilyvät ja avaavat yhteisen
  näkymän. Resoluutio vaihdetaan VGA Mode 12h:hon (640 × 480).
  Resoluution vaihto ja mittarinäkymä toteutetaan ennen vaihetta 5.
- 2026-12-22: Tarkka suunnitelma Mode 12h -muutokselle ja
  mittarinäkymälle kirjoitettu muistioon tekniikka.md. Toteutus
  odottaa hyväksyntää.
- 2026-12-22: Sovittu: termilista tarkistetaan pelin valmistuttua.
  Osa termeistä voi olla pelin kontekstissa OK (esim.
  säätöautomatiikka vs rakennusautomaatio).
- 2026-12-22: Päätetty: pelissä käytetään vakiintuneita
  ammattitermejä. Puhekieli on sallittua vain keskustelussa.
  Epäselvät termit varmistetaan internetistä (esim. sanastot,
  laitevalmistajat, alan oppaat).
- 2026-12-22: Versio 0.4.2: pelin termit korjattu: kiertovesipumppu,
  rakennusautomaatio, patteriventtiili, työkalukärry, lämpömittari.
- 2026-12-22: Suunnitelma 0.5.0 päivitetty: kohteena suomalainen
  kerrostalo ja sen lämmönjakokeskus, ei omaa kattilaa.
  Mittaristo jaettu kolmeen osaan: kaukolämpö (ensiö),
  lämmitysverkko (toisio) ja käyttövesi. Mittarit johdetaan samasta
  simulaatiosta (ulkolämpötila, säätöventtiili, pumppu, paine,
  lämmönsiirrin). Laajennukset (anturiviat, väärät lukemat,
  mittausten vertailu, johdotusviat) kirjattu myöhempiin
  versioihin. Ei vielä toteutettu.
- 2026-12-22: Versio 0.4.1: mittareiden tekstit realismin mukaan.
  Vihjeet ja valmiit tulkinnat pois: pumppu näyttää vain tilansa,
  paluumittari ei näytä eroa menoveteen, painemittari näyttää lukeman
  ja asteikon rajat ilman "normaali"-arviota. Pelaaja lukee ja
  päättelee itse.
- 2026-12-22: Täsmennetty sanamuotoa: kohde on usean asunnon
  kerrostalo, ei omakotitalo. Suunnitelman sana "kaukolämpötalo"
  korjattu.
- 2026-12-22: Versio 0.5.0 toteutettu: VGA Mode 12h (640 × 480),
  asettelu uusiksi, kaukolämpötalon lämmönjakokeskuksen kolmiosainen
  simulaatio (kaukolämpö, lämmitysverkko, käyttövesi) kytkettynä
  mittareihin, kartan mittaritaulu ja graafinen mittarinäkymä.
  Testattu DOSBox-Stagingissa: TEST OK, SHOTS OK. Kuvat tarkistettu.
- 2026-12-23: Versio 0.6.0 (vaihe 5) toteutettu: yövuoron kello
  22:00–06:00, kolme vikaa ja pumpun aikapohjainen pysähtyminen,
  huoltokirja (lyhyt kirjaus 1 min / luovutuskirjaus 3 min) ja
  vuoron yhteenveto. Testattu DOSBox-Stagingissa: TEST OK, SHOTS OK.
- 2026-12-23: Versio 0.6.1: piirto-ongelmien korjaus. Kello piirretään
  alapalkkiin vain muuttuneilta numeroilta (ei koko palkin tyhjennystä
  ja uudelleenpiirtoa joka minuutilla), kello päivittyy myös
  paikallaan seisten ja tehtävälistan K = KIRJAUS avaa huoltokirjan.
- 2026-12-23: Versio 0.7.0 (vaihe 6) toteutettu: vikailmoitukset
  puhelimitse, kiireellisyysluokat tekstinä ja värinä, ilmoitusnäkymä
  ja tehtävänimet ilmoituksen mukaan. Testattu DOSBox-Stagingissa:
  TEST OK, SHOTS OK (15 kuvaa).
- 2026-12-23: Versio 0.8.0 (vaihe 7) toteutettu: ammattilaisen
  tilaaminen (T huoltokirjassa), huoltobudjetti 600 €, vianrajauksen
  vaikutus hintaan (+50 € ilman tarkkaa luovutuskirjausta),
  peruutus ennen saapumista, asentajan työ taustalla ja ilmoitus
  valmistumisesta, uudet tilat TILATTU ja HOIDETTU sekä
  ammattilaiskulut yhteenvetoon. Testattu DOSBox-Stagingissa:
  Open Watcom -käännös ilman virheitä, TEST OK, SHOTS OK (18 kuvaa).
  Kuvat SHOT10, SHOT16, SHOT17 ja SHOT18 tarkistettu.
- 2026-12-23: Kirjattu AGENTS.md:hen ja PROJEKTI.md:hen, että käyttäjä
  ei ymmärrä GitHubin käytöstä koodin kehityksessä käytännössä mitään.
  Agentin tehtävä on käyttää GitHubia ja versioiden hallintaa hyvien
  tapojen mukaan käyttäjän puolesta.
- 2026-12-23: Päätetty: commitit puskataan GitHubiin heti niiden
  tekemisen jälkeen, jotta ne eivät jää vain agentin työtilaan.
  Pushattu haara: freebuff/99157db78283311773ef0e78 (PR #1).
- 2026-12-23: Päätetty: pull request avataan heti ensimmäisen pushin
  jälkeen, ja myöhemmät commitit näkyvät samassa pull requestissa.
  Käyttäjä osaa testata uutta versiota pelaamalla ja antaa palautetta
  ja korjausehdotuksia. Pull request pidetään avoinna, kunnes käyttäjä
  on tyytyväinen; korjaukset tehdään samaan haaraan ja samaan pull
  requestiin. Muutokset ja testaus kerrotaan selkeästi suomeksi.
- 2026-12-23: Versio 0.8.1 (korjaus pelaajapalautteen mukaan):
  spriten piirto VGA:n kirjoitustilassa 2 (nopea, ei vilkkumista),
  näppäimistön toisto nopeaksi (250 ms, 30 merkkiä/s) ja liikkuminen
  tasaiseksi 2 pikselin askelin joka ruudunpäivityksellä.
  Testattu DOSBox-Stagingissa: TEST OK, SHOTS OK (18 kuvaa).
- 2026-12-23: Versio 0.8.2 (korjaus pelaajapalautteen mukaan):
  lämmönjakohuoneen / mittariston piirto nopeutui. write_masked_byte
  lukee vanhan tavun piirisalvoihin (volatile) ja kirjoittaa
  set/reset-värillä ja bittimaskilla; sprite käyttää samaa
  funktiota, joten sen läpinäkyvät pikselit ovat nyt oikein.
  Testattu DOSBox-Stagingissa: TEST OK, SHOTS OK (18 kuvaa),
  mittarinäkymä pikselilleen sama kuin ennen. shots -only kesti
  6,2–6,5 s (ennen 8,4–11,1 s).
- 2026-12-23: Versio 0.8.3 (korjaus pelaajapalautteen mukaan):
  hahmon liike. Sprite piirretään tavu kerrallaan värikohtaisilla
  maskeilla. Hahmon tausta tallennetaan muistiin ja palautetaan
  liikkuessa, joten laattoja ei enää piirretä uudelleen kesken
  liikkeen. Liikeaskel: KEY_STEP 5, MOVE_PENDING 10, MOVE_STEP 2.
  Testattu: TEST OK, SHOTS OK, kuvat samat kuin 0.8.2:ssa,
  liiketesti (kuva liikkeen jälkeen sama kuin tuore piirto).
- 2026-12-23: Versio 0.8.4: hahmon piirto liikkeessä yhdellä
  kirjoituksella. Vanhan ja uuden spriten alue rakennetaan muistissa
  (puhdas tausta + uusi sprite) ja kirjoitetaan kerralla, joten
  hahmon alaosa ei enää katoa välissä. player_erase -> player_forget.
  Testattu: TEST OK, SHOTS OK (kuvat samat kuin 0.8.2), liiketesti OK.
- 2026-12-23: Versio 0.8.5: suuntabugi korjattu. Pystysuunnan
  jälkeen sivunappain ei toiminut, koska vanha move_dy nollasi uuden
  sivusuunnan. Nyt nuolinappain asettaa suunnan suoraan.
  Testattu: TEST OK, SHOTS OK.
- 2026-12-23: Seuraava vaihe kirjattu: vaihe 8 (useampi huone ja
  käytävä: lämmönjakohuone + käytävä + asunto 12, ovet ja
  siirtyminen). Ohjeet uudelle agentille tiedostossa
  SEURAAVA_AGENTTI.md. Tavoiteversio 0.9.0.
- 2026-12-23: Versio 0.9.0 (vaihe 8) toteutettu: useampi huone ja
  käytävä. Huoneet ovat LAMMONJAKOHUONE, KAYTAVA ja ASUNTO 12.
  Oven kohdalla Enter siirtyy toiseen huoneeseen oven luo, ja
  alapalkin vihje kertoo, minne ovi johtaa. Kohteet ovat
  huonekohtaisia; PATTERI (ASUNTO 12) on asunnossa 12. Testattu
  DOSBox-Stagingissa: Open Watcom -käännös ilman varoituksia,
  TEST OK, SHOTS OK (20 kuvaa). Liikkumista ja oven käyttöä
  pelaamalla ei voitu testata automaattisesti.
- 2026-12-23: Versio 0.10.0 (vaihe 9) toteutettu: AdLib/OPL2-äänet
  (audio.c/audio.h): askeleet, oven ääni, pumpun hurina ja kolina,
  puhelinilmoituksen kaksisävelinen hälytys ja asentajan
  valmistumisen kilahdus. Testattu DOSBox-Stagingissa: Open Watcom
  -käännös ilman varoituksia, TEST OK, SHOTS OK (20 kuvaa) ja
  OPL2-rekisterikirjoitusten tarkistus erillisellä testiajolla.
  Ääniä ei voitu kuunnella tässä ympäristössä.
- 2026-12-23: Versio 0.10.1 (korjaus pelaajapalautteen mukaan): äänet
  kuuluivat mutta olivat todella hiljaiset. audio.c:n OPL2-TL-arvot
  (kantajaoperaattorien vaimennus) pienennettiin, joten äänet ovat
  noin 3–13 kertaa kovemmat. Testattu   DOSBox-Stagingissa: TEST OK, SHOTS OK (20 kuvaa) ja OPL2-rekisteritarkistus (myös TL-arvot).
  Ääniä ei kuunneltu kehitysympäristössä.
- 2026-12-23: Versio 0.11.0 (pienet viimeistelyt): huoneen nimi
  peliruudun yläreunaan ja lämpömittarin käyttö tutkimisessa
  (patterin ja pumpun pintalämpötila paneelista L:llä). Kehitysmuistio
  jatkokehitys.md järjestetty: äänten viilaus, useampi yö ja
  tallennus, anturiviat ja mittausten ristiintarkistus. Testattu
  DOSBox-Stagingissa: TEST OK, SHOTS OK (20 kuvaa).
- 2026-12-23: Käyttäjä hyväksyi 0.11.0:n ja pyysi yhdistämään
  commitit päähaaraan. Haara yhdistettiin `main`-haaraan
  (merge-commit 317ffe4); PR #3 suljettiin. Päähaarassa on nyt
  versiot 0.10.0, 0.10.1 ja 0.11.0.
- 2026-12-23: Valittu kehityssuunnaksi 3: anturiviat ja mittausten
  ristiintarkistus. Suunnitelma (vaihe 1, versio 0.12.0) kirjattu
  muistioon anturiviat.md. Suunnitelma odottaa käyttäjän vahvistusta;
  ei vielä toteutettu.
- 2026-12-23: Käyttäjä hyväksyi anturiviat-suunnitelman sellaisenaan.
  Versio 0.12.0 toteutettu: automaation säätö mitatusta menovedestä,
  menoveden lämpötila-anturin vika, neljäs tehtävä (AUTOMAATIO-
  ASENTAJA, 160 €, 60 min), huoltobudjetti 750 € ja kosketusmittaus
  mittarinäkymässä. Testattu DOSBox-Stagingissa: TEST OK ja
  SHOTS OK (24 kuvaa).
- 2026-12-23: Käyttäjä hyväksyi 0.12.0:n ja pyysi yhdistämään
  commitit päähaaraan. Haara yhdistettiin `main`-haaraan
  (merge-commit 8837bbc); PR #4 suljettiin. Päähaarassa ovat nyt
  versiot 0.1.0–0.12.0.
- 2026-12-23: Käyttäjä pyysi suunnittelemaan ja toteuttamaan lisää
  vikoja. Versio 0.13.0 toteutettu: ulkolämpötila-anturin vika
  (anturi jumissa +10 °C, säätökäyrän tavoite 30 °C, patterit
  haaleita) ja käyttöveden lämpötila-anturin vika (anturi jumissa
  58 °C, todellinen käyttövesi 22 °C), tehtävät 5 ja 6
  (AUTOMAATIOASENTAJA 140 € / 60 min ja 110 € / 45 min), budjetti
  1000 € ja kuuden tehtävän asettelut. Testattu DOSBox-Stagingissa:
  TEST OK ja SHOTS OK (28 kuvaa).
- 2026-12-23: Käyttäjä pyysi testien nopeuttamiseksi
  pikaliikkumisen (Shift + nuoli, 4x) ja aikaa nopeuttavan napin
  (F, 8x). Versio 0.14.0 toteutettu: input_shift_down,
  queue_move/move_frame_step, nopea kello (shift_tick_seconds,
  shift_toggle_time_fast), HUD-merkintä, valikon ohjeet ja kuvat
  SHOT29–SHOT30. Testattu DOSBox-Stagingissa: TEST OK (uusi rivi
  "TEST fast=1") ja SHOTS OK (30 kuvaa).
- 2026-12-23: Käyttäjä kokeili uusinta versiota ja pyysi yhdistämään
  0.13.0:n ja 0.14.0:n päähaaraan. Haara yhdistettiin `main`-haaraan
  (merge-commit ace2a77); PR #5 suljettiin. Päähaarassa ovat nyt
  versiot 0.1.0–0.14.0.
- 2026-12-23: Käyttäjä testasi 0.14.0:n pelatessa: nopeutukset
  (Shift + nuoli 4x ja F 8x) toimivat hyvin.
- 2026-12-23: Käyttäjä valitsi seuraavaksi vaiheeksi tallennuksen ja
  usean yön. Suunnitelma (0.15.0 tallennus ja lataus, 0.16.0 useampi
  yö) kirjattu muistioon useampi-yo.md. Odottaa käyttäjän valintoja
  ennen toteutusta.
- 2026-12-23: Käyttäjän valinnat tallennuksen ja usean yön
  suunnitelmaan kirjattu: 3 yötä, 1000 €/yö siirtyvällä säästöllä,
  automaattinen tallennus yön alussa + TALLENNA PELI Esc-valikosta,
  uusia vikoja öille 2 ja 3, ei väsymystä. Uusien vikojen ehdotus
  U1–U4 lisätty suunnitelmaan; odottaa vahvistusta ennen toteutusta.
- 2026-12-23: Käyttäjä palautti, että asunnot ja muut tilat puuttuvat
  yhä eikä talo näytä talolta. Versio 0.15.0 toteutettu: koko talo
  (24 huonetta), piha ja julkisivu, porrashuoneet A ja B (3 kerrosta),
  12 asuntoa kolmella pohjaratkaisulla peilikuvineen, kellari,
  ilmanvaihtokonehuone, sähköpääkeskus ja varasto, 46 ovilinkkiä,
  numeroidut asuntojen ovet, muiden asuntojen patterit, IV-kone,
  sähköpääkeskus ja varaston hyllyt kohteina (22 kohdetta). Testattu
  DOSBox-Stagingissa: Open Watcom
  -käännös ilman varoituksia, TEST OK (uusi rivi rooms/doors/walk/
  objects/tiles) ja SHOTS OK (43 kuvaa). Tallennuksen ja usean yön
  suunnitelma siirretty versioihin 0.16.0 ja 0.17.0.
- 2026-12-23: Versio 0.16.0 (tallennus ja lataus) toteutettu:
uusi moduuli save.c/save.h, tiedosto HUOLTO.SAV (tekstimuoto
HUOLTO-SAVE 1, kirjoitus HUOLTO.TMP:n kautta), aloitusvalikko
(UUSI PELI / JATKA PELIA / LOPETA), Esc-valikkoon TALLENNA PELI
ja muistutus tallentamisesta, automaattinen tallennus uuden pelin
alussa, vahvistus vanhan tallennuksen päälle ja tallennuksen
poisto yhteenvedon jälkeen. Tilannekuvat shift-, heating-, world-
ja player-moduuleihin; heating.c:hen paluuveden anturivika sekä
ulko- ja käyttövesianturin tilat 0/1/2 (U2–U4 valmisteltu).
Testattu DOSBox-Stagingissa: Open Watcom -käännös ilman
varoituksia (14 moduulia, medium-malli -mm), TEST OK (uusi rivi
"TEST save=1") ja SHOTS OK (45 kuvaa). Kuvat SHOT30, SHOT44 ja
SHOT45 tarkistettiin. Aloitus- ja Esc-valikkojen näppäilyä sekä
sovelluksen sulkemista ja uudelleenkäynnistystä ei voi testata
  automaattisesti; pyydetään käyttäjää kokeilemaan pelaamalla.
- 2026-12-23: Versio 0.17.0 (usean yön kampanja ja uudet viat)
  toteutettu agentin itsenäisellä päätöksellä. Käyttäjä pyysi lisää
  uusia vikoja uusille öille, joten öiden 2 ja 3 mallipohjat ovat
  `6 7 10 3 4 12` ja `0 11 2 13 8 9` (neljä uutta vikaa kummallakin
  yöllä, U1–U8). Uudet viat: U1 säätöventtiili jumissa, U2 paluuveden
  anturi 45 C (ilmoitus 22:30), U3 ulkoanturi -25 C, U4 käyttövesianturi
  22 C / vesi 75 C, U5 pumppu pysähtynyt (pelaaja voi käynnistää
  paneelista), U6 paluuveden anturi 25 C, U7 käyttövesianturi 45 C /
  vesi 75 C ja U8 menoanturi 60 C. Uusi moduuli script.c/script.h
  (HUOLTO.EXE play <skripti>), skriptit SMOKE.TXT ja LOAD.TXT,
  skriptitilassa pysäytetty seinäkello ja ADVANCE-komento. Testattu
  DOSBox-Stagingissa: Open Watcom -käännös ilman varoituksia (15
  moduulia, medium-malli -mm), TEST OK (`TEST nights=1`), SHOTS OK
  (57 kuvaa) ja SMOKE/LOAD RESULT OK (9/9 ja 4/4 CHECK PASS).
  Kuvat SHOT44, SHOT46–SHOT57 ja skriptikuvat tarkistettiin.
- 2026-12-24: Seuraavat kehitysideat arvioitu ja järjestetty
  tärkeysjärjestykseen muistion jatkokehitys.md osioon 4 (10 ideaa,
  työmääräarviot, ehdotettu toteutusjärjestys 0.18.0–0.20.0).
  Käyttäjä pyysi arvion eikä vielä toteutusta; mitään koodia ei
  muutettu.
- 2026-12-24: Käyttäjä valitsi "Toteuta kaikki". Versio 0.20.0
  toteutettu: kaikki kymmenen kehitysideaa ja neljäs yö (7
  tehtävää, vikatyypit 14–20, yhteensä 25 tehtävää), asukassävyt,
  itse korjattavat viat, erikoistyökalut, pahentuminen, äänten
  mykistys, vaikeustasot, kolme tallennuspaikkaa varmuuskopiolla,
  tallennusmuoto HUOLTO-SAVE 2 (lukee myös v1:n), tilastot
  HUOLTO.REC ja ohjeruutu. Uudet moduulit iv.c, help.c ja stats.c
  (18 moduulia). Testattu DOSBox-Stagingissa: Open Watcom -käännös
  ilman varoituksia, TEST OK (`TEST nights=1`,
  `TEST extra=1 tools=1 diff=1 worse=1 save2=1 stats=1`), SHOTS OK
  (68 kuvaa), SMOKE.TXT 16/16 PASS ja LOAD.TXT 8/8 PASS
  (`RESULT OK`). Ääniä ei kuunneltu eikä vapaata pelaamista
  testattu; käyttäjä voi kokeilla niitä pelaamalla.
- 2026-12-24: Käyttäjä hyväksyi kaikki osion 5 ideat ja pyysi lisäksi
  IV-koneen sähkövikoja (palanut sulake, hajonnut kontaktori). Versio
  0.21.0 toteutettu: viides yö (vikatyypit 21–27, 32 tehtävää),
  ilmoitusaikojen siemenpohjainen vaihtelu, vakavien vikojen
  seuraukset (lisälasku 60–200 €), sää (-5 -> -18 C), tallennus
  HUOLTO-SAVE 3 (lukee v1/v2/v3), tallennuspaikan tiedot,
  tilastoruutu ja historia (HUOLTO-STATS 2), harjoittelutila,
  sijaintivihje, äänenvoimakkuus, taustaäänet ja uudet asukassävyt.
  Testattu DOSBox-Stagingissa: Open Watcom -käännös ilman
  varoituksia, TEST OK, SHOTS OK (81 kuvaa), SMOKE.TXT 24/24 ja
  LOAD.TXT 10/10 PASS (`RESULT OK`). Ääniä ja vapaata pelaamista ei
  testattu; käyttäjä voi kokeilla niitä pelaamalla.
- 2026-12-24: Käyttäjä huomasi, ettei SMOKE-testi avannut huoltokirjaa
  eikä pelin H-ohjetta oikeasti (tehtäviä ei ollut vielä tullut).
  Korjattu: script.c:n ADVANCE-komento luki arvon väärästä kentästä
  (aina 0); nyt arvo luetaan arg-kentästä. SMOKE.TXT avaa pelin H-ohjeen
  (S4.RAW), siirtää kelloa 10 min (ADVANCE 10), kuittaa ilmoituksen,
  tarkistaa ELAPSED 10 ja ACTIVE 1 sekä avaa huoltokirjan tehtävällä
  (S4B.RAW). Testattu: make 0 varoitusta, SMOKE.TXT 24/24 PASS,
  LOAD.TXT 10/10 PASS (`RESULT OK`); S4, S4B ja S5 tarkistettiin silmin.
- 2026-12-24: Käyttäjä valitsi prioriteettilistan kohdat 2 ja 3
  (anturivikojen vaihe 3 ja karttanäkymä). Versio 0.22.0 toteutettu:
  vikatyypit 28–30, kuudes yö (39 tehtävää), karttanäkymä (P,
  floormap.c/h), tallennus HUOLTO-SAVE 4 (IV:n viides kenttä ja
  VISITED-rivi), uudet testit ja kuvat SHOT82–SHOT87. Testattu:
  Open Watcom 19 moduulia, 0 varoitusta, TEST OK, SHOTS OK (87 kuvaa),
  SMOKE.TXT 25/25 ja LOAD.TXT 11/11 PASS (`RESULT OK`). Kuvat
  SHOT82–SHOT87 ja S2B tarkistettiin silmin. Ääniä ja vapaata
  pelaamista ei testattu; käyttäjä voi kokeilla niitä pelaamalla.
- 2026-12-24: Jatkokehitysideat arvioitu 0.22.0:n pohjalta muistion
  jatkokehitys.md osioon 6 (8 ideaa, työmääräarviot ja ehdotettu
  järjestys 0.23.0–0.25.0). Käyttäjä pyysi ideoita eikä vielä
  toteutusta; mitään koodia ei muutettu.
- 2026-12-24: Käyttäjä pyysi "Toteuta kaikki" (muistion jatkokehitys.md
  osion 6 ideat). Versio 0.23.0 toteutettu: seitsemäs yö (vikatyypit
  31–35: patterin ilmaaminen, porrashuoneen lamppu, käyttövesikierron
  pumppu, asunnon 9 sulake ja aiheeton kellarivaloilmoitus; kampanja
  46 tehtävää), työkaveri apuun (A, 90 €, saapuu 50 min, rajattu
  tehtävävalikoima), päivystyshaasteet (KOYHA YÖ, PUHDAS PÖYTÄ, KOKO
  KAMPANJA), aamun palaute, yöraportit ja päiväkirja (J), visuaaliset
  vihjeet (pimeä porrasvalo, lammikot, tukkeutunut IV-suodatin,
  pysähtynyt IV-puhallin, automaation ja sähkökeskuksen merkkivalot),
  tallennus HUOLTO-SAVE 6 (lukee
  v1–v6), tilastot HUOLTO-STATS 3, uusi testitiedosto test23.c,
  käyttöehdot KAYTTOEHDOT.TXT, päivitetty README ja DOSBox-X-ohjeet,
  ZIP-paketti sekä tagi v0.23.0. Toinen talo (osio 6 kohta 7),
  verkon paineen itse nosto ja äänten viilaus jätettiin pois
  käyttäjän varmistusta tai palautetta odottamaan. Testattu:
  Open Watcom 0 varoitusta, TEST OK (myös TEST v23=1), SHOTS OK
  (87 kuvaa), SMOKE.TXT 25/25 ja LOAD.TXT 11/11 PASS (RESULT OK).
  Ks. README.TXT ja VERSIOHISTORIA.TXT.
