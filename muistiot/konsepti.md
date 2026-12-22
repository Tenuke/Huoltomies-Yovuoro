# Pelin konsepti – Huoltomies – Yövuoro

Tila: alustava hahmotelma (2026-12-22).

## Nimi

Huoltomies – Yövuoro

## Ydinidea

- Pelaaja on kiinteistöhuollon päivystäjä yövuorossa suuressa
  asuinkiinteistössä.
- Talossa tuntuu olevan loputtomasti ongelmia.
- Talossa on tavanomaisia teknisiä järjestelmiä. Ne hajoavat:
  lämmitys, pumput, sulakkeet ja muut.
- Asukkaat ilmoittavat vioista puhelimitse. Kaikki ilmoitukset eivät
  ole kiireellisiä, mutta jotkut ovat.
- Aluksi pelaaja työskentelee yksin.
- Tavoite: etsiä vikoja, tulkita mittareita ja korjaa järjestelmät,
  ennen kuin talo jäätyy. Koko yövuorosta pitää selvitä mahdollisimman
  hyvin.
- Pelaajan tavoite on selvitä lopulta useampi yö.
- Pelissä on simulaatiota, ongelmanratkaisua ja pientä huumoria.
  Huumori on tärkeä osa peliä.

## Tavoite ja lähtökohdat

- Tavoite on viihdyttävä peli, ei realistinen työnohjausohjelma.
  Pelin ei tarvitse olla täysin totuudenmukainen.
- Kiinteistötekniikan tuntemus ja yleinen tekninen ymmärrys auttavat
  pelaajaa pärjäämään.
- Inspiraatio: tekijä opiskelee tällä hetkellä kiinteistönhuoltajaksi.

## Rakennus

Suuri asuinkiinteistö. Siinä on:

- Asuntoja ja porraskäytäviä.
- Lämmönjakohuone.
- Ilmanvaihtokonehuone.
- Sähköpääkeskus.
- Kellaritiloja ja varastoja.
- Piha-alue.

## Pelin kulku

- Pelaaja saa vikailmoituksia asukkailta puhelimitse.
- Pelaaja kulkee rakennuksessa ja tutkii teknisiä tiloja.
- Pelaajalla on työkalut, mittarit ja varaosat.
- Vikoja pitää selvittää. Pelaaja ei vain paina "korjaa"-nappia.
- Aika kuluu, ja uusia vikailmoituksia tulee koko ajan.

## Diagnoosi: havainnoista päätelmään

- Pelaaja ei tiedä heti, mikä vika on.
- Hän saa havaintoja. Havaintojen perusteella hän muodostaa diagnoosin.
- Hyvä tutkiminen säästää rahaa ja ehkäisee turhia korjauksia.
- Asukkaat eivät yleensä anna ammattilaistason tietoa. He kertovat
  oman kokemuksensa ja oman epäilynsä vioista.
- Pelaajan pitää erottaa, mitä asukas sanoo, ja mitä mittarit ja
  laitteet oikeasti näyttävät.
- Hyvä huoltomies ei ole se, joka ostaa eniten varaosia. Hän on se,
  joka selvittää, mitä on oikeasti tapahtunut.

## Pelaajan resurssit

Tarkat kuvaukset ovat tiedostossa [Talousmalli](talousmalli.md).

| Resurssi | Merkitys |
| --- | --- |
| Työaika | Yövuoro päättyy aamulla. Tutkimus ja korjaus vievät aikaa. |
| Huoltobudjetti | Taloyhtiön raha. Kuluu varaosiin, ulkopuolisiin palveluihin ja suurempiin korjauksiin. |
| Rakennuksen kunto | Järjestelmien toimintakunto ja vaurioiden kertyminen. |
| Asukastyytyväisyys | Asukkaiden tyytyväisyys. Vaikuttaa lopputulokseen. |
| Työkalut | Mitä vikoja pystyt tutkimaan. Perustyökalut ovat autossa. Erikoistyökalut auttavat tutkimisessa ja ostetaan huoltobudjetista. |

Pelaajan tavoite on selvitä lopulta useampi yö. Pelissä yritetään
noudattaa tosielämää monelta osin.

Aiempi kunto (väsymys ja jaksaminen) ei ole listassa. On avoinna,
jääkö se peliin.

## Työkaverit (avoin idea)

Työkavereiden mukaantulo on avoin kysymys. On avoinna, toteutetaanko työkaverit ja millä tavalla.

Mahdollinen idea: pelaaja voi delegoida joitakin työtehtäviä
työkaverille. On avoinna, mitä resurssia delegointi kuluttaisi
(esimerkiksi rahaa, aikaa, kuntoa tai mainetta).

## Esimerkki: kylmät patterit

Kello 02:14 tulee vikailmoitus: patterit ovat kylmiä, mutta lämmintä
vettä tulee normaalisti.

Pelaaja tutkii lämmönjakohuoneen:

- Menoveden lämpötila 24 °C (luettu putken lämpömittarista).
- Paluuveden lämpötila 22 °C (luettu putken lämpömittarista).
- Lämmitysverkon paine 1,3 bar (analoginen painemittari).
- Kiertovesipumppu käy (pumpun tila, ei lämpötiloja).

Pelaajan pitää päätellä mittausten perusteella, mistä vikaa kannattaa
etsiä.

## Mittaustieto ja asukasilmoitukset

- Pelaajalle ei koskaan anneta väärää teknistä mittaustietoa.
  Ainoastaan asukkaan kuvaus voi olla epätarkka.
- Pelkkä tutkiminen ja mittareiden tarkistaminen ei kuluta rahaa.
- Kiireellisyysjärjestelmä on omassa tiedostossa
  [Kiireellisyys](kiireellisyys.md).
- Anturiviat ja mittausten vertailu ovat jatkokehitysidea:
  [Jatkokehitys](jatkokehitys.md).

## Kaksi pelitapaa

1. **Kävely:** Pelaaja liikkuu rakennuksessa omalla hahmollaan.
2. **Järjestelmät:** Teknisten järjestelmien tutkiminen ja korjaaminen
   tapahtuu erillisissä käyttöliittymissä (näkymissä).

## Avoimet kysymykset (konsepti)

- Miten korjaus tapahtuu käytännössä käyttöliittymässä? Valitaanko
  esimerkiksi työkalu ja kohde, vai tutkitaanko osia yksi kerrallaan?
- Miten useat yöt on tarkoitettu: onko yksi talo ja monta yötä, vai
  muuttuuko talo?
- Vaikuttaako yövuoron tulos (esim. maine) seuraaviin öihin?
- Toteutetaanko työkaverit ja miten? Mahdollinen idea on delegoida
  joitakin työtehtäviä. Avoinna: mitä resurssia delegointi kuluttaa?

## Muutosloki

- 2026-12-22: Ensimmäinen hahmotelma kirjattu.
- 2026-12-22: Lisätty tavoite (viihdyttävä peli, ei työnohjausohjelma)
  ja tausta (tekijä opiskelee kiinteistönhuoltajaksi).
- 2026-12-22: Lisätty rakennuksen tilat, vikailmoitukset puhelimitse,
  yövuoron tavoite ja resurssit (aika, kunto, raha, maine, työkalut).
- 2026-12-22: Vahvistettu tavoite selvitä useampi yö. Kirjattu
  työkaverit avoimeksi ideaksi: delegointi, kulutettava resurssi avoin.
- 2026-12-22: Lisätty diagnoosi-idea (havainnot ja asukkaiden
  epätarkat ilmoitukset) ja linkki talousmalli-tiedostoon.
- 2026-12-22: Vahvistettu, että huoltobudjetti on taloyhtiön rahaa ja
  työkalut kuuluvat peliin. Resurssitaulukko päivitetty.
- 2026-12-22: Lisätty sääntö: vain asukkaan kuvaus voi olla epätarkka,
  tekninen mittaustieto on aina oikeaa. Linkit kiireellisyys- ja
  jatkokehitysmuistioihin.
- 2026-12-22: Esimerkkiä tarkennettu: lämpötilat luetaan putkien
  mittareista ja paine painemittarista, pumppu näyttää vain tilansa.
