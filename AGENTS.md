# AGENTS.md: Harry Potter and the Half-Blood Prince (Xbox 360) for Mac

Instructions for AI agents and developers. Players: see [README.md](README.md).

## This port

| | |
|---|---|
| Game ids | the folders in `games/` |
| Platform, engine | Xbox 360, Electronic Arts' own engine of the studio EA Bright Light (UK), title id 454107FA |
| Version, state | see `VERSION`; what is played and what is not: [docs/troubleshooting.md](docs/troubleshooting.md). The port stands on the porting kit's own Xbox 360 layer |
| Default branch | `main` |
| Variables | `HP6_*`, the shared layer `X360_*` |
| Sibling ports | same engine: hp5-ootp-x360-port; same shared code: every Xbox 360 port of the kit |
| GitHub description | Harry Potter and the Half-Blood Prince (Xbox 360) as a native Apple Silicon Mac app. Unofficial, no game files. |
| GitHub topics | `macos` `apple-silicon` `static-recompilation` `recompilation` `game-port` `xbox-360` `harry-potter` `half-blood-prince` `metal` |

## Read before you work

1. [docs/README.md](docs/README.md): all documents. Always read the notes of the game you work on (`docs/games/<id>.md`): disc,
   traps, addresses.
2. [docs/troubleshooting.md](docs/troubleshooting.md): what is known to be broken.
3. [docs/development.md](docs/development.md): build, test, diagnostics. [docs/architecture.md](docs/architecture.md): how it works.
4. For the cause and evidence of an old fix: `docs/PORTING-<id>.md`. For a setting: `docs/settings-audit-<id>.md`.
5. The porting kit (https://github.com/sanyokkua/porting-kit): `docs/shared-code.md`, `docs/documentation-standard.md`,
   the files for this platform, engine and game in `docs/platforms/`, `docs/engines/` and `docs/games/`; when something fails,
   `docs/top-issues.md` and `docs/pitfalls.md`.

## Rules

- No game code or data in any commit or release (discs, executables, game files, recompiler output).
- No physics or gameplay change in the default. A setting may only make the game better; what cannot be proven is off by
  default and marked experimental. Choices rise from left to right, the original first.
- A change that can touch logic, clock, input or graphics commands: play the same scripted run (`X360_PAD`) before and after it.
  Pictures of the same scenes (`X360_GPU_DUMP`) must match, or each difference be explained. This port has no replay.
- Throwaway `HOME` for every run of a built game or the installer. Never touch real saves. Never run Windows
  executables. Stop only your own processes, by id, never by name pattern.
- Own code only: no code from other ports; ideas and facts may be used. Draw with Metal directly.
- Small commits on a feature branch. No push, tag, release or repository change without explicit approval, each time. No
  attribution lines in commits.
- Licence: see LICENSE, NOTICE and THIRD_PARTY_NOTICES.md; keep every licence and credit.

## Shared code

- The files listed in `kit.lock` are the porting kit's and are **never edited here**.
- A shared fix goes into the kit first, with its test, then to all ports in batches (the kit's `tools/kit_sync.py pull`).
  `tools/kit_check.py` stops a push or a DMG while a shared file differs.
- This repo owns: `games/<id>/`, `installer/installer.json`, `docs/`, README, CHANGELOG, VERSION, licences and notices.

## Commands

From the repo root; disc files go to an ignored folder. More: [docs/development.md](docs/development.md).

```sh
/usr/bin/python3 -IB mac/copy_disc.py --game hp6 <disc image> game/hp6
tools/build.sh hp6                                     # translate and build; TRANSLATE=1: translate again
tools/play.sh hp6                                      # play this build, player folder in the build folder
tests/host_test.py build/host-test                           # window, menu, pad and quit with a stand-in for the console
games/hp6/tests/test.sh                                # this game's own tests
installer/test.sh
/usr/bin/python3 -IB -m unittest discover -s tests -p 'test_*.py'
tools/make_dmg.sh <disc image> build/release/hp6       # installer DMG, checked for game code
python3 tools/kit_check.py .
tools/publish_check.sh                                       # before every push
```

## Traps

- A kernel function the runtime lacks answers 0 and logs its name once ("is not there yet"): read the log of a first run.
- The world makes 25 steps a second at every frame rate, and the engine draws between them: judge movement by the drawn place, never by the number of steps.
- A test copy of the disc must hold every film and sound that is played: a file of zeros ends in a crash at 825644B0 that looks like a fault of the port.
- A frame captured with `X360_GPU_CAPTURE` holds only the memory that program read: compare a fix that draws more with a frame captured after it.

## Done means

Go through this list before you say that a piece of work is done:

- [ ] **Proven:** the problem was reproduced before the fix and is gone after it, at the reported place, in several runs. The evidence
      is in `docs/PORTING-<id>.md`.
- [ ] **Checked:** tests, `tools/kit_check.py` and `tools/publish_check.sh` pass.
- [ ] **This repo's docs are right:** changelog, player guide, troubleshooting, game notes, settings audit, `.recomp*.json`; the
      README only when a player notices the change. Which file for what: the kit's `docs/documentation-standard.md`, section 10.
- [ ] **The porting kit has what you learned:** each finding and fix another port can use, in the kit's `docs/games/`,
      `docs/engines/`, `docs/platforms/`, `docs/top-issues.md` or `docs/lessons-learned.md`. Do it now, not at the end of the project.
- [ ] **Cleaned up:** your build folders, logs, captures, copies of game files, worktrees and merged branches are gone, and
      `git status` is empty. Not yours, or not sure: leave it and say so. Never delete disc images, saves or recordings.
- [ ] **Reported:** what was not checked, and which branches are not pushed.
