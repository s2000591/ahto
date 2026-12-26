# Ahto 0.1.1 – ahtojää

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
Ensiversiossa on JUCE-vakioeditori. Standalone tarvitsee MIDI-syötteen.

## Kuuntelutesti

Riippumaton renderöijä soittaa yhtä sointua 38 sekuntia ja jättää 7 sekuntia hännälle.
Valinnaiset kuusi arvoa välillä 0–1 ovat säätimien järjestyksessä.
Esimerkki Bashissa tai Windowsin cmd:ssä valmiilla render-ohjelmalla.

    g++ -O3 -std=c++20 render.cpp -o render
    ./render | ffmpeg -f f32le -ar 48000 -ac 2 -i - -b:a 320k demo.mp3
