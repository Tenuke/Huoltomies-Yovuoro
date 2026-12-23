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
  haarassaan, avaa pull requestin kun muutos on valmis ja testattu,
  sekä ylläpitää versiotietoja (esim. tagit) kun se on tarpeen.
- Agentti ei jätä käyttäjälle GitHub-teknisiä askareita, joita tämä ei
  osaa tehdä. Jos jotain täytyy kysyä (esim. julkaistaanko vaihe
  päähaaraan), kysytään yksinkertaisella suomen kielellä ja
  kerrotaan, mitä se tarkoittaa.
- Muutosten pitää aina olla testattuja ennen päähaaraan tai pull
  requestiin viemistä.
- Commitit puskataan GitHubiin heti niiden tekemisen jälkeen. Näin
  työ on käyttäjän hallinnassa GitHubissa eikä jää vain agentin
  työtilaan. Push omaan haaraan ei muuta päähaaraa eikä riko mitään.
