# Ohjeet koodaavalle agentille

Lue ja päivitä tiedostoa [PROJEKTI.md](PROJEKTI.md) ennen kuin teet
muutoksia. Se sisältää projektin tavoitteet, päätökset ja avoimet
kysymykset. Tarkemmat suunnitelmat ovat `muistiot/`-kansiossa. Päivitä
myös muistioiden muutoslokit.

- Kysy käyttäjältä varmistus, ennen kuin muutat jotain aiemmin sovittua.
- Käyttäjä osaa koodata vain vähän. Selitä asiat lyhyesti ja selkeästi
  suomeksi. Ehdota ja kysy, kun se on tarpeen.

## GitHub ja versioiden hallinta

- Käyttäjä ei ymmärrä GitHubin käytöstä koodin kehityksessä käytännössä
  mitään (haarat, commitit, pull requestit, merget, tagit).
- Siksi ai-agentin tehtävä on käyttää GitHubia hyvien tapojen mukaan
  ja huolehtia versioiden hallinnasta käyttäjän puolesta.
- Agentti tekee tarvittavat commitit selkein viestein, kehittää omassa
  haarassaan, avaa pull requestin heti ensimmäisen pushin jälkeen ja
  ylläpitää versiotietoja (esim. tagit) kun se on tarpeen. Myöhemmät
  commitit samaan haaraan näkyvät automaattisesti samassa pull
  requestissa.
- Käyttäjä ei osaa itse tarkistaa koodiin tehtyjä muutoksia. Hän osaa
  testata uutta versiota pelaamalla ja antaa sen jalkeen palautetta ja
  korjausehdotuksia. Siksi pull request avataan heti: se on paikka,
  josta uutta versiota voi seurata ja testata. Pull request pidetään
  avoinna, kunnes käyttäjä on tyytyväinen, ja palautteen korjaukset
  tehdaan samaan haaraan ja samaan pull requestiin.
- Pull requestin kuvauksessa ja loppuvastauksessa kerrotaan selkeästi
  suomeksi, mitä muuttui, miten se testattiin ja mitä käyttäjän
  kannattaa kokeilla pelissä.
- Agentti ei jätä käyttäjälle GitHub-teknisiä askareita, joita tämä ei
  osaa tehdä. Jos jotain täytyy kysyä (esim. julkaistaanko vaihe
  päähaaraan), kysytään yksinkertaisella suomen kielellä ja
  kerrotaan, mitä se tarkoittaa.
- Muutosten pitää aina olla testattuja ennen päähaaraan tai pull
  requestiin viemistä.
- Commitit puskataan GitHubiin heti niiden tekemisen jälkeen, ja
  pull request avataan heti ensimmäisen pushin jälkeen. Näin työ on
  käyttäjän hallinnassa GitHubissa eikä jää vain agentin työtilaan.
  Push ja pull request eivät muuta päähaaraa eikä riko mitään.
