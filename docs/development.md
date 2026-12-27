# Development

Build, run, test and release. How the parts fit together: [Architecture](architecture.md). Rules: [AGENTS.md](../AGENTS.md).

## What you need

- A Mac with Apple Silicon, macOS 15 or newer, Apple's Command Line Tools and [Homebrew](https://brew.sh).
- Your own disc image of a supported version ([game notes](games/hp6.md#supported-discs)).

## Build and run

From the root of the repository. Disc files go to the ignored folder `game/<id>/`.

```sh
brew install cmake ninja                                     # for SDL3, which the build makes into build/deps
/usr/bin/python3 -IB mac/copy_disc.py --game hp6 <disc image> game/hp6
tools/build.sh hp6                                     # translate and build, as the installer does; TRANSLATE=1: translate again
tools/play.sh hp6                                      # play this build, with a player folder of its own
```

## Tests

```sh
tools/build_deps.sh --sdl3-only build/deps                   # SDL3, needed by the next line
tests/host_test.py build/host-test                           # the window, the settings menu and a pad without a game
games/hp6/tests/test.sh                                      # the picture step and the shader reader
installer/test.sh
/usr/bin/python3 -IB -m unittest discover -s tests -p 'test_*.py'
```

`tests/cpu_test.sh`, `gpu_test.sh`, `shader_test.sh`, `kernel_test.sh`, `audio_test.sh` and `recompiler_test.sh` test one part each.

## Diagnostics

| Variable | What it does |
|---|---|
| `HP6_NO_UI=1` | the installer without a window |
| `HP6_IMPORT_ISO`, `HP6_INSTALL_DIR`, `HP6_DATA_DIR` | its disc image, app folder, data folder |
| `HP6_ACTION` | `install`, `rebuild` or `remove` |
| `HP6_DELETE_SAVES=1` | `remove` also deletes saves and settings |
| `HP6_STOP_AFTER=<step>` | stop after an install step |
| `HP6_OVERLAY_SCRIPT="<seconds>:<action>,..."` | drive the settings menu |
| `HP6_OVERLAY_SHOT=<prefix>` | save pictures of it |
| `HP6_PLAYER_DIR=<folder>` | saves, settings, cache and logs go there |
| `X360_GAME_DIR`, `X360_IMAGE_DIR` | the disc's files; the program's data (`tools/play.sh` sets both) |
| `X360_LOG_STDERR=1` | the log also goes to the terminal |
| `X360_NO_DIALOG=1` | no message windows |
| `X360_PAD="3:START,5-9/0.5:A,12~40:RT"` | a controller that plays by a script; `X360_PAD_FILE` reads it from a file |
| `X360_GPU_DUMP=N` | saves every Nth picture into `X360_DUMP_DIR` |
| `X360_GPU_TRACE=N-M` | one log line for each draw of these frames |
| `X360_GPU_CAPTURE=N` | writes frame N for `tests/gpu_play`. It holds game data: never publish it |
| `X360_GPU_STATS=N` | logs every N frames where the time went |
| `X360_GPU_TILES=1` | draws each tile on its own, as the console did |
| `X360_PICTURE_LOG=1` | when each picture reached the screen |
| `X360_NOAUDIO=1` | no sound |
| `X360_NO_PREPARE=1` | compile graphics when they come up |

With a throwaway `HOME` the installer refuses `/Applications`: set `HP6_INSTALL_DIR` too.

## Make the installer

```sh
tools/make_dmg.sh <disc image> build/release/hp6   # into build/dmg/; checks that no game code is inside
```

It needs a clean checkout and a build made by `tools/build.sh`.

## Release

1. Change `VERSION`, `installer/installer.json` and `CHANGELOG.md`.
2. `python3 tools/kit_check.py .` and `tools/publish_check.sh`.
3. In the porting kit: `/usr/bin/python3 -IB tools/docs_check.py --release <this repo>`.
4. Make the installer, install from it with a throwaway `HOME` and `HP6_INSTALL_DIR`, play.
5. Push, tag and release only after explicit approval.

The full list: the porting kit's [release-and-installer.md](https://github.com/sanyokkua/porting-kit/blob/main/docs/release-and-installer.md).
