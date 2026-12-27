# Game notes: Harry Potter and the Half-Blood Prince (Xbox 360)

Facts about this game for developers and AI agents. Causes and evidence: [PORTING-hp6.md](../PORTING-hp6.md).

## The game

| | |
|---|---|
| Developer, publisher | EA Bright Light; Electronic Arts ([source](https://en.wikipedia.org/wiki/Harry_Potter_and_the_Half-Blood_Prince_(video_game))) |
| Year, genre | 2009, action-adventure ([source](https://en.wikipedia.org/wiki/Harry_Potter_and_the_Half-Blood_Prince_(video_game))) |
| Engine | EA UK's own, as in Order of the Phoenix (porting kit: `docs/engines/ea-uk-x360-hp5-hp6.md`) |
| Original picture and speed | 30 pictures a second in levels, 60 in films; the world makes 25 steps a second. The game hands over a picture of 1280x736 and does not call the function that sets the display's size (VdInitializeScalerCommandBuffer) in the scenes tried; the settings menu counts it as 1280x720 |
| Films, sound, network | EA VP6, decoded by the game's own code; XMA through the system's `XMA...` functions, not the decoder's registers, mixed by XAudio; no network function is imported |
| Files on the disc | 140 files, 3.05 GB: the program `default.xex`, `data.big` and `data2.big` (levels, models, shaders), `movies.big` (EA VP6 films), `music.big`, `saves/` (135 chapter checkpoints, `.auto`, 14,056 bytes each) |

The `.big` files are EA BIGF archives. Packages inside them (`.rpk`) can be packed with RefPack.

## Supported discs

| Version | Works | Program | SHA-256 of the program |
|---|---|---|---|
| USA (English, French, Spanish) | yes | `default.xex`, title 454107FA, media 15BE2331, version 1 | `95adcb795a777baf92bf60eacc70ad2a101d5950da75d5b385aad1d776acd11a` |

How the installer recognises the disc: `installer/probe.py` reads `default.xex` and compares its title and SHA-256 with `games/hp6/game.json`.
Then every file is compared with its SHA-256 in `games/hp6/files.json`: while it is copied, and again before a rebuild.

## What is special in this game

- **Two clocks.** The main loop makes a world step every 40 ms and a picture when the picture clock says so, drawn between the last two world
  steps. The 60 setting changes only the picture clock, so walking, flying and spells keep their speed.
- **Films have their own rate.** They already run at 60 and the setting leaves them alone.
- **Tiles.** The scene is drawn in two tiles side by side, each 640 wide with 2 samples. Many draws name only one of them.
- **Shaders.** The name of each pixel shader tells which vertex shader goes with it. `games/hp6/shaders.cpp` uses this to prepare the
  graphics pipelines from the disc during the installation.
- **Checkpoints on the disc.** `saves/` is read by the game itself. It is not the player's saves.
- **The wand** is on the right stick.

## Traps

| What happens | Why | What to do |
|---|---|---|
| The game stops itself (it writes to address 0 at 82554178) | a world step had no picture | never make the picture step longer than 40 ms, so no rate below 25 |
| A film runs at the wrong rate | films named `OCC_...` leave the word 8299C970 at 2 and set only the picture step | decide by the picture step, not by the word |
| Things on the right half are missing | their draws name only the right tile | the kit's test `test_tile_masks` |
| Reading address 24 in Direct3D's EndTiling | the engine (824D45F0) ends a tiled pass whose beginning (in 824C7868, only with the pass's flag 0x400) it left out; seen after a long stop, and now and then around films and loads | the call is left out and logged |
| Only a diagonal half of the picture is cleared | Direct3D's clears and copies here are rectangle lists with the right angle at the second corner, not the first | find the right angle by the longest edge |

## Addresses and hooks

Valid only for the program above. How we know: read in the code, seen in a run, or concluded.

| What | Address | How we know |
|---|---|---|
| Image, entry, code | 82000000 to 82E40000, 823E9FC8, 821E0000 to 8276BC74 | read |
| Function table (`.pdata`); imports | 821B1000 to 821D5B90; 261: 73 of XAM, 188 of the kernel | read |
| Main loop, its scheduler (hooked) | 825697D0, 82553EB0 | seen in a run |
| Direct3D present interval (hooked) | 823AC3B8 | seen in a run |
| Direct3D BeginTiling, EndTiling (the second is hooked) | 823BF2A0, 823BF940 | seen in a run |
| Picture step, world step (48.16 fixed point, ms) | 82A92688, 82A92690 | read |
| Refreshes for each picture | 8299C970: 2 in levels, 1 in films | seen in a run |
| Clocks; refresh rate | 82A92698; 8283596C | read |
| Film start, film end | 82554D98, 825548A8 | read |
| Vertex shader table: 512 pairs of address and size | 8278D878, chosen by the code at 824C1CF8 | read |
| 461 pixel shaders with names | `shaders.rpk`, the last entry of `data2.big` | read |

## Fixes

| Problem | Cause | Fix | Log |
|---|---|---|---|
| Films with `OCC_` in their name would be slowed at 30 | the rate was judged by the wrong word | `games/hp6/picture_step.h`, test `games/hp6/tests/picture_step_test.cpp` | [section 3](../PORTING-hp6.md#3-places-where-the-game-needs-help-gameshp6hookscpp) |
| Reading address 24 after a long stop, a film or a load | the engine left out BeginTiling for a pass and still called EndTiling | left out in `games/hp6/hooks.cpp` | [section 3](../PORTING-hp6.md#3-places-where-the-game-needs-help-gameshp6hookscpp) |
