<p align="center"><img src="docs/screenshots/hp6/logo.webp" alt="Harry Potter and the Half-Blood Prince title screen" width="640"></p>

# Harry Potter and the Half-Blood Prince for Mac

*Harry Potter and the Half-Blood Prince* (Xbox 360, 2009) as a native app for Apple Silicon Macs.

**[Download](https://github.com/sanyokkua/hp6-hbp-x360-port/releases/latest)** · [Install](#install) · [Controls and settings](#controls-and-settings) · [Player guide](docs/player-guide.md) · [Problems?](docs/troubleshooting.md)

More games ported to the Mac are on this site: **[Mac Game Ports](https://sanyokkua.github.io/porting-kit/)**

> [!IMPORTANT]
> This is an unofficial fan project, made in free time. No game files are included: you need your own copy of the game.

| | |
|---|---|
| Game | Harry Potter and the Half-Blood Prince |
| Developer, publisher | EA Bright Light; Electronic Arts |
| Year, genre | 2009, action-adventure |
| Ported from | Xbox 360, USA disc |
| Runs on | Macs with Apple Silicon (M1 or newer), macOS 15 or newer |
| Status | **Partly tested**, version 0.2.0: played from the start into Hogwarts; the later chapters are not tested |

## About

Harry Potter and the Half-Blood Prince is an adventure game at Hogwarts. You explore the castle, brew potions, fight duels and
play Quidditch as Seeker. Two players can duel each other on one screen.

This port turns the original Xbox 360 program into a Mac program. It is not an emulator. An installer on your Mac builds the game
from your own disc image.

What is added:

- 30 pictures a second, as on the Xbox 360, or 60 in levels and menus at the same game speed;
- up to 5 times the original resolution;
- anti-aliasing, sharpening and clearer textures;
- picture looks, brightness, contrast, gamma, color;
- a settings menu over the game;
- any controller macOS supports, or the keyboard.

The project is worked on when there is free time, so answers and fixes can take a while.

## Screenshots

| | |
|---|---|
| ![The main menu on a desk in the headmaster's study, with Continue, Clubs and Two-Player Dueling](docs/screenshots/hp6/01-menu-main.webp) | ![Harry flies on a broom through a green star over wheat fields at sunset](docs/screenshots/hp6/02-gameplay-flying-lesson.webp) |
| Main menu | The flying lesson |
| ![Harry casts a spell at another pupil on a blue dueling table in a hall](docs/screenshots/hp6/03-gameplay-duel.webp) | ![A cauldron, bottles and ingredients on a table while a potion is brewed](docs/screenshots/hp6/04-gameplay-potion.webp) |
| A duel | Brewing a potion |
| ![Harry in a red Quidditch robe flies towards a red star above green hills](docs/screenshots/hp6/05-gameplay-quidditch.webp) | ![The settings menu over the game, open at Graphics](docs/screenshots/hp6/06-settings-graphics.webp) |
| Quidditch practice | Settings menu |

**The macOS security warning.** It comes once, when you open the installer ([what to do](docs/troubleshooting.md#macos-blocks-the-installer)). The picture is an example: your installer has another name.

<img src="docs/screenshots/macos/2-open-anyway.webp" width="260" alt="macOS asks whether to open the installer, with the buttons Open Anyway and Done">

**Resolution Scale** (middle of the picture):

| 1x (original) | 2x | 4x |
|---|---|---|
| ![Harry in front of tall reeds, drawn at 1x](docs/screenshots/hp6/compare-scale-1x.webp) | ![The same place at 2x](docs/screenshots/hp6/compare-scale-2x.webp) | ![The same place at 4x, with finer reeds and thin glasses](docs/screenshots/hp6/compare-scale-4x.webp) |

## Install

**You need:**

- a Mac with Apple Silicon and macOS 15 or newer;
- your own disc image (ISO) of the **USA** Xbox 360 version (English, French, Spanish). Other versions do not work;
- 5 GB of free disk space;
- Apple's free Command Line Tools. The installer tells you if they are missing and how to get them.

**Steps:**

1. Download [`Harry-Potter-and-the-Half-Blood-Prince.dmg`](https://github.com/sanyokkua/hp6-hbp-x360-port/releases/latest/download/Harry-Potter-and-the-Half-Blood-Prince.dmg) and open it. News and checksum: [Releases](https://github.com/sanyokkua/hp6-hbp-x360-port/releases/latest).
2. Open the installer in the window that appears. macOS blocks it the first time, because the app is not checked by Apple. Close the message, open **System Settings > Privacy & Security**, scroll down and click **Open Anyway** ([steps with pictures](docs/troubleshooting.md#macos-blocks-the-installer)).
3. Drop your disc image on the window. Click **Continue**.
4. Check the folders, click **Install** and wait. It takes 4 to 6 minutes on an M1 Pro; a busy Mac takes longer.
5. Play. **Harry Potter and the Half-Blood Prince** is in your Applications folder.

**First start:** quick, because the installer has prepared the graphics (shaders). After an update of macOS the game prepares them again before its menu, once: about 2 minutes on an M1 Pro, longer on a busy Mac.

To update, download the new installer, open it and choose **Rebuild**. From version 0.1, run the new installer with your disc image instead. To remove the game, choose **Remove**. Your saves are kept unless you choose to delete them. More: [Player guide](docs/player-guide.md#update-and-remove).

## Controls and settings

| Action | Controller (Xbox / PlayStation) | Keyboard |
|---|---|---|
| Walk, fly | Left stick | A, D, arrow keys |
| Wand and spells | Right stick | O, L, K, ; |
| Use, pick up, choose / back | **A** (Cross) / **B** (Circle) | Space / Backspace |
| Talk / wand out or away | **X** (Square) / **Y** (Triangle) | Left Shift / Left Ctrl |
| Run | **LT** (L2) | S |
| Dodge left, right in a duel | **LT**, **RT** (L2, R2) | S, W |
| Map / pause | **Back** (Share) / **Start** (Options) | Escape / Return |
| Previous / next | **LB** (L1) / **RB** (R1) | Q / E |
| **Open the settings menu** | **Back + Start** (Share + Options) | **F1** or **Cmd+,** |

On a MacBook, press **fn+F1**.

The settings menu opens over the game, and most changes work at once. Each setting has a short explanation.

| Section | What you can change |
|---|---|
| Graphics | full screen, resolution, anti-aliasing, texture filtering, sharpening, colors, frame rate, FPS numbers |
| Sound | volume, mute, silence while another app is in front |
| Controls | vibration, dead zones, keyboard, your own keys, a controller test |
| Other | open the folders with game files, saves and logs; reset all settings |

All settings, saves and folders are described in the [Player guide](docs/player-guide.md).

## Known issues

- The settings menu does not pause the game. Pause it first.
- After a macOS update the game prepares its graphics again: wait about 2 minutes, once.
- If the game is slow, lower **Resolution Scale**.
- The story after the first scene at Hogwarts is not tested. Quidditch practice, a duel and a potion work.

Full list and solutions: [Troubleshooting](docs/troubleshooting.md).

## Build the installer yourself

You need the items from [Install](#install), plus [Homebrew](https://brew.sh).

```sh
git clone https://github.com/sanyokkua/hp6-hbp-x360-port.git
cd hp6-hbp-x360-port
brew install cmake ninja
/usr/bin/python3 -IB mac/copy_disc.py --game hp6 <your disc image> game/hp6
tools/build.sh hp6
tools/make_dmg.sh <your disc image> build/release/hp6
```

The last command writes the installer (`.dmg`) into `build/dmg/`. Each step, tests and debugging: [Development](docs/development.md).

## What is in this repository

| Folder | What is inside |
|---|---|
| `games/hp6/` | code and settings made for this game |
| `engine/` | the replacement for the Xbox 360: system, graphics, sound, controllers |
| `overlay/` | the settings menu |
| `installer/`, `mac/` | the installer and the steps it runs on your Mac |
| `tools/`, `tests/` | build tools and checks |
| `third_party/` | the sound decoder |
| `docs/` | documentation |

| Document | For |
|---|---|
| [Player guide](docs/player-guide.md) | all controls and settings, saves, folders, update, remove |
| [Troubleshooting](docs/troubleshooting.md) | known issues, solutions, how to report a problem |
| [Architecture](docs/architecture.md) | how the port works |
| [Development](docs/development.md) | build, run, test, release |
| [Game notes](docs/games/hp6.md) | supported disc and checksums, facts about the game, fixes |
| [All documents](docs/README.md) | the full list, with the notes about each game |
| [Changelog](CHANGELOG.md) | what changed in each version |

This port is made with the [porting kit](https://github.com/sanyokkua/porting-kit), shared by all ports in this series.

## Credits

| Project | Author | Used for | License |
|---|---|---|---|
| [XenonRecomp](https://github.com/hedge-dev/XenonRecomp) | hedge-dev and contributors | translating the Xbox 360 program | MIT (its disassembler GPL-2.0-or-later) |
| [Xenia](https://github.com/xenia-canary/xenia-canary) | Ben Vanik and contributors | reading the Xbox 360 program | BSD-3-Clause |
| [simde](https://github.com/simd-everywhere/simde) | simde contributors | vector instructions of the translated program | MIT |
| [FFmpeg](https://ffmpeg.org) | FFmpeg team | decoding the game's sound | LGPL-2.1-or-later |
| [SDL3](https://github.com/libsdl-org/SDL) | SDL team | window, sound, controllers | Zlib |
| [Dear ImGui](https://github.com/ocornut/imgui) | Omar Cornut | drawing the settings menu | MIT |
| [Roboto](https://fonts.google.com/specimen/Roboto) | Google | font of the settings menu | Apache-2.0 |

Full list with license texts: [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## License

The project is under the [MIT license](LICENSE). The translator, a build tool of its own, holds one GPL part and one LGPL part. Details: [NOTICE](NOTICE). The license covers this project's code only, not the game.

## Legal notice

This project is not affiliated with or endorsed by the game's developers or publishers, or Microsoft. Harry Potter characters, names and related indicia are trademarks of Warner Bros. Entertainment Inc. EA is a trademark of Electronic Arts Inc. Xbox 360 is a trademark of Microsoft. All other trademarks belong to their owners.

This repository and its downloads contain no game code and no game files. You need your own legally obtained copy of the game. Please do not ask for game files.
