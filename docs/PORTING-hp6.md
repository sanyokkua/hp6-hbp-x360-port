# Harry Potter and the Half-Blood Prince: causes, fixes, evidence

What this game needed to run as a native Mac app. Every number is measured; what is only read in the program says so.
Status: version 0.2.0, 2026-12-27.

## Sources

| What | Where | Pin |
|---|---|---|
| Runtime, recompiler, settings menu, installer | the [porting kit](https://github.com/sanyokkua/porting-kit), `shared/xbox360` and `shared/common` | `kit.lock` |
| Disc | Xbox 360, USA (English, French, Spanish), title 454107FA, media 15BE2331, version 1 | `games/hp6/game.json` |

## 1. The disc

140 files, 3.05 GB. `data.big` and `data2.big` (levels, models, textures, shaders), `movies.big` (EA VP6 films), `music.big`, and `saves/` with 135
chapter checkpoints (`.auto`). The `.big` files are EA BIGF archives; packages inside (`.rpk`) may be packed with RefPack and hold a list of
named parts.

- `default.xex`: 8,728,576 bytes; image 82000000 to 82E40000, entry 823E9FC8, code 821E0000 to 8276BC74.
- 461 pixel shaders with their names are in the package `shaders.rpk` (last entry of `data2.big`); vertex shaders are in the program.

## 2. Recompile

Function finding (`tools/recomp/analyse.py`): 44,661 functions, 377 jump tables, none without a bound. Three facts worth knowing:

- 823CF77C reads a table of bytes through a 6 bit selector without a compare. The table has 12 real entries; 38 targets are given, all inside the function.
- 82524DD8 is a trap word (000000CC) followed by a return, reached only through a pointer.
- The C library's `memset` (823FEFB0) returns in its middle with `bdzlr`; a function must not end there.

Every kernel and system function that the program imports exists in the runtime.

## 3. Places where the game needs help (`games/hp6/hooks.cpp`)

**30 or 60 pictures a second.** The main loop (82553EB0) makes a world step every 40 ms (25 a second) and a picture when its own picture clock says so,
drawn between the last two world steps. In levels a picture stays for two refreshes: word 8299C970 is 2, the picture step at 82A92688 is 33.3 ms, and
Direct3D's present interval (823AC3B8) is 2. "60" makes the interval 1 and halves the step; nothing else changes, so the world and the game's time stay
the same. Films already use 16.7 ms and are left alone. Films named `OCC_...` keep "two refreshes" and set only the step, so the step itself decides
what is halved, not the word (`picture_step.h`, `tests/picture_step_test.cpp`). The step must not exceed the world step: the game stops itself (a write to address 0
at 82554178) when a world step has no picture. So there can be no rate below 25.

**The end of a tiled pass that was not begun.** After a long stop, and now and then around a film or a load, the engine (824D45F0) can call Direct3D's EndTiling (823BF940) for a pass whose BeginTiling (823BF2A0, called
in 824C7868 only with the pass's flag 0x400) it left out. EndTiling clears the device's surface (+12724) but not its number of tiles (+12748), so the device then has tiles but no
surface, and Direct3D reads address 24. Nothing was tiled, so nothing is lost: the call is left out and logged. It is in the log of 3 of 13 runs, up to 3 times. Why the flag differs is not known.

**Chapters, for tests only.** `X360_TEST_CHAPTER=Hogwarts` (BurrowXmas, TheCave) loads this chapter in place of every other one: 826750C8 loads a chapter in
steps, its record holds the name at 36 and the step at 608. Only the place changes, not how far the story is. With a save from the Burrow and `Hogwarts`, the loading screen did not end within 100 s: the switch does not help there.

**Clubs, for tests only.** `X360_TEST_CLUBS=1` opens all six clubs of the main menu, which otherwise open with the story: the page (8258A8F8) asks whether a
mission is done, the top bit of word 8 in its entry (table 827A4728, 56 bytes each, count 82A86210). The game may save this: use a player folder of its own.

**Graphics prepared ahead** (`shaders.cpp`, `shader_names.h`, `package.cpp`). Each pixel shader has a name that says what it does, and the name leads to its
vertex shader in the program's table (8278D878). The ways to blend are the engine's own table (824BDF28). The scene has 2 samples a pixel, and 1 from
3x on without anti-aliasing. World materials without a light map also go with the
vertex shader for moving things, and all model passes also exist in the two ways the engine fades them. 921 pairs, 15,243 pipelines; they cover
1,079 of the 1,080 seen. The other, 20e949fa94dd13ea with fcecb3ee4854e09f, was met once in the Clubs menu under the test switch; its cause is unknown.

## 4. Measured (version 0.2.0, M1 Pro)

| What | Result |
|---|---|
| New game, autosave, Continue, opening film, flying lesson, first steps at the Burrow at 60 | 26,344 pictures in 439 s, 0 pipelines compiled in play |
| Continue into the Gryffindor common room at Hogwarts, 3x | 119 pipelines used, 0 compiled in play |
| Quidditch practice, 3x, 60, full screen, 175 s | 60.0 pictures a second, longest 50 ms, GPU 12.7 ms, 1 pipeline compiled, at the start |
| Picture and graphics memory | 3x: 3840x2208, 1.7 GB; 4x: 5120x2944, speed not measured |
| Two-player duel | both players choose a character; the first round played with two scripted controllers |
| New installation from the DMG | 226 to 368 s, the longer ones with other programs busy |
| Preparing the graphics, in the installer | 40 s to 2 min 06 s of that, by how busy the Mac is |
| First start after the installation | 15,243 pipelines opened in 0.2 to 0.4 s |
| Prepared graphics of another chip, or damaged | prepared again before the first picture, 122 and 134 s with other programs busy; the next start opens them in 0.2 s |
| Update over 0.1.2 (built from its tag) | the save loads and plays on, volume 85 becomes 70 because the old scale went by its square, the old files stay as they were |
| Rebuild, Remove | saves and settings bit-identical; Remove can also delete them |
| Refused | the disc of another game; Rebuild while the game runs. A Rebuild stopped after the compile step leaves the installed game as it was |

**Pipelines the recipe must not forget.** What was compiled in play at first, with stops of 221 to 521 ms, had three causes, and the recipe covers them: the hair shader
without bumps is drawn with the vertex shader that has them (139); `VLIT.psb` draws the depth of cut-out things with a mesh's own vertex shader (`shapes()`); cloth
also comes on things without bones (vertex shaders 398 and 395), so each material exists for both.

**The white book in the potion scene** is the game's own light. Pixel shader 6716b34d9e79f223 adds four lights and doubles the sum. The pages look straight at the
strongest one (0.71), so the sum is about 1.6 to 1.7 times the paper's color and is cut at white. The normals in the model agree with the pages' triangles (95 to
100 %), and the shader's wrap constants agree with each other. Not compared with a console.

## 5. Shared faults found through this game

**Draws of the right half.** The scene is drawn in two tiles side by side (2 samples, 640 wide each), and each draw names its tiles in a mask: A2 left, A8
right, AA both. The runtime draws a tiled scene once, whole, in the first tile. It skipped draws that name only the right tile, and they were drawn nowhere. Fixed in the
kit, test `test_tile_masks`.
