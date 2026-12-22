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
- [Talousmalli](muistiot/talousmalli.md) – resurssit ja talouden periaatteet (alustava).

## Päätökset

Ei vielä lopullisia päätöksiä. Alustava hahmotelma on konsepti-
tiedostossa. Seuraavat asiat odottavat vahvistusta:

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
- Resurssit: aika, kunto, raha, maine ja työkalut. Tarkat kuvaukset
  ovat konsepti-tiedostossa.
- Diagnoosi: pelaaja ei tiedä vikaa heti. Hän saa havaintoja ja
  päättelee diagnoosin. Asukkaiden ilmoitukset ovat epätarkkoja.
  Hyvä tutkiminen säästää rahaa ja ehkäisee turhia korjauksia.
- Alustava talousmalli: resurssit ovat työaika, huoltobudjetti,
  rakennuksen kunto ja asukastyytyväisyys. Tarkat kuvaukset ovat
  talousmalli-tiedostossa. Tämä eroaa aiemmasta resurssilistasta, joten
  yhdistäminen odottaa vahvistusta.

## Avoin idea: työkaverit

Työkavereiden mukaantulo on avoin kysymys. On avoinna, toteutetaanko
ne ja millä tavalla.

Mahdollinen idea: pelaaja voi delegoida joitakin työtehtäviä
ratkaistavaksi. Avoinna on, mitä resurssia delegointi kuluttaisi.

## Avoimet kysymykset

Peli ja tekniikka:

- Kohdeympäristö: oikea DOS (esim. DOSBox), selain vai molemmat?
- Ohjelmointikieli ja työkalut?
- Kuka tekee grafiikan ja äänet?
- Julkaistaanko peli GitHubissa (esim. ladattava tiedosto)?

Pelisuunnittelu:

- Miten korjaaminen toimii käyttöliittymässä?
- Vahvistus talousmalliin: korvaako uusi talousmalli aiemman
  resurssilistan? Jäävätkö pelaajan väsymys (kunto) ja työkalut peliin?
- Miten resurssit vaikuttavat toisiinsa? Miten yövuoron tulos siirtyy
  seuraaviin öihin?
- Miten useat yöt toimivat: onko yksi talo ja monta yötä, vai
  useita taloja?
- Vaikuttaako yövuoron tulos seuraaviin öihin?
- Toteutetaanko työkaverit ja miten? Delegointi on mahdollinen idea.
  Avoinna: mitä resurssia delegointi kuluttaisi?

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
