# ![Sunset Run](docs/logo.svg)

Sunset Run is a three-lane arcade driving game for Mac OS 9.2.2. It was created to test an iMac G3. Your car accelerates automatically. Watch the traffic ahead and switch lanes to see how far you can drive before you crash.

| Summer · Chase camera | Winter · Cockpit view |
| :---: | :---: |
| ![A black station wagon overtakes a yellow car on a palm-lined road at sunset](docs/road.png) | ![Snow falls beyond the windscreen as the dashboard shows 75 km/h](docs/cockpit.png) |

## Installation

1. Download the latest version from [Releases](https://github.com/Kruszoneq/SunsetRun/releases/latest).
2. Copy the `.bin` file to your PowerPC Mac.
3. Unpack it with StuffIt Expander. **Sunset Run** is ready to play.

## Gameplay

### Garage and cockpit view

Press **G** or click **Garage** to see a rotating preview of each car. Click the arrows or press **←** and **→** to browse. Click **Select** or press **Return** or **Space** to save your choice. Press **Esc** to go back without changing cars.

![Noctra LX, Mirlo 3, Solvia 5 and Auren GT in the garage](docs/garage.png)

Press **C** in the main menu or during a run to switch between the chase camera and cockpit view. Each car has its own instruments, centre console and steering wheel.

| Noctra LX · Station wagon | Mirlo 3 · Three-door hatchback |
| :---: | :---: |
| ![Noctra LX dashboard with black dials and an amber radio display](docs/noctra.png) | ![Mirlo 3 dashboard with white dials and a silver centre console](docs/mirlo.png) |
| **Solvia 5 · Five-door hatchback** | **Auren GT · Sedan** |
| ![Solvia 5 dashboard with red trim and a large radio screen](docs/solvia.png) | ![Auren GT dashboard with wood trim, an analogue clock and a GT steering wheel](docs/auren.png) |

### Maps and driving

Press **M** or click **Maps** to preview Summer, Winter, Desert, Autumn, City, Highway or Forest. Browse and select a map using the same controls as in the garage.

Press **Space** or **Return** to start the three-second countdown. When **GO** appears, your car takes off.

Use **←** and **→** or **A** and **D** to move one lane at a time. Look ahead as you pick up speed. Two cars can block adjacent lanes, leaving just one way through.

If you hit another car, your car rolls over and the run ends. Click **Play Again** or press **Space** or **Return** to try again. Your best distance lasts until you quit the game.

| Rollover | Distance and retry |
| :---: | :---: |
| ![The station wagon tips onto its side after a collision in the left lane](docs/rollover.png) | ![The Game Over screen shows a 49-metre run and the Play Again button](docs/game-over.png) |

## Controls

| Key | Action |
| --- | --- |
| ← / → or A / D | Move one lane left or right |
| ← / → | Browse cars in Garage or routes in Maps |
| Space or Return | Start, pause, resume, retry or confirm a car or map selection |
| P | Pause or resume |
| C | Switch between the chase camera and cockpit in the menu or during a run |
| G | Open or close the garage from the main menu |
| M | Open or close Maps from the main menu |
| S | Open or close Settings |
| L | Open the licence during the intro or from the main menu |
| F3 | Show or hide the frame rate |
| Esc | End a run with confirmation, go back from a panel or open the quit prompt from the main menu |
| Q | Open the quit prompt while the music keeps playing |

**End a run.** Press **Esc** while driving or paused. Choose **End Run** to return to the menu without saving that distance. Your previous best stays intact.

**Quit the game.** Press **Q** and choose **Quit** to exit to the Finder. In either prompt, **Return** confirms and **Esc** cancels. You can also click either button.

## Settings

Click **Settings** in the main menu or press **S**. Click a tab or press **Tab** to cycle through them. Use **↑** and **↓** to move the gold outline. Choose **Back** or press **Esc** to leave.

| Graphics | Sound |
| :---: | :---: |
| ![Graphics settings with a 640 × 400 window selected and snowfall enabled](docs/graphics.png) | ![Sound settings with music enabled and volume set to eight out of ten](docs/sound.png) |

- **Language** — Click English or Polish, or highlight a language and press **Space**. The filled square marks the saved choice.
- **Graphics** — Use **←** and **→** to choose a window size. The last option fills the screen while preserving the game's proportions. Click **Apply** or press **Return** to save the resolution. Toggle **Snowfall** with a click or **Space** to turn falling snow on or off in Winter.
- **Sound** — Click **Music** or press **Space** to toggle the [original soundtrack](docs/audio.md). Adjust the music **Volume** from 0 to 10 with **←** and **→**. The soft chimes in Settings, countdown, driving sounds, crashes and **Game Over** cue remain audible with music off.

Sunset Run shuffles six tracks at launch. Every ten minutes, the music fades into the next track. It keeps playing when you pause, open a menu or retry a run.

The game remembers your car, map, language, resolution, snowfall and music settings between sessions.

## Tested hardware

Sunset Run was tested on a 400 MHz iMac G3 running Mac OS 9.2.2 with 64 MB of RAM and an ATI Rage 128 Pro graphics card with 8 MB of video memory.

## Licence

[MIT Licence](LICENSE)
