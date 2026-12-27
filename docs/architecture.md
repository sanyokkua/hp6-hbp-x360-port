# Architecture

How the port works. Building it: [Development](development.md). Facts about one game: [game notes](games/hp6.md).

## In short

The game's program was written for the Xbox 360's PowerPC processor. The installer translates it once into C++, one function for each function of
the game, and compiles that for the Mac. The result is a normal Mac app. The runtime answers what the program asks of the console: threads, files,
time, controllers, sound. The game still writes the command lists of the console's graphics chip. The runtime reads them and draws with Metal. Three hooks
written by hand change what this game needs changed. The game's logic is not touched.

## From your disc to the app

Once, when the player installs:

```mermaid
flowchart LR
    ISO["disc image<br/>(Xbox 360)"] -->|"check every file, copy"| GAME["the disc's files"]
    GAME -->|"default.xex"| FIND["find the functions<br/>(analyse.py)"]
    FIND --> RC["translator<br/>(XenonRecomp)"]
    RC --> SRC["the program as C++"]
    SRC --> CLANG["clang<br/>(Command Line Tools)"]
    KIT["from the installer: runtime,<br/>settings menu, libraries"] --> CLANG
    CLANG --> APP["the app"]
    GAME -->|"title picture"| APP
    APP -->|"--prepare"| CACHE["prepared graphics"]
```

## While you play

```mermaid
flowchart TB
    INPUT["controller, keyboard"] --> MENU["settings menu"]
    INPUT --> CODE["the game's threads:<br/>translated code and the hooks"]
    CODE --> SYS["kernel: files, threads, time"]
    CODE -->|"command lists"| GPU["gpu commands thread"]
    GPU --> METAL["Metal"]
    METAL --> PICTURE["picture thread"]
    MENU --> PICTURE
    PICTURE --> SCREEN["screen"]
    CODE -->|"XMA, mixed sound"| SND["SDL3 sound device"]
```

| Thread | Runs |
|---|---|
| main | the window and its events (SDL3) |
| the game's own | translated code; each thread of the game is one thread of the Mac |
| `gpu commands` | reads the command lists and makes Metal work of them |
| `gpu pipelines`, `gpu prepare` | compile what the graphics need, before the game starts |
| `picture` | shows the finished picture with the settings menu over it |
| `console clock` | the console's time |

## Parts

| Part | Where | What it does |
|---|---|---|
| Translator | `tools/recomp/` | finds the functions and turns them into C++ |
| Processor and memory | `engine/x360/cpu/` | the console's memory at fixed places, its vector instructions |
| System | `engine/x360/kernel/` | threads, waiting, files, time, profiles and saves |
| Graphics | `engine/x360/gpu/` | command lists, shaders to Metal, tiles, the picture |
| Sound | `engine/x360/audio/` | decodes XMA and plays what the game mixed |
| Window, input, rows of the menu | `engine/x360/host/` | the Mac side |
| Settings menu | `overlay/`, `games/hp6/game.cpp` | the menu; this game's rows and controls |
| This game | `games/hp6/hooks.cpp`, `picture_step.h` | the three hooks |
| This game's graphics | `games/hp6/shaders.cpp`, `package.cpp` | reads the disc's shaders and prepares them |
| Installer | `installer/`, `mac/` | checks, copies, builds, removes |

The files listed in `kit.lock` are the porting kit's and are the same in every port.

## Different from the console

- The scene is drawn once and whole. The console drew it in two parts, because its fast graphics memory was too small.
- Resolution Scale draws it with more pixels.
- Frame Rate can halve the time between two pictures. The world keeps its 25 steps a second.
- The program has no network functions, so there is nothing online to replace.
