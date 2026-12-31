# Ahto 0.2.1 – ahtojää

DAW:n valmistajaluettelossa plugin löytyy nimellä **Attic Workshop**. Aiempi asetustunnus säilyy.

16-ääninen stereoambientsoitin. Kosketin virittää kaksi hitaasti erkanevaa värähtelyä.
Jääkentän paine purkautuu pehmeänä laskevana liukuna, joka kirkastaa samalla
kaikkia soivia säveliä. Laiva jyskyttää omaa tahtiaan. Vedenalainen runkoääni hakeutuu
alimman pidetyn sävelen oktaaviin. Potkurin siivet sykkivät kohinassa.

- Ice säätää soitettavaa jäätä ja Pressure railoja, tuulta sekä veden liikettä.
- Ship ja Submarine säätävät erillisiä ohituksia. Nollassa kerros vaikenee.
- Bloom pidentää nousua ja jälkisointia. Pitch bend on ±2 puolisävelaskelta.
- Fractures säätää railon liukua, matalaa taivutusääntä ja soinnun kirkastumista. Nollassa tuuli ja vesi jäävät. Oletus on 0,44 myös vanhoissa tallennuksissa.

Ohitukset alkavat 2 ja 14 sekuntia äänimoottorin käynnistyksestä ja jatkuvat vaihtelevin
väliajoin. Kello käy myös tauoilla. Kaikki kerrokset vaimenevat koskettimien vapautuessa.
Ääni on synteettinen tulkinta ilman äänitteitä tai kaikuefektiä.

## Kääntäminen

CMake 3.22+, C++20 ja verkkoyhteys JUCE 8.0.6:n hakemiseen.
Windowsissa Visual Studio 2022 ja Desktop development with C++.

    cmake -S . -B build
    cmake --build build --config Release

VST3 ja Standalone löytyvät build/Ahto_artefacts/Release-kansiosta.
Standalone tarvitsee MIDI-syötteen.

## Kuuntelutesti

Riippumaton renderöijä soittaa yhtä sointua 38 sekuntia ja jättää 7 sekuntia hännälle.
Valinnaiset kuusi arvoa välillä 0–1 ovat säätimien järjestyksessä.
Esimerkki Bashissa tai Windowsin cmd:ssä valmiilla render-ohjelmalla.

    g++ -O3 -std=c++20 render.cpp -o render
    ./render | ffmpeg -f f32le -ar 48000 -ac 2 -i - -b:a 320k demo.mp3

## Käyttöliittymä 0.2.1

Ensimmäisellä avauksella käytetään yhteistä oletusta tai Studio Dark -teemaa.

Yläpalkissa on kuusi standarditeemaa ja 75–200 % zoomaus. Set default tallentaa yhteisen teeman ja koon. Default seuraa yhteistä valintaa seuraavalla avauskerralla. Teema ja koko valitaan erikseen, ja kokovalikko näyttää todellisen koon. Ulkoasu on käyttäjäkohtainen. Äänipresetit ja automaatiot eivät sisällä teemaa.

**Uutta 0.2.1:ssä:** julkaisijan näkyvä nimi on Attic Workshop (ennen Vuohi). Pluginin tunniste ei muuttunut, joten vanhat projektit löytävät sen. Aiemmin valittu teema luetaan vanhasta asetuskansiosta. Yhteisestä kehyksestä tulivat näkyvä kytkin vaaleissa teemoissa, isännän mukana vaihtuva ohjelmavalikko, teemaa seuraavat työkaluvihjeet ja nollasta alkava kaari kaksisuuntaisissa säätimissä.

CMake hakee myös [UI-kirjaston](https://github.com/s2000591/kirjasto/blob/main/docs/PluginUI.md) lukitun version. Paikallinen kokeilu onnistuu lisäämällä konfigurointiin `-DFETCHCONTENT_SOURCE_DIR_KIRJASTO=C:/dev/kirjasto`. Pelkkä renderöijä toimii edelleen ilman JUCEa ja käyttöliittymää (`-DBUILD_PLUGIN=OFF`).
