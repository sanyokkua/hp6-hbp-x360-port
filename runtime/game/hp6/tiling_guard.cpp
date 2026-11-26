// SpeedBreaker runtime. GPL-3.0-or-later (see COPYING).
//
// Half-Blood Prince: D3D's EndTiling (sub_823BF940) with no tiling surface.
// BeginTiling (sub_823BF2A0) keeps the tile count at device+12748 and the
// surface it tiles (render target 0, else the depth buffer) at device+12724;
// EndTiling resolves each tile of that surface, then zeroes the surface but
// not the count. An EndTiling that finds the count set and no surface reads
// surface+36 at guest address 0x24: a bus error. It came after a long host
// stall (a 100+ ms frame: the presented-frame capture, a shader compile)
// on the render thread, 1 to 3 times in 5 runs, never without one. With no
// surface there is nothing to resolve: the call is skipped and logged.
#include <stdafx.h>
#include <atomic>
#include <cstdio>

namespace
{
    constexpr uint32_t kTileCount = 12748;
    constexpr uint32_t kTileSurface = 12724;
    std::atomic<uint32_t> s_begins{ 0 }, s_ends{ 0 }, s_skipped{ 0 };
}

PPC_FUNC_IMPL(__imp__sub_823BF2A0);
PPC_FUNC(sub_823BF2A0)
{
    s_begins.fetch_add(1, std::memory_order_relaxed);
    __imp__sub_823BF2A0(ctx, base);
}

PPC_FUNC_IMPL(__imp__sub_823BF940);
PPC_FUNC(sub_823BF940)
{
    const uint32_t device = ctx.r3.u32;
    const uint32_t ends = s_ends.fetch_add(1, std::memory_order_relaxed) + 1;
    if (device != 0 && PPC_LOAD_U32(device + kTileCount) != 0 && PPC_LOAD_U32(device + kTileSurface) == 0)
    {
        const uint32_t n = s_skipped.fetch_add(1, std::memory_order_relaxed) + 1;
        if (n <= 20)
            fprintf(stderr, "[d3d] EndTiling with no tiling surface (begins %u, ends %u, lr %08X): skipped (%u so far)\n",
                s_begins.load(std::memory_order_relaxed), ends, uint32_t(ctx.lr), n);
        return;
    }
    __imp__sub_823BF940(ctx, base);
}
