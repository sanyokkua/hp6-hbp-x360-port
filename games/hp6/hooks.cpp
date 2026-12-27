// SPDX-License-Identifier: MIT
// Copyright (c) 2026 sanyokkua and contributors
// Places where this game needs the port's help. Addresses: default.xex, USA (see docs/PORTING-hp6.md).
#include "ppc_recomp_shared.h"
#include "host/host.h"
#include "x360.h"

#include <cstdlib>
#include <cstring>

#include "hp6.h"
#include "picture_step.h"

PPC_FUNC_IMPL(__imp__sub_823AC3B8);
PPC_FUNC_IMPL(__imp__sub_82553EB0);
PPC_FUNC_IMPL(__imp__sub_823BF940);
PPC_FUNC_IMPL(__imp__sub_8258A8F8);
PPC_FUNC_IMPL(__imp__sub_826750C8);

// ---- pictures a second -------------------------------------------------------------------------------------------------------
// The game means a picture to stay for two refreshes in levels, for one in films. "60" makes the two one; world, physics and the game's time
// keep their own steps (25 a second).
static constexpr uint32_t REFRESHES = 0x8299C970, PICTURE_STEP = 0x82A92688;

PPC_FUNC(sub_823AC3B8)                      // Direct3D's present interval; r3: the device, r4: refreshes a picture stays
{
    if (ctx.r4.u32 == 2) ctx.r4.u64 = (uint32_t)hp6_level_refreshes;
    if (ctx.r4.u32 == 1 || ctx.r4.u32 == 2) host_settings.picture_vblanks = (int)ctx.r4.u32;
    __imp__sub_823AC3B8(ctx, base);
}

PPC_FUNC(sub_82553EB0)                      // one turn of the main loop: at most one world step, then a picture when its time has come
{
    static PictureStep picture;             // the main thread's only
    be64 *const step = guest<be64>(PICTURE_STEP);
    const uint64_t now = *step, wanted = picture.at(now, *guest<be32>(REFRESHES), hp6_level_refreshes == 1);
    if (now != wanted) *step = wanted;
    __imp__sub_82553EB0(ctx, base);
}

// ---- the end of a tiled pass that was never begun ----------------------------------------------------------------------------
// The engine begins a tiled pass only when it believes none is open. After a long stop it can believe so wrongly, and then ends a pass that has
// no surface: Direct3D reads the surface's size at address 0x24. Nothing was drawn in tiles, so there is nothing to copy.
PPC_FUNC(sub_823BF940)                      // Direct3D's EndTiling; r3: the device
{
    constexpr uint32_t SURFACE = 12724, TILES = 12748;
    const uint32_t device = ctx.r3.u32;
    if (device && PPC_LOAD_U32(device + TILES) && !PPC_LOAD_U32(device + SURFACE))
    {
        X360_LOG_LIMIT("game", 20, "a tiled pass ends that was not begun (called from %08X): left out", (uint32_t)ctx.lr);
        ctx.r3.u64 = 0;
        return;
    }
    __imp__sub_823BF940(ctx, base);
}

// ---- for tests only: X360_TEST_CLUBS=1 opens all six clubs ---------------------------------------------------------------------
// Duels, potions and Quidditch open with the story. The Clubs page asks one mission for each club whether it is done; the last one also asks a
// story mark, which stays as it is. The game may save this, so a test run has a player folder of its own.
PPC_FUNC(sub_8258A8F8)                      // fills the Clubs page
{
    constexpr uint32_t MISSIONS = 0x827A4728, COUNT = 0x82A86210, SIZE = 56, STATE = 8, DONE = 0x80000000;       // first word of a mission: its number
    static const bool all = x360_env("TEST_CLUBS");
    if (all)
        for (uint32_t i = 0, n = PPC_LOAD_U32(COUNT); i < n; i++)
            for (const uint32_t club : {1080, 1140, 1100, 1120, 1179, 1164, 1187})
                if (const uint32_t at = MISSIONS + i * SIZE; PPC_LOAD_U32(at) == club) PPC_STORE_U32(at + STATE, PPC_LOAD_U32(at + STATE) | DONE);
    __imp__sub_8258A8F8(ctx, base);
}

// ---- for tests only: X360_TEST_CHAPTER=Hogwarts loads this chapter in place of every other one ------------------------------------
// The names: BurrowIntro, Hogwarts, BurrowXmas, TheCave. Only the place changes, not how far the story is.
PPC_FUNC(sub_826750C8)                      // one step of loading a chapter; r3: the loader, [4]: its record (36: the chapter's name, 608: the step, first 1)
{
    static const char *const chapter = getenv("X360_TEST_CHAPTER");
    const uint32_t record = PPC_LOAD_U32(ctx.r3.u32 + 4);
    char *const name = (char *)base + record + 36;
    if (chapter && PPC_LOAD_U32(record + 608) <= 1 && strcmp(name, "LanguageSelect") && strcmp(name, "FrontEnd") && strcmp(name, "Transition") && strcmp(name, chapter))
    {
        x360_log("test", "chapter %s instead of %s", chapter, name);
        strlcpy(name, chapter, 32);
    }
    __imp__sub_826750C8(ctx, base);
}
