# Sunset Run audio

The original soundtrack and effects are included under the [MIT licence](../LICENSE). The eight-bar score in [audio.h](../src/audio.h) combines a triangle-wave melody, bass and harmony with a pitch-swept kick and noise percussion. The [sound effects](../assets/audio) were created for Sunset Run with OpenAI Sound, then trimmed, filtered and mixed for the game.

## Settings

Moving between rows plays a short pluck. Switching tabs plays a double chime and changing a value plays a lower tone. Keyboard and mouse input use the same cues. The music switch and volume control affect only the soundtrack.

## On the road

The engine idles during the countdown. Its pitch depends on the selected car and rises as the car accelerates. Tyre noise grows with speed and steering and sounds quieter inside the cockpit.

A passing car sounds louder in the next lane than two lanes away. The rush of air trails off after the car leaves the screen. On impact the engine and tyres fade out, and a second thud follows as the car lands on its side. The music dips for the crash and returns as the **Game Over** chime fades.

The game streams 16-bit mono audio at 22,050 Hz through the Mac OS Sound Manager. All samples are embedded in the application.
