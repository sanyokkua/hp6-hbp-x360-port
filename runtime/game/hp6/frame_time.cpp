// SpeedBreaker runtime. GPL-3.0-or-later (see COPYING).
//
// Harry Potter and the Half-Blood Prince: Settings > Display > Gameplay
// Frame Rate (30, the game's own, or 60) and the [perf] line's world stats
// (game/frame_time.h). docs/PORTING.md section "60 fps" has the evidence.
//
// How the game keeps time (main thread: sub_825697D0's loop calls
// sub_825671A0, which calls the scheduler sub_82553EB0 once an iteration).
// The same code as Order of the Phoenix's, with another world rate:
//   - Real time T: GetTickCount (ms) as 48.16 fixed point, a frame's gap
//     clamped to 100 ms. Clocks at 0x82A92698: +0 T, +8 the picture clock R,
//     +16 the world clock L.
//   - The world: while L <= T, one step of [0x82A92690] = 40 ms (the 25.0
//     passed to the clock's init 0x8254D898; OotP's is 20), at most one a
//     call, L snapped to T when behind. The listener's first slot runs the
//     game's tick; in OotP every game system and Havok take their dt from
//     that step (not checked site by site in HBP).
//   - The picture: when R + [0x82A92688] <= L, R advances by that step (and is
//     pulled up when it fell behind); the game time drawn is interpolated
//     between the last two world steps, and the listener's second slot draws
//     and presents (sub_824D6730). That step is vblanks-a-picture
//     [0x8299C970] / the refresh [0x8283596C] * 1000 ms (worked out inline in
//     sub_825548A8 and sub_82554D98).
//   - [0x8299C970] is 2 in the levels (sub_825678F8 at boot) and 1 while a VP6
//     movie plays (sub_825548A8 / sub_82554D98). sub_824D6730 turns it into
//     D3D's present interval (2 -> TWO, else ONE) through
//     SetRenderState_PresentInterval sub_823AC3B8 (device +13596): that is
//     the 30 fps lock.
//
// So 60 needs two values changed and nothing else: interval ONE instead of
// TWO, and a picture step of one vblank. The world and game time keep their
// 40 ms step. Only the levels' 2 is touched: a movie's 1 is left alone.
#include <stdafx.h>
#include <game/frame_time.h>
#include <user/settings.h>
#include <video/frame_rate.h>

#include <atomic>
#include <cmath>
#include <cstring>

namespace
{
    constexpr uint32_t kVblanksPerPicture = 0x8299C970;  // int: 2 in levels, 1 for movies
    constexpr uint32_t kRefreshHz = 0x8283596C;          // float: the video mode's (60)
    constexpr uint32_t kPictureStep = 0x82A92688;        // 48.16 ms
    constexpr uint32_t kClockReal = 0x82A92698;          // 48.16 ms: T
    constexpr uint32_t kClockPicture = kClockReal + 8;   // R
    constexpr uint32_t kClockWorld = kClockReal + 16;    // L
    constexpr uint32_t kPresentIntervalTwo = 2;          // D3DPRESENT_INTERVAL_TWO
    constexpr uint32_t kPresentIntervalOne = 1;

    std::atomic<uint64_t> s_frames{ 0 }, s_noStep{ 0 }, s_multiStep{ 0 }, s_snapped{ 0 };
    std::atomic<int64_t> s_pictureClock{ 0 };  // R, 48.16 ms
    uint32_t s_stepsSincePicture = 0;          // main thread only

    // 60 fps pictures in the levels: the setting, while the guest vblank
    // runs at the display's 60 (video/frame_rate.h). With Frame Rate at 30
    // (one guest vblank every other refresh) interval ONE already gives 30.
    bool OneVblankPictures()
    {
        return video::FrameRate() == 30 || settings::GetInt(settings::Id::GameplayFrameRate) == 60;
    }

    float LoadFloat(uint8_t* base, uint32_t address)
    {
        uint32_t bits = PPC_LOAD_U32(address);
        float f;
        std::memcpy(&f, &bits, 4);
        return f;
    }

    // The picture step for this many 60 Hz vblanks, as the game works it
    // out (sub_825548A8) (single precision: fdivs, fmuls 1000, fctiwz; the fraction * 65536
    // by fctidz), so the original 2 gives the game's own value bit for bit.
    uint64_t PictureStep(uint32_t vblanks, float hz)
    {
        float ms = float(vblanks) / hz * 1000.0f;
        int32_t whole = int32_t(ms);
        int64_t frac = int64_t((ms - float(whole)) * 65536.0f);
        return (uint64_t(int64_t(whole)) << 16) | uint64_t(frac);
    }
}

// D3D's SetRenderState(D3DRS_PRESENTINTERVAL) (stw r4,13596(r3)). The game's
// present (sub_824D6730) asks for TWO when [0x8299C970] is 2.
PPC_FUNC_IMPL(__imp__sub_823AC3B8);
PPC_FUNC(sub_823AC3B8)
{
    if (ctx.r4.u32 == kPresentIntervalTwo && OneVblankPictures())
        ctx.r4.u64 = kPresentIntervalOne;
    __imp__sub_823AC3B8(ctx, base);
}

// The scheduler (once a main-loop iteration): the levels' picture step set
// to the vblanks wanted before it runs, then what it did counted.
PPC_FUNC_IMPL(__imp__sub_82553EB0);
PPC_FUNC(sub_82553EB0)
{
    if (PPC_LOAD_U32(kVblanksPerPicture) == 2)
    {
        float hz = LoadFloat(base, kRefreshHz);
        if (!(hz > 1.0f))
            hz = 60.0f;
        // In 60 Hz vblanks: Frame Rate 30 makes each guest vblank two.
        const uint32_t vblanks = (OneVblankPictures() ? 1 : 2) * (video::FrameRate() == 30 ? 2 : 1);
        const uint64_t step = PictureStep(vblanks, hz);
        if (const uint64_t was = PPC_LOAD_U64(kPictureStep); was != step)
        {
            PPC_STORE_U64(kPictureStep, step);
            fprintf(stderr, "[frame time] level pictures every %u vblank(s): step %.4f ms (the game's was %.4f)\n",
                vblanks, double(step) / 65536.0, double(was) / 65536.0);
        }
    }

    const int64_t world0 = int64_t(PPC_LOAD_U64(kClockWorld));
    const int64_t picture0 = int64_t(PPC_LOAD_U64(kClockPicture));
    const int64_t pictureStep = int64_t(PPC_LOAD_U64(kPictureStep));
    __imp__sub_82553EB0(ctx, base);
    const int64_t world1 = int64_t(PPC_LOAD_U64(kClockWorld));
    const int64_t picture1 = int64_t(PPC_LOAD_U64(kClockPicture));

    if (world1 != world0)
        s_stepsSincePicture++;
    if (picture1 != picture0)
    {
        s_frames.fetch_add(1, std::memory_order_relaxed);
        if (s_stepsSincePicture == 0)
            s_noStep.fetch_add(1, std::memory_order_relaxed);
        else if (s_stepsSincePicture >= 2)
            s_multiStep.fetch_add(1, std::memory_order_relaxed);
        if (picture1 - picture0 != pictureStep)
            s_snapped.fetch_add(1, std::memory_order_relaxed);  // pulled up: the pictures fell behind
        s_stepsSincePicture = 0;
        s_pictureClock.store(picture1, std::memory_order_relaxed);
    }
}

namespace game
{
    // frames: pictures (picture-clock ticks); noStep: pictures with no world
    // step since the one before (about 7 of 12 at 60 fps, 1 of 6 at 30: the world
    // runs at 25 Hz); multiStep: 2+ steps (the pictures fell a step behind);
    // snapped: the picture clock pulled up to the world's.
    FrameTimeStats GetFrameTimeStats()
    {
        return { s_frames.load(std::memory_order_relaxed), s_noStep.load(std::memory_order_relaxed),
            s_multiStep.load(std::memory_order_relaxed), s_snapped.load(std::memory_order_relaxed) };
    }

    double FrameClockMs()
    {
        return double(s_pictureClock.load(std::memory_order_relaxed)) / 65536.0;
    }
}
