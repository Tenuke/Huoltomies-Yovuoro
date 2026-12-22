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

| Resurssi | Merkitys |
| --- | --- |
| Aika | Yövuoro päättyy aamulla. |
| Kunto | Väsymys ja jaksaminen. |
| Raha | Varaosien ja työkalujen hankinta myöhemmin. |
| Maine | Asukkaiden tyytyväisyys. |
| Työkalut | Mitä vikoja pystyt tutkimaan. |

Pelaajan tavoite on selvitä lopulta useampi yö. Raha ja työkalut
liittyvät tähän: niitä voi hankkia myöhemmin.

Alustava talousmalli on omassa tiedostossa
[Talousmalli](talousmalli.md). Siinä resurssit ovat työaika,
huoltobudjetti, rakennuksen kunto ja asukastyytyväisyys. Se eroaa
hieman tämän taulukon resursseista. Yhdistäminen odottaa vahvistusta.

## Työkaverit (avoin idea)

Työkavereiden mukaantulo on avoin kysymys. On avoinna, toteutetaanko työkaverit ja millä tavalla.

Mahdollinen idea: pelaaja voi delegoida joitakin työtehtäviä
työkaverille. On avoinna, mitä resurssia delegointi kuluttaisi
(esimerkiksi rahaa, aikaa, kuntoa tai mainetta).

## Esimerkki: kylmät patterit

Kello 02:14 tulee vikailmoitus: patterit ovat kylmiä, mutta lämmintä
vettä tulee normaalisti.

Pelaaja tutkii lämmönjakohuoneen:

- Menoveden lämpötila 24 °C.
- Paluuveden lämpötila 22 °C.
- Lämmitysverkon paine 1,3 bar.
- Kiertovesipumppu käy.

Pelaajan pitää päätellä mittausten perusteella, mistä vikaa kannattaa
etsiä.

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
