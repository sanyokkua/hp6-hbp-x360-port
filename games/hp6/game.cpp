// SPDX-License-Identifier: MIT
// Copyright (c) 2026 sanyokkua and contributors
// Harry Potter and the Half-Blood Prince: what the shared host and settings menu (engine/x360/host/host.h, overlay/overlay_options.h) ask of the game.
// Proof of each settings row: docs/settings-audit-hp6.md.
#include <cstring>
#include "host/host.h"
#include "hp6.h"
#include "overlay.h"

// The game's own picture. TODO(port): measured in the running game; the best smooth Resolution Scale: 0 until it is measured.
static constexpr int WIDTH = 1280, HEIGHT = 720, SMOOTH_SCALE = 0;

const HostGame host_game = {"Harry Potter and the Half-Blood Prince", nullptr};

// The keys are those of version 0.1.2. What each control does: the game's own list of button names for its hints (game/localised of data.big).
static const OverlayControl CONTROLS[] = {
    {ov::X3_A, "A: use, pick up, choose", "Space", nullptr},
    {ov::X3_B, "B: back", "Backspace", nullptr},
    {ov::X3_X, "X: talk, skip a line", "Left Shift", nullptr},
    {ov::X3_Y, "Y: wand out, wand away", "Left Ctrl", nullptr},
    {ov::X3_LB, "Left bumper: previous", "Q", nullptr},
    {ov::X3_RB, "Right bumper: next", "E", nullptr},
    {ov::X3_LT, "Left trigger: run, dodge left", "S", nullptr},
    {ov::X3_RT, "Right trigger: dodge right", "W", nullptr},
    {ov::X3_START, "Start: pause", "Return", nullptr},
    {ov::X3_BACK, "Back: map", "Escape", nullptr},
    {ov::X3_LCLICK, "Left stick click", "Z", nullptr},
    {ov::X3_RCLICK, "Right stick click", "C", nullptr},
    {ov::X3_UP, "D-pad up", "Up", nullptr},
    {ov::X3_DOWN, "D-pad down", "Down", nullptr},
    {ov::X3_LEFT, "D-pad left", "Left", nullptr},
    {ov::X3_RIGHT, "D-pad right", "Right", nullptr},
    {ov::X3_LSTICK_X, "Left stick: walk, fly", "D|Right", "A|Left"},
    {ov::X3_LSTICK_Y, "Left stick: walk, fly", "Up", "Down"},
    {ov::X3_RSTICK_X, "Right stick: wand, spells", ";", "K"},
    {ov::X3_RSTICK_Y, "Right stick: wand, spells", "O", "L"},
};

static void paths(OverlayPaths *out)
{
    out->game = player().game.c_str(), out->saves = player().saves.c_str(), out->logs = player().logs.c_str();
}
static const OverlayGameInfo INFO = {"Harry Potter and the Half-Blood Prince", "Xbox 360", OV_PAD_X360, paths, 0};

static const char *const ABOUT[] = {
    "Translated with XenonRecomp (hedge-dev, MIT). Sound decoded by FFmpeg (LGPL). Full credits: the README.",
    "Not affiliated with the game's developers or publishers or with Microsoft.",
    nullptr,
};

// ---- the port's own row ----
static const char *const RATES[] = {"30 (Original)", "60"}, *const RATE_VALUES[] = {"30", "60"};
std::atomic<int> hp6_level_refreshes{2};
static void set_rate(int choice, int) { hp6_level_refreshes = choice ? 1 : 2; }      // hooks.cpp tells the host; films have a rate of their own
static const OverlayRow FRAME_RATE = {
    OV_GRAPHICS, "Frame rate", "Frame Rate", "Sets how many pictures the game draws each second in levels and menus. The game runs at the same speed; films stay as they are.",
    "60: twice as many pictures, smoother walking, flying and camera.", "60 needs about twice the graphics power.", RATES, 2, 0, 0, 0,
    OVERLAY_PREFIX "_FRAME_RATE", RATE_VALUES, set_rate, 0, 0, 0, 0, 0};

extern "C" {
const OverlayRow *overlay_game_rows(int *count)
{
    static const std::vector<OverlayRow> rows = [] {
        std::vector<OverlayRow> r = host_rows(WIDTH, HEIGHT, SMOOTH_SCALE);
        for (OverlayRow &row : r)
        {
            const auto is = [&](const char *label) { return !strcmp(row.label, label); };
            if (is("Keyboard as Controller")) row.def = 2;      // as in 0.1.2: keyboard and controller are one player
            else if (is("Anti-Aliasing"))                       // the game's own scene has 2 samples and the shared code never takes more: no 4x
                row.n = 2, row.what = "Smooths the stair steps on edges when Resolution Scale is 3x or more. At 1x and 2x the picture always has the console's 2x.",
                row.see = "Calmer edges on windows, railings and roofs. Original: none from 3x on, where the finer picture does that work.",
                row.risk = "Costs graphics power and memory at high scales. Needs a restart.";
            else if (is("Anisotropic Filtering"))
                row.what = "Keeps floors and walls sharp when you see them at a slant.", row.see = "Clearer floors and lawns far ahead. Original: as the game asks.";
            else if (is("Master Volume")) row.see = "Music, effects and voices all change together.";
            else if (is("Stick Dead Zone")) row.risk = "Too high makes walking and the wand feel slow.";
        }
        for (size_t i = 0; i < r.size(); i++)
            if (r[i].group && !strcmp(r[i].group, "Frame rate"))
            {
                r[i].group = nullptr;
                r.insert(r.begin() + (long)i, FRAME_RATE);
                break;
            }
        return r;
    }();
    *count = (int)rows.size();
    return rows.data();
}
const OverlayGameInfo *overlay_game_info(void) { return &INFO; }
const OverlayControl *overlay_game_controls(int *count) { *count = sizeof CONTROLS / sizeof CONTROLS[0]; return CONTROLS; }
const char *const *overlay_game_about(void) { return ABOUT; }
}
