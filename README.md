# dvd.shift 02 | Multi FX | 0.2.0 | Windows x64

[Windows VST3 herunterladen (ZIP)](https://raw.githubusercontent.com/therubyc/dvd.shift/main/downloads/dvd.shift-0.2.0-Win64.zip) | [44 Sekunden Demo (MP3)](https://raw.githubusercontent.com/therubyc/dvd.shift/main/downloads/dvd.shift-02-demo.mp3)

20 Algorithmen mit je drei Presets. Im ZIP findest du auch die komplette Demo aller 60 Presets.

ZIP entpacken und dvd.shift02.vst3 nach C:\Program Files\Common Files\VST3 kopieren. In Live neu scannen und dvd.shift 02 auf eine Stereospur ziehen. Eigene ID, damit Sessions mit v0.1 unverändert bleiben.

## Spielen

Klick auf BROWSE oder den Presetnamen öffnet die 20 Algorithmen mit je drei Sounds. PREV/NEXT blättern. Regler vertikal ziehen. Doppelklick stellt den Presetwert wieder her. Die vier Makros wechseln ihre Funktion. Die Automation in Live (Macro A bis D) ist relativ zum Preset. 50 % entspricht dem gespeicherten Ausgangswert. Änderungen bleiben beim Wechsel relativ erhalten. RESET MACROS stellt auch Mix und Advanced zurück. Bei Vibrato, Reverse und Pan für die reine Wirkung Mix ganz aufdrehen. Beim Flanger und Phaser mit etwa 50 % starten.

Advanced bietet vier Routingvarianten (Stereo, Mono-Eingang, Mid/Side, vertauschte Ausgänge), Klangbalance, Stereobreite und bipolare Modulation des zweiten Makros durch die Eingangshüllkurve. Env > B bei 50 ist neutral. Die Grafiken zeigen schematische Formen, keine Messwerte.

Resonator: Steel String wählen. Kurze Hats oder Klicks einspeisen. MIDI-Spur mit Ausgang zum Effekt routen, sofern der Host das unterstützt. Die letzte Note bleibt als Grundton aktiv, ab Werk MIDI 48. Tune 50 entspricht der gespielten Note, Structure spreizt die Resonanzen. Es wird Audio zur Anregung benötigt.

## Grenzen

Experimenteller Stereo-Effekt für 32-Bit-Float-Busse. Kein Limiter. Mit reduziertem Pegel beginnen. Beim Programmwechsel werden die Effektfahnen abgebrochen. Schnelle Parameterwechsel können hörbar sein. Parameterautomation pro Block. MIDI-Note-on samplegenau. Keine freie Patchmatrix, kein Through-Zero-Modus. Kein Live-Test.

## Full-Bank.mp3

Zuerst vier Sekunden trocken, dann je vier Sekunden pro Programm mit 64 % Mix. Die Zeiten geben den Start der Gruppe an.

0:04  MicroPitch (Detune Offset Drift Width) — Twin Glass / Air Pair / Unsteady

0:16  Double (Left Right Drift Rate) — Double Take / Slap Back / Loose Reel

0:28  Ensemble (Voices Depth Rate Spread) — Silk 96 / String Pool / Sea Legs

0:40  Phaser (Center Depth Rate Return) — Slow Phase / Liquid Stone / Needle

0:52  Flanger (Delay Depth Rate Return) — Tin Foil / Jet Stream / Wire

1:04  Vibrato (Speed Depth Flutter Wear) — Tape Garden / Bent Motor / Heat Haze

1:16  Pan (Rate Depth Shape Offset) — Pendulum / Hard Cut / Left Bank

1:28  Tremolo (Rate Depth Shape React) — Breathing / Pulse Gate / Dynamic AM

1:40  Split Trem (Rate Depth Split Stereo) — Brown Velvet / Band Flip / Slow Fade

1:52  Harmony (Voice A Voice B Delay Return) — Fifth Sky / Minor Ghost / Sub Shadow

2:04  Pitch Echo (Interval Time Cross Return) — Pacific Stair / Falling Keys / Archive Bloom

2:16  Reverse (Window Pitch Scatter Return) — Crystal Rain / Back Room / Night Train

2:28  Resonator (Tune Structure Damping Decay) — Steel String / Glass Bottle / Copper Pipe

2:40  Six Combs (Size Spread Sweep Decay) — Aluminium / Robot Choir / Deep Hull

2:52  Rotor (Speed Doppler Level Balance) — Rotary Air / Fast Cabinet / Slow Boat

3:04  Reflections (Size Scatter Tone Spread) — Tiny Chamber / Empty Office / Back Wall

3:16  Diffusion (Size Density Damping Decay) — Soft Tiles / Long Tunnel / Muted Room

3:28  Ring Mod (Carrier Stereo Depth Return) — Sidebands / Broken Bell / Beat Radio

3:40  Clock (Clock Bits Jitter Filter) — Old Memory / Data Leak / Dust

3:52  Pitch Room (Detune Size Return React) — Velvet Room / Wide Halo / Ghost Routine

## Build

MinGW-w64 UCRT64, VST3 SDK headers (pluginterfaces). LICENSE.txt applies to the SDK.
    
    g++ -std=c++17 -O3 -static -I "PATH_TO_VST3_SDK" -shared vst.cpp -lgdi32 -luser32 -o dvd.shift02.vst3
    g++ -std=c++17 -O2 -static -I "PATH_TO_VST3_SDK" test.cpp -o test.exe
    g++ -std=c++17 -O3 -static check.cpp -o check.exe

test.exe loads the local plugin, attaches its window and renders demo.raw (48 kHz stereo f32le). check.exe exercises macro extremes and resonator tuning in the DSP core.
