# HBP port log

Harry Potter and the Half-Blood Prince (Xbox 360, USA) on the SpeedBreaker runtime, step by step. The port was made
from the Order of the Phoenix port (same EA UK engine); its log (hp5-ootp-x360-port `docs/PORTING.md`) explains the
runtime pieces this one reuses: the boot fixes, the 4x MSAA clear, the release kit, 60 fps, the overlay audit, the
write watch's neighbours and the edge snap.

## 0. The import (from hp5-ootp-x360-port 9f39f1d)

- `git archive` of the OotP repository's `main` into a new repository (no history; the first commit names the commit).
- The identity changed (SB_GAME `hp6`; title 454107FA; `hphbp`; `io.github.sanyokkua.hp6hbp`; the player folder
  `~/Library/Application Support/Harry Potter and the Half-Blood Prince`; installer variables `HP6_*`). The
  runtime's environment variables keep their `NFSMW_` names. Theme: silver strokes, green fills (the HBP cover).
- Check for Updates was hidden (`SB_HAS_RELEASES 0`) until the GitHub repository existed; on for the release.
- The copied tool builds (`tools/XenonRecomp/build`, `build/deps`) named the OotP folder in absolute paths: a rebuild
  of the copy compiled OotP's sources. They are rebuilt from scratch (`scripts/setup_tools.sh`,
  `scripts/macos/build_deps.sh`). Lesson: never copy CMake build folders between repositories.

## 1. Disc and engine survey

- ISO SHA-256 `06beeec6…2eed2f`; XGD2 game partition at 0xFD90000 (as OotP).
- `default.xex` 8,728,576 bytes, SHA-256 `95adcb79…76acd11a`, title 454107FA, media 15BE2331, version 1, original
  name `hp_unity_f.exe` (OotP's too). Encrypted, basic compression (as OotP: the icon maker works as is).
- Image 0x82000000-0x82E40000, entry 0x823E9FC8; `.text` 0x821E0000-0x8276BC74 (5.6 MB), `.pdata`
  0x821B1000-0x821D5B90; an `.XBMOVIE` section (12 bytes; the movies are still EA VP6). 261 imports (73 XAM, 188
  kernel), 23 more than OotP: STFS and I/O device calls (`StfsCreateDevice`, `IoCreateDevice`, ...), `XamTaskSchedule`.
- Disc files: `data.big`, `data2.big`, `movies.big`, `music.big` (BIGF archives: `.rpk`/`.sdt`, VP6, one `.mus`), and
  `saves/` with 135 `.auto` chapter checkpoints (14,056 bytes each). The manifest has all 140 files.
- The installer's disc import copied files into the destination folder without making subfolders (OotP's disc has
  none): `mac/import_disc.py` now makes them.

## 2. Recompile

The OotP pipeline (`config/hp6/hp6.toml` header) as is, plus:
- XenonRecomp patch 0015: `vnor`, `vnor128` (46 uses) and `vsrb` (5) were missing. Tests `tests/instr/hbp_*.s`
  (`tests/gen_instr_tests.py`; `vnor128` written as a word, llvm-mc has no VMX128). 419 instruction tests pass.
- One byte jump table by hand (`survey/games.py` `hp6.add`): 0x823CF77C, the shader-microcode field decoder OotP has
  at 0x825AE224.
- A debug stub `0x82524DD8` (`0x000000CC` trap word, `blr`, no `.pdata`, called and stored in data) gets bounds by
  hand (`manual_bounds`). `find_entry_points.py` listed it as a secondary entry on every rerun (it subtracted its own
  previous output from the known starts): configured functions now count as starts.
- Result: 0 fatal problems, 0 dropped branches (`grep -c '// ERROR [0-9A-F]'`), 180 files, 145 MB.

## 3. Hooks (found by fingerprint, see PORTING_DOCS/engine-hp6-hbp.md)

| OotP | HBP | What |
|---|---|---|
| `sub_8258AEB0` | `sub_823EF718` | XAPI GetExitCodeThread (answered from the runtime's thread state) |
| `sub_82594318` | `sub_823AC3B8` | D3D SetRenderState_PresentInterval (device +13596; OotP +13444) |
| `sub_8236A1D0` | `sub_82553EB0` | the frame scheduler |
| `0x827F40FC` / `0x8278A318` | `0x8299C970` / `0x8283596C` | vblanks per picture / refresh rate |
| `0x828E7460/68/70` | `0x82A92688/90/98` | picture step / world step / clocks (T, R, L) |

HBP's world steps at 25 Hz (40 ms; the clock's init gets 25.0), OotP's at 20 Hz. The 60 fps hook doesn't depend on it.

## 4. Boot: the render thread took back its own semaphore release (fixed)

At boot the screen stopped after 2 frames; the render thread spun in a printf: `EngineTextureManager::FreeTextureID -
WARNING - ID wasn't allocated`, walking the deferred-free list (head 0x82834BEC) forever. The list was never set up:
its init (`sub_824D51B0`) runs on the main thread after `sub_824D7018` returns, and that waited on semaphore
`BC0003F0`. The render thread did `NtReleaseSemaphore(BC0003F0)` and then `NtWaitForSingleObjectEx(BC0003F0)` itself
(`NFSMW_TRACE=1`): our dispatcher let it take its own release back, so the main thread waited forever. The NT kernel
satisfies the waiting threads inside the release.

Fix: `runtime/kernel/wait_queue.h` (header only, `tests/dispatcher_fifo_test.cpp`): each wait takes a ticket; a
semaphore's count or an auto-reset event's signal goes to wait-any waiters oldest first; wait-all waiters take when
all are signalled and hold no one up. `WaitForObjects` uses it. Generic: the OotP and NFS ports have the same
dispatcher (backport candidate).

## 5. EndTiling without BeginTiling after a host stall (guarded)

1 to 3 runs in 5 crashed with a bus error at guest 0x24 in D3D's EndTiling (`sub_823BF940`), always after a long
host stall on the presenter (the 11 MB presented-frame capture; a shader compile would do the same). BeginTiling
(`sub_823BF2A0`) keeps the tile count (device +12748) and the surface (+12724; render target 0, else depth); EndTiling
zeroes the surface, not the count. The engine (`sub_824D45F0`) called EndTiling for a pass whose BeginTiling (in
`0x824C7868`, gated on the pass's flag 0x400) it had skipped: the counts differed by exactly the skipped calls.
`runtime/game/hp6/tiling_guard.cpp` skips such an EndTiling (nothing was tiled, nothing to resolve) and logs
`[d3d] EndTiling with no tiling surface`. No crash in the runs since.

## 6. Renderer: the 3D only in a diagonal band (rectangle lists; fixed)

Menus and gameplay showed the live 3D only in a diagonal band; the rest was grey, smeared old frames. Two runtime bugs
left part of the depth and colour from earlier frames uncleared:
- **Rectangle lists** (primitive 8: three corners, the GPU makes the fourth). The vertex shader assumed the right angle
  at v0 (`v3 = v1 + v2 - v0`, triangles 012 and 132), as OotP's clears give them (`0,0 w,0 0,h`). HBP's D3D clears and
  resolves give `0,0 w,0 w,h`, the right angle at v1: the per-frame scene clear (a 4x MSAA rectangle at pitch 320,
  draw log `surf 05020140`, `prim 8`) drew a parallelogram and left a triangle. `gpu/rect_list.h`: the fourth corner
  is the right-angle corner (opposite the longest edge) reflected across the diagonal, and the second triangle shares
  the first one's diagonal (with only the corner fixed, a ">"-shaped triangle stayed). `tests/rect_list_test.cpp`.
- **The drawn clear's propagation** (`PropagateDrawClear`, OotP §4): an untiled draw's scissor is its whole target
  (1280x2048), so the clear was propagated as 0,0-1280,2048 and the destination, clipped, got the whole stale 4x image
  squeezed in. `draw_clear.h` `EdramBounds` cuts it to the pitch's columns and the EDRAM rows after its base, and a
  clipped destination takes the matching source rectangle.

Backport candidate: OotP and the NFS 360 ports have the same `v1 + v2 - v0` shader (Xenia handles both orders).

## 8. Draws only in the right half of the screen were never drawn (fixed)

The owner's 60 fps play-test: blinking and vanishing models (Harry and his broom while flying), flat grey or pale
patches over the river and pond, the grey wedge in the Burrow cutscene. One cause. Under MSAA HBP's D3D renders the
scene as two tiles, the left half and the right half (window offset x -640), and gives each draw the bin mask of the
tiles it touches (predicated packets; tile 0 selects bins `0x80000003`, tile 1 `0xC`; draws `0xA2` left, `0xA8` right,
`0xAA` both). The renderer draws untiled: tile 0 draws the whole target and later tiles are skipped. A right-only
draw was skipped in tile 0 by its predicate and in tile 1 by the renderer: never drawn (5,349 of 8,034 flying frames
lost up to 159 draws). The grey wedge was the sky dome (ps `d0782774af3b5e07`) showing through the missing tree, reeds
and bank: not water, as section Open had guessed.

Fix: `gpu/tile_predicate.h` (`tests/tile_predicate_test.cpp`): in the tile the renderer draws untiled
(`renderer::DrawsEveryTile`), a predicated draw runs when its mask selects any bin; state packets, resolves and waits
keep the console's rule, a predicated swap is still skipped. A/B at 1x and 2x: the wedge is gone, Harry stays on
screen. 60 fps holds, GPU time unchanged (about 14 ms a frame in the flying lesson). Alpha-to-coverage is not used by
HBP (RB_COLORCONTROL never sets it). Backport check for OotP and the NFS 360 ports: one run with a predicate log
(only games that give draws per-tile masks are affected).

Also seen in that log: on a first run (empty shader cache) 149 frames skipped draws while their pipelines compiled
(by design; the disk cache removes it on later runs).

## Open

- `guest_time_test` and `swapchain_use_test` fail now and then under a parallel ctest (timing; they pass alone).

## 7. Release 0.1.0 (2026-11-27)

- 60 fps: the hook works as in OotP; at 30 and 60 fps 1 in 6 and 7 in 12 pictures have no world step (25 Hz world,
  same game speed). Overlay: OotP's audited rows; nothing in them is OotP-specific.
- `tools/make_dmg.sh`: DMG 12 MB, third-party source archive 11 MB; `tests/dmg_no_game_code.sh` passes (719 files,
  1024 code windows); a DMG with a 64 KB slice of `.text` fails it (12 windows found).
- Clean install from the mounted DMG in a throwaway HOME: 56 s on an M1 Pro (copy, recompile, compile, link), 141
  files in the player folder (with `saves/`); the installed app starts from there and reaches the menus.
- Published 2026-11-27 as sanyokkua/hp6-hbp-x360-port `v0.1.0` (Check for Updates on).
- After section 8 (2026-11-27): the owner played from the Burrow to the castle (feast, common room, the way to Potions)
  with no glitch seen in a 17-minute recording. Screenshots (`docs/screenshots/`): presented frames of scripted dev
  runs from the owner's saves at the default settings (2560x1440, the 28-px side bars cropped, 1600 wide, `cwebp -q
  82`); the settings menu by `NFSMW_UI_KEYS="...:F1,...:Shot"`. Rebuilt DMG: `dmg_no_game_code` PASS, `publish_check`
  PASS (1441 files); clean install from the mounted DMG 95 s (other builds running; 56 s before), the installed app
  from its player folder reached the Hogwarts profile at 30 fps (world 120 frames, 20 without a step) with no report.

## 9. Backports from Deathly Hallows - Part 1 (2026-11-28)

The DH1 port (hp7-dh-part1-x360-port, forked from this repository's 5264234) found runtime-wide bugs. Its commits were
taken with `git format-patch` (its `docs/PORTING.md`/`CHANGELOG.md` hunks left out) and `git am -3` on a branch
`dh1-backports`, with their unit tests; every one applied without a conflict. Evidence for each fix is in that
repository's `docs/PORTING.md` §4-§15.

| DH1 commit | Fix | Here |
|---|---|---|
| 1b28dc5 | XenonRecomp: `bdzlr`/`bdnzlr` don't end a function (DH1's patch 0019) | **applied as patch 0016** (numbers here run on from 0015; DH1's 0016-0018 are for DH1's code: DH1 checked HBP's output byte-identical with its 0016, and HBP recompiles with 0 fatal problems and 0 dropped branches without 0017/0018). The same CRT `memset`, see below |
| b6ffad8 | `NtSuspendThread`/`NtResumeThread` write the previous suspend count; `KeInitializeDpc` | applied (HBP imports both thread calls; it doesn't import `KeInitializeDpc`: compiled, unused) |
| b54a94a | XNotify listeners are waitable; a wait on a non-waitable handle is logged once | applied. Its `MmQueryStatistics` change **skipped**: HBP doesn't import `MmQueryStatistics`, so its heap sizing can't depend on it |
| 3e82355 | `XamContentGetCreator`/`GetDeviceState` complete their XOVERLAPPED and return `ERROR_IO_PENDING` | applied (both imported; saving and Continue work before and after) |
| bf4ede4 | bounded pipeline waits after a loading screen (`gpu/pipeline_wait_budget.h`) | applied |
| 49b35d8, 9ea94d1, 668b407 | XMA through XAudio's MMIO registers (`cpu/guest_mmio.h`, force-included; the kit ships it) | applied, **not used by HBP**: it drives XMA through the `XMA*` imports (`NFSMW_XMA_STATS`: ~600 enables, 0 register kicks/locks/clears in 335 s) |
| 61045db | `NFSMW_LOG_PREDICATE`, `NFSMW_TILE_PREDICATE` | applied (logging) |
| 134744e | tfetch filter overrides (`gpu/texture_filters.h`) | applied; **no HBP shader overrides a filter** (temporary probe, 270 s: 0 draws) |
| d5eb51a | the front buffer at the display scaler's shape (`gpu/scaler.h`) | applied; **no effect**: HBP never calls `VdInitializeScalerCommandBuffer` in the tested scenes, the 1280x736 buffer is shown as before |
| f8de0e3 | pixel parameter generation (vPos/face) into `SQ_CONTEXT_MISC`'s register (`gpu/param_gen.h`) | applied; one HBP pixel shader uses it (`ps_71e0f2aafba4652c`, fewer than 2000 draws, in the menus); the menu looks the same in the A/B shots |
| 3751179, 27ac923 | pipeline warm-up (`pipelines.list`), the pipeline cache loaded on its own thread | applied; **visible on later starts**: second start on the same HOME, Continue into the common room: 0.1.0 skipped 444 draws over 7 frames while pipelines compiled (214 at the common room), now 23 in 1 frame (`[warmup] 117 shaders, 164 pipelines ... compiled in 0.1 s`) |
| 0059f36, 8fa32f0 | dispatcher: a change wakes only the threads waiting on that object (`kernel/wait_queue.h`, `NFSMW_WAKE_ALL=1` for the old way) | applied (see the 60 fps numbers below) |
| 87d2702 | skip repeated resolves; resolves that write a page or texture whole | applied; HBP: 0 repeats skipped, 4-13 stores a frame into textures written whole |
| 66cc5b5 | provisional occlusion END reports (`gpu/zpd_report.h`) | applied; **no effect**: HBP issued no occlusion queries in the tested scenes (`[zpd]` 0 ZPDs) |
| bdc2866 | a depth-only rectangle clear with alpha test on is a clear (`draw_clear.h`) | applied; **no such clear in HBP** (probe: 0) |

Not taken (DH1 only): the survey/identity/hooks, keyboard layout 988f90e, `XGetGameRegion` a59119e (HBP shows US
English), the frame-rate and cutscene hooks (b4c1db1, cddf37c, 2b926d0, 9f6f142), XenonRecomp 0016-0018, and patch
0020 (2e006c0, faster code with a per-game TSO list: a separate step).

**The recompiled `memset` (patch 0016).** HBP's CRT `memset` is `sub_823FEFB0` (no `.pdata`; 517 call sites), the same
code as DH1's `sub_82355E40`: it ends in `stb; bdzlr; stb; bdzlr; stb; blr`. XenonAnalyse cut it after the first
`bdzlr` (the rest became two functions of their own, `sub_823FF040`/`sub_823FF048`, called by nothing), so a `memset`
whose length ends 2 or 3 bytes past a word left the last 1-2 bytes unset. Recompiled with the fix (`tools/XenonRecomp`
patched and rebuilt; `scripts/setup_tools.sh` only copies `thirdparty/` when `tools/XenonRecomp` is missing): 0 fatal,
0 errors, 44,918 functions (2 fewer); a function-by-function diff of the generated C shows exactly one changed
function, `sub_823FEFB0`, now whole, and the two fragments gone. No HBP symptom had been traced to it.

**Checks** (M1 Pro, shared with other agents' builds; load average 6-27 during runs):
- ctest 94 of 94 at `-j3` (load 9); under load 22 `swapchain_use_test` failed, the known timing flake (it touches
  nothing changed here); `guest_time_test` failed once under load, passed alone. `tests/run_instr_tests.sh`: 419, 0 failed.
- A/B against the 0.1.0 tree (built from `main` with its own generated code), Continue from the owner's save into the
  Gryffindor common room, `NFSMW_CHECK_PRESENT_SEC` frames: the same pictures (menu, the Ron/Hermione cutscene,
  gameplay). 30 fps: 29.98 vs 30.00 in play. 60 fps, three alternating 160 s pairs, each started at load < 8:
  0.1.0 55.5 / 57.9 / 56.7, now 57.5 / 57.5 / 60.0 fps in play, fewer hitches (85-461 vs 33-173). Audio alive in every
  run (no gaps over 50 ms). One run of 335 s at 30 fps: no crash or hang report.

## 10. Release 0.1.1 (prepared 2026-11-28)

The DH1 backports (section 9); VERSION 0.1.1, CHANGELOG in player words (the warm-up is the one visible change), README.
- `tools/make_dmg.sh` (2 min 26 s): `Harry-Potter-Half-Blood-Prince-0.1.1.dmg`, 12 MB, SHA-256 30c4a867...ff3931, and the
  LGPL source archive (11 MB, a9f6e0be...79f518); `tests/dmg_no_game_code.sh` PASS (721 files, 320 known hashes, 1024 code
  windows; at most 2 recompiled names in a file). The kit ships `cpu/guest_mmio.h` (DH1 668b407: the recompiled code
  force-includes it since the XMA-register fix; a clean install fails without it). `tools/publish_check.sh` PASS (1463 files).
- Clean install from the mounted DMG in a throwaway HOME (`HP6_NO_UI=1 HP6_IMPORT_ISO=... HP6_INSTALL_DIR=...`): 133 s
  with other agents' builds running (56-95 s before). The installed app from its player folder with the owner's save,
  Continue, 125 s: `[build]` v0.1.1 (72e0383), the common-room cutscene at 30.0 fps, no hang or crash report. Install
  deleted after.

## 11. Backports from Deathly Hallows - Part 2 (2026-11-28)

Taken: XAM `XamShowMessageBoxUIEx` / `XamShowKeyboardUI` answered instead of stubs that end the game, and
`XamUserGetSigninState` signs in user 0 only (HBP imports all three; not called in these runs); the GPU diagnostics
(`NFSMW_DUMP_SHADERS`, `NFSMW_LOG_PS_TEXTURES`, `NFSMW_GPU_EXP` 32/64/128); untouched pages of a scaled resolve left
unfilled (`NFSMW_RESOLVE_UNTOUCHED`): latent here, 0 such pages a frame at 2x (paired `NFSMW_AB=8`: no difference,
12.2 / 12.3 ms). **Not taken: plain vertex shaders** (`NFSMW_VS_PLAIN`, DH2 `a458192`): paired `NFSMW_AB=4` at 2x
(New Game to the flying lesson) 12.15 -> 12.3 ms, 18 of 64 window pairs faster with it; neutral in the 800+ draw
windows. The same method on DH2's Gringotts gave its 0.5 ms gain (63 of 67), so it is the game, not the measure.
Runs: 3 x 230 s and 170 s at 2x/60, no crash, no new log lines; the flying lesson at 150 s looks the same.

## 12. Overlay audit (2026-11-28)

HBP's own audit (until now it reused OotP's, section 0): every row the overlay shows (47: Display 8, Graphics 6, Audio
3, Input 3, Controls 24, Advanced 3), on the dev build after the DH2 backports (M1 Pro, built-in 120 Hz screen,
2560x1440 window, throwaway HOME, `build/play/save` copied in; other agents' games ran at the same time, load average
12-30). Rows were changed live through the overlay (`NFSMW_UI_KEYS`: F1, arrows, E for the next page, Shot) or by
environment variable at launch. Continue leads to the broom lesson at the Burrow, which keeps flying under the overlay
(HBP doesn't pause there for the system UI), so picture rows were compared on the game's own pause menu (Start, then
F1): each change against the shot before it, over the pixels that are identical in all six baseline shots of that
visit (two baselines: 0.00% differ). The pause menu's right-hand frame (x 2180-2560, 99.9% stable) for the
post-processing rows; the left part (Harry's face and the wall) for brightness and gamma.

| Row | How verified | Evidence | Verdict |
|---|---|---|---|
| Fullscreen | `NFSMW_FULLSCREEN=1` | `screen 1728x1117 (fullscreen)`, swapchain 3456x2104 against 2560x1440 | works |
| V-Sync | `NFSMW_VSYNC=0` | `present mode IMMEDIATE (V-Sync off)` against `FIFO (V-Sync on)` | works |
| Frame Rate | `NFSMW_FRAME_RATE` x `NFSMW_GAMEPLAY_FPS`, broom lesson | 30/60: 26-30 fps (held to 30) against 60/60: 28-55. 30/30: 19-27 (the load; never above 30). Auto not provoked | works (caps the rate) |
| Gameplay Frame Rate | same runs | 60: 28-55 fps (the machine was loaded; above 30 in 13 of 14 windows) against at most 30 at 30 | works; "Needs Frame Rate at 60" is right here |
| Brightness | live 0 -> +5 -> 0 | tone line `128->154.6` at +5; luma 23.0 -> 42.9 (PSNR 22.0 dB) | works |
| Xbox 360 Display Gamma | live On -> Off -> On | luma 23.0 -> 27.4 (35.2 dB), `the game's ramp #2` (64->58.3) | works (small, as its help says) |
| HDR Output | `NFSMW_HDR=1` | `HDR: Auto chose Extended Linear`, `swapchain: HDR (R16G16B16A16_SFLOAT, extended linear sRGB ...)` | works (needs an EDR display with headroom) |
| HDR Strength | `NFSMW_HDR_STRENGTH=4x` | the display gave `up to 1.00x` headroom in this run: no visible change. Same presenter code as OotP (its section 7: `peak 4.00x of HDR Strength 4x`) | kept, unproven on this screen today |
| Anti-Aliasing | live Off | 3.10% of the stable pixels change (49.8 dB) | works |
| Upscaling | live Bilinear | `upscaling: bilinear, 2560x1472 -> 2560x1440`; 7.29% change | works |
| Sharpening | live 0.30 -> 0.55 | 2.47% change (67.8 dB) | works |
| Anisotropic Filtering | live Auto -> Off | `[settings] video.anisotropic_filtering Auto -> Off (applied now)`; the pause menu has no surface seen at an angle (0.00% change there) and the broom lesson doesn't stand still | kept; same sampler code as OotP and DH1 (18% / 45% of pixels change there), not isolated in HBP |
| Mipmaps | live Off, On | `mipmaps off: 343 textures dropped`; 1.30% change | works |
| Internal Resolution | live Auto -> 1x -> Auto | `2x2 -> 1x1 (1280x720, setting)`, 40.6% change; Auto again: identical to before | works |
| Master Volume | live 100 -> 95 -> 100 % | `[audio] gain 0.9025 (volume 95%)`, `gain 1.0000` | works |
| Mute | live On, Off | `gain 0.0000 (volume 100%, muted)`, then `gain 1.0000` | works |
| Mute in Background | live On, `FocusLost` / `FocusGained` | `gain 0.0000 (... muted in the background)`, `gain 1.0000` on focus | works |
| Stick Deadzone | `NFSMW_VIRTUAL_PAD`, `NFSMW_INPUT_LOG` | 8%: LX 0.05 -> game 0, 0.20 -> 4273; 25%: 0.20 -> 0, 0.40 -> 6553 | works |
| Trigger Deadzone | same | 2%: RT 0.01 -> 0, 0.10 -> 21; 15%: 0.10 -> 0, 0.30 -> 45 | works |
| Vibration | virtual pad in the broom lesson (stick, triggers, A) | On: `rumble: game low 19660, high 65535; Vibration on`, the pad gets `rumble low 19660, high 65535` (4 times); `NFSMW_VIBRATION=0`: `Vibration off (the controller gets 0)`, the pad gets nothing | works; a real pad's motors not tried |
| Controls (24 rows) | not run live | the key map is generic and unit tested (`key_map_test`, `key_names_test`); scripted key events don't change SDL's keyboard state | kept, not run live |
| Performance Overlay | live On, menu closed | box top left: fps, frame time, CPU render, GPU, draws | works |
| Save Bug Report | live | `[bugreport] saved .../hp6-hbp-bug-report-v0.1.1-...zip`: README, system.txt, settings.toml, the log, a screenshot | works |
| Check for Updates | live (GitHub) | `[update] up to date: running v0.1.1, the latest release is v0.1.1`; dialog "You're up to date (v0.1.1)" | works |

Hidden already (unchanged): Language, Smooth Motion, Cooler Colors, Shadow Resolution, Aspect Ratio, HDR Format, HDR
Paper White, Asynchronous Shaders, Screen Resolution (iOS only), the wheel page. Descriptions read against HBP: none
needed a change. Nothing changed in the code.

## 13. Release 0.1.2 (prepared 2026-11-28)

The DH2 backports and the overlay audit; VERSION 0.1.2, CHANGELOG in player words, README (0a1abf1).
- `tools/make_dmg.sh` (235 s, under other agents' load): `Harry-Potter-Half-Blood-Prince-0.1.2.dmg`, 12.5 MB, SHA-256 2463dbdb...d18b7b, and the
  LGPL source archive (11 MB, bb3dee28...1bd7e0). `tests/dmg_no_game_code.sh` PASS (721 files, 320 known hashes,
  1024 code windows). `tools/publish_check.sh` PASS. ctest: all pass (`guest_time_test`
  failed once under `-j6` with a load average of ~15 and passes when run alone).
- Clean install from the mounted DMG in a throwaway HOME (`HP6_NO_UI=1 HP6_IMPORT_ISO=... HP6_INSTALL_DIR=...`):
  131 s. The installed app from its player folder with `build/play/save`, Continue, 140 s: `[build]` v0.1.2 (0a1abf1), the broom lesson at 30.0 fps, no hang or crash report.
  Install deleted after. Not pushed, not tagged.
