Virheen tunnistavat ja korjaavat koodit demo projekti

## Projektin kuvaus

Ohjelma sisältää kokonaislukujen virheentunnistuksen sekä Hamming (7,4) -koodin, jolla voidaan tunnistaa ja korjata yksittäisiä bittivirheitä.

## Tiedostot
Ohjelman käynnistystiedosto.
- Käynnistää ohjelman.
- Näyttää päävalikon.
- Käsittelee käyttäjän valinnat.
- Kutsuu muita ohjelman toimintoja.

Virheentunnistimen otsikkotiedosto.
- Määrittelee `ErrorDetector`-luokan.
- Sisältää `checkNumber()`-funktion esittelyn.

Virheentunnistimen toteutustiedosto.
- Tarkistaa, että käyttäjän syöte on kokonaisluku.
- Tunnistaa negatiiviset luvut.
- Tulostaa virhe- tai onnistumisilmoituksen.

Virhetyyppien määrittelytiedosto.
- Sisältää `ErrorType`-enumeraation.
- Määrittelee `NEGATIVE_NUMBER`-virhetyypin.
- Sisältää `getErrorMessage()`-funktion, joka palauttaa virheilmoituksen.

Hamming-koodin otsikkotiedosto.
- Määrittelee `HammingCode`-luokan.
- Esittelee koodauksen, virheentunnistuksen, korjauksen ja metriikoiden laskennan.

Hamming-koodin toteutustiedosto.
- Koodaa 4-bittisen viestin 7-bittiseksi koodisanaksi.
- Laskee syndrooman.
- Tunnistaa ja korjaa yhden bittivirheen.
- Purkaa alkuperäisen viestin.
- Laskee Hamming-painon, Hamming-etäisyyden ja minimietäisyyden.

Ohjelmassa on kolme päätoimintoa:
1. **Kokonaisluvun virheentunnistus**
   - Tarkistaa käyttäjän syötteen.
   - Tunnistaa virheelliset syötteet ja negatiiviset luvut.
2. **Hamming (7,4) -koodaus ja korjaus**
   - Muodostaa 7-bittisen koodisanan 4-bittisestä viestistä.
   - Tunnistaa bittivirheen syndrooman avulla.
   - Korjaa yhden bittivirheen.
3. **Hamming-metriikat**
   - Laskee Hamming-painon.
   - Laskee kahden bittijonon Hamming-etäisyyden.
   - Laskee Hamming (7,4) -koodin minimietäisyyden.
## Tekijät
Elias Mäkinen, Kevin Rasulzade, Artem Sorokin, Kastriot Ademi