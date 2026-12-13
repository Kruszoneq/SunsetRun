# Sunset Run audio

The music and effects were created for Sunset Run and are included under the [MIT licence](../LICENSE). The complete score and synthesizer are in [audio.h](../src/audio.h). They use no external recordings, samples, MIDI files or sound libraries.

The eight-bar loop combines a triangle-wave melody, bass and harmony with a pitch-swept kick and noise percussion. The engine follows the speedometer. Traffic position controls the pitch and intensity of each passing sound. A collision triggers three decaying impacts over a fading scrape.

The game generates the mix during play and streams it to the Mac OS Sound Manager as 22,050 Hz mono audio.
