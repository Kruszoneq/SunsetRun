# Sunset Run

## Repository language

Use English for all repository content and documentation, including code comments, commit titles and descriptions, pull requests, release notes and screenshots. Preserve the game's English and Polish localisation, with the original MIT licence text in English only.

Keep README.md focused on gameplay, downloads, controls and settings. Mention that the game was created to test an iMac G3. Keep build instructions, release procedures and testing notes in AGENTS.md. End the README with a **Licence** section linking only to LICENSE.

## Git workflow

- When the user requests a **commit**, automatically create a commit with a **title and description**, then immediately **push** the current branch. Do not wait for a separate push request or approval of the wording.
- Inspect the status and diff, stage only relevant changes and run appropriate checks. Summarise the change in the title and explain its purpose and scope in a separate paragraph.
- Push to the configured upstream. If there is no upstream and origin is the intended remote, use `git push -u origin HEAD`. Never force-push. If pushing fails, keep the local commit and report its ID and the reason.
- A commit request does not authorise tagging or publishing a release.

## Game and source layout

Sunset Run targets the iMac G3 with a PowerPC 750 running Mac OS 9.2.2. The car accelerates automatically. Players switch lanes to avoid traffic. A collision triggers the rollover, smoke and retry screen in `src/crash.h` and the best distance lasts for the session. Preserve both camera views and keyboard and mouse controls.

- `src/mac.c` handles startup, Toolbox events, QuickDraw and scaling the 480 × 320 framebuffer. F3 toggles the diagnostic FPS counter.
- `src/game.c` handles game states, movement, collisions and rendering. `src/cockpit.h` draws the cockpit, intro and licence screen. Compile mac.c as a single translation unit that includes game.c.
- Every playable car must have its own distinct interior, including the dashboard, instruments, centre console and steering wheel. Update `src/cockpit.h` and `src/dashboards.h` when adding a car. Verify that cockpit view matches the selected model and that the speed remains readable throughout a turn.
- `src/cars.h` renders the 3D vehicles and `src/garage.h` draws the car and map selectors. `src/maps.h` renders all seven maps. Bits 0, 4 and 5 of the final preferences byte store the map index, with bit 0 as the least significant bit. Bits 2 and 3 of the final preferences byte store the selected car.
- `src/language.h` handles settings and interface strings. Check bitmap text widths in both languages. Keep support for legacy 5-byte, 9-byte and 11-byte records alongside the current 12-byte preferences in `src/preferences.h`.
- `tools/build.py` adapts Clang assembly for CFM and packages the PEF executable in MacBinary II. Recheck relocations and imports after LLVM upgrades. `tools/finder_icon.py` generates Finder icons. Preserve the APPL type and SnR9 creator code.
- The build reads the copyright from line three of LICENSE. Never edit the generated `build/license.h`.

## Build and test

Run these commands from the repository root on macOS with Homebrew. Use Clang with PowerPC support. The tested toolchain includes LLVM and LLD 22.1.4, Python 3.14 and QEMU 11.0.2.

```sh
brew install llvm lld qemu
export PATH="$(brew --prefix llvm)/bin:$(brew --prefix lld)/bin:$PATH"
python3 -m venv .venv
. .venv/bin/activate
python3 -m pip install -r requirements.txt
make build
make test
```

Always name local and release binaries `Sunset-Run-vX.Y.bin` using the version in `VERSION`. For example, `make build` with version `1.1` produces `dist/Sunset-Run-v1.1.bin`. Keep Python assertions enabled. `make test` rebuilds the game and runs `tests/test.c` with AddressSanitizer and UndefinedBehaviorSanitizer, including 20,000 driving steps. Then `tests/verify.py` checks MacBinary resources and runs sixteen PowerPC scenarios in QEMU with simulated system services. Verify Finder launch, full-screen behaviour, sound playback and performance separately on the target Mac.

## README screenshots

Capture actual gameplay with English labels. The first verification scenario normally selects Polish to test preferences. To reproduce the English screenshots after building, use a temporary copy that selects English at tick 99 and stops after the first run. Use ImageMagick to convert the frames to PNG.

```sh
sed -e 's/99:(240,195)/99:(240,139)/' -e "/^play('')$/q" tests/verify.py > build/capture-en.py
python3 build/capture-en.py
magick build/screens/185.ppm -strip docs/cockpit.png
magick build/screens/270.ppm -strip docs/road.png
```

Inspect both images before committing. Keep the original bilingual verification scenarios intact.

## Releases

Maintain the version in VERSION using the format `1.0`. Keep build/, dist/, virtual environments and .bin files out of Git. Branch pushes and pull requests trigger builds and tests.

- Push a matching tag such as `v1.1` to publish the tested game through GitHub Actions.

### Release changelogs

After GitHub Actions publishes a release, edit and verify its description on GitHub. The workflow uses non-merge commit titles since the previous version tag as a first draft. Check them against the changes in the game and keep edits limited to the release body.

- Write the changelog in English for players. Include only features, changes and fixes they can see, hear or experience in the game.
- Review the latest published release notes before editing. Follow the format used in v1.1–v1.3. Start directly with the most significant gameplay change under a short, sentence-case Markdown heading such as `## Garage and cars` or `## Driving`. Group the remaining changes by topic, using only relevant headings such as `## Maps`, `## Sound` or `## Menus`.
- Leave a blank line after each heading. Use `- ` bullets with one or two short, complete sentences each. Combine commits describing the same change into one bullet. Include a concrete detail when it helps players picture the result.
- Use direct verbs such as “Added”, “Fixed”, “Updated” or “Removed”, or describe the new behaviour in the present tense. For fixes, name the symptom players experienced. Match in-game names and capitalisation. Use bold sparingly for exact on-screen text, buttons or keys such as **Play Again** or **Esc**.
- Omit README edits, screenshots, repository branding, version bumps, build and test changes, release automation and other maintenance. Leave out game overviews, installation instructions, general control guides and licence text.
