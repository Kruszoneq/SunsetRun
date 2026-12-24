# Sunset Run audio

The soundtrack and effects are included under the [MIT licence](../LICENSE). The five [recorded tracks](../assets/music) and the [sound effects](../assets/audio) were created for Sunset Run with OpenAI Sound, then edited and mixed for the game.

## Music

The game starts with a random track and plays all six before shuffling again. The same track never plays twice in a row. Every ten minutes a four-second crossfade brings in the next track. Music continues when you pause, open a menu, start another run or switch applications.

| Track | Sound |
| --- | --- |
| Sunset Run | The original [eight-bar theme](../src/audio.h) with triangle waves and electronic percussion |
| Afterglow Boulevard | Warm synth chords and a bright bell melody |
| Blue Hour | Shimmering arpeggios over a steady bass pulse |
| Heatwave Rally | Electric guitar and drums |
| Skyline Express | House piano and a synth brass hook |
| Switchback | Syncopated bass, muted guitar and electric piano |

All six tracks share a 120 BPM pulse. Each recording loops over 64 bars (2 minutes and 8 seconds). The [player](../src/music.h) decodes the compressed audio as it plays, so the full soundtrack fits in the application's memory partition.

## Settings

Moving between rows plays a short pluck. Switching tabs plays a double chime and changing a value plays a lower tone. Keyboard and mouse input use the same cues. The music switch and volume control affect only the soundtrack.

## On the road

The engine idles during the countdown. Its pitch depends on the selected car and rises as the car accelerates. Tyre noise grows with speed and steering and sounds quieter inside the cockpit.

A passing car sounds louder in the next lane than two lanes away. The rush of air trails off after the car leaves the screen. On impact the engine and tyres fade out, and a second thud follows as the car lands on its side. The music dips for the crash and returns as the **Game Over** chime fades.

The game streams 16-bit mono audio at 22,050 Hz through the Mac OS Sound Manager. All samples are embedded in the application.
