// SPDX-License-Identifier: MIT
// Copyright (c) 2026 sanyokkua and contributors
// What this game draws with, for gpu/prepare.h. The pixel shaders are in shaders.rpk of data2.big, each with a name that tells what it does;
// the vertex shaders are one table in the program, by what they do. So the name leads to the vertex shader, and only real pairs are prepared.
#include <algorithm>
#include <fstream>
#include <iterator>

#include "gpu/prepare.h"
#include "package.h"
#include "shader_names.h"
#include "x360.h"

namespace
{
constexpr uint32_t IMAGE = 0x82000000, VERTEX_TABLE = 0x8278D878, SHADER = 0x7798;      // SHADER: an asset's type
constexpr size_t FEWEST_SHADERS = 440;                          // 461 on the USA disc
// Direct3D's own shaders for clearing a target lie in the program without a container.
constexpr uint32_t CLEAR_VERTEX = 0x820026C0, CLEAR_VERTEX_WORDS = 27, CLEAR_PIXEL = 0x82001F50, CLEAR_PIXEL_WORDS = 9;
constexpr uint8_t BYTES = 1, TWO_HALVES = 4;                    // DrawStates::formats: the scene; shadow maps
constexpr uint8_t WITH_DEPTH = 2;                               // DrawStates::depth: a material of the scene is always drawn with a depth surface
constexpr uint8_t SCENE_SAMPLES = 1 | 2;                        // two as on the console; one from 3x on, without the row Anti-Aliasing

// The engine's own table of ways to blend, as RB_BLENDCONTROL and the colours written; read in the function that builds it at the start
// (824BDF28, 26 entries; those that differ in nothing we see are named once). The last three with colour alone were seen in play.
constexpr gpu::DrawPass WAYS[] = {
    {0x00010001, 15, false}, {0x00010001, 8, false}, {0x00010001, 7, false},
    {0x07060706, 15, false}, {0x07060706, 7, false}, {0x07060B0A, 15, false}, {0x07060B0A, 7, false},
    {0x07060106, 15, false}, {0x07060106, 7, false}, {0x0706010A, 15, false}, {0x0706010A, 7, false},
    {0x07060186, 7, false}, {0x0706008A, 7, false}, {0x07060001, 15, false},
    {0x07060607, 15, false}, {0x07060607, 7, false}, {0x07060A0B, 15, false}, {0x07060A0B, 7, false},
    {0x07060408, 15, false}, {0x07060408, 7, false}, {0x07060601, 15, false}, {0x07060601, 7, false}, {0x07060100, 0, false},
    {0x07060121, 15, false}, {0x07060181, 15, false}, {0x07060101, 15, false},
    {0x07060121, 7, false}, {0x07060181, 7, false}, {0x07060101, 7, false},
};
const std::vector<gpu::DrawPass> MODEL_PASSES = {
    {0x00010001, 7, false}, {0x07060706, 7, false}, {0x07060706, 7, true}, {0x07060106, 7, false}, {0x07060106, 7, true},
    {0x07060706, 15, false}, {0x07060106, 15, false}};          // the last two: somebody or something that fades in or out
// VLIT.psb with a mesh's own vertex shader: the depth of what is cut out, and a mark in the alpha channel.
const std::vector<gpu::DrawPass> SHAPE_PASSES = {{0x00010001, 0, true}, {0x00010001, 8, false}, {0x00010001, 8, true}};

uint32_t word(const std::vector<uint8_t> &d, size_t at) { return (uint32_t)d[at] << 24 | (uint32_t)d[at + 1] << 16 | (uint32_t)d[at + 2] << 8 | d[at + 3]; }
std::vector<uint32_t> words(const std::vector<uint8_t> &image, uint32_t address, uint32_t count)
{
    std::vector<uint32_t> code;
    for (uint32_t i = 0; i < count; i++) code.push_back(word(image, address - IMAGE + i * 4));
    return code;
}
}

bool gpu::port_draw_recipe(const std::string &game_dir, const std::string &image_dir, DrawRecipe &recipe, std::string &error)
{
    std::ifstream program(image_dir + "/image.bin", std::ios::binary);
    const std::vector<uint8_t> image{std::istreambuf_iterator<char>(program), {}};
    std::vector<DiscShader> vertex(VERTEX_SHADERS);
    for (uint32_t i = 0; i < VERTEX_SHADERS; i++)
    {
        const size_t entry = VERTEX_TABLE - IMAGE + i * 8;
        const uint32_t at = entry + 8 <= image.size() ? word(image, entry) - IMAGE : ~0u;
        if (at >= image.size() || !read_container(&image[at], std::min<size_t>(image.size() - at, word(image, entry + 4)), vertex[i]) || vertex[i].pixel)
            return error = "the unpacked program has not the shaders it should have", false;
    }
    const package::Bytes shaders = package::unpacked(package::read_from_archive(game_dir + "/data2.big", "shaders.rpk"));

    std::vector<uint32_t> blends;
    std::vector<DrawPass> ways;                                 // each way with the alpha test as well
    for (const DrawPass &way : WAYS)
    {
        if (std::find(blends.begin(), blends.end(), way.blend) == blends.end()) blends.push_back(way.blend);
        ways.push_back(way), ways.push_back({way.blend, way.write_mask, true});
    }
    size_t found = 0, unlike = 0;
    const auto partner = [&](uint32_t index, const DiscShader &pixel) {         // the vertex shader as it is drawn with this pixel shader; empty: that one wants what this one does not give
        const DiscShader drawn = linked(vertex[index], pixel);
        return drawn.code.empty() || drawn.inputs.empty() ? normal_form(drawn.code) : open_form(drawn);
    };
    for (const package::Asset &asset : package::assets(shaders))
    {
        DiscShader pixel;
        if (asset.type != SHADER || !read_container(&shaders[asset.offset], asset.size, pixel) || !pixel.pixel) continue;
        found++;
        if (asset.name == "VLIT.psb")
            for (uint32_t index : shapes())
                if (std::vector<uint32_t> code = partner(index, pixel); !code.empty())
                    recipe.pairs.push_back({.vertex = std::move(code), .pixel = pixel.code, .generated = pixel.generated, .states = {.samples = SCENE_SAMPLES, .formats = BYTES}, .passes = SHAPE_PASSES});
        const Kind kind = kind_of(asset.name);
        for (uint32_t index : vertex_shaders_of(asset.name))
        {
            const std::vector<uint32_t> code = partner(index, pixel);
            if (code.empty()) { unlike++; continue; }
            DrawPair pair{.vertex = code, .pixel = pixel.code, .generated = pixel.generated};
            pair.states.formats = BYTES;
            if (kind == Kind::MODEL || moves(asset.name, index)) pair.passes = MODEL_PASSES, pair.states.samples = SCENE_SAMPLES;
            else if (kind == Kind::EFFECT) pair.passes = ways, pair.states.samples = SCENE_SAMPLES;
            else if (kind == Kind::SHADOW) pair.blends = {WAYS[0].blend}, pair.states = {.samples = 1, .masks = 2, .formats = TWO_HALVES, .alpha_test = false};
            else pair.blends = blends, pair.states = {.samples = 1, .masks = 1 | 2 | 4, .formats = BYTES, .alpha_test = false, .depth_only = false};
            if (kind == Kind::MODEL || kind == Kind::EFFECT)
            {
                pair.states.depth = WITH_DEPTH;
                if (!cut_out(asset.name)) std::erase_if(pair.passes, [](const DrawPass &pass) { return pass.alpha_test; });
            }
            recipe.pairs.push_back(pair);
            if (asset.name == "shadertype_HQDownSample.psb")    // shadow maps are made smaller, too
                pair.blends = {WAYS[0].blend}, pair.states.masks = 2, pair.states.formats = TWO_HALVES, recipe.pairs.push_back(pair);
            if (kind == Kind::PICTURE_AND_EFFECT) pair.blends.clear(), pair.passes = ways, pair.states = {.samples = SCENE_SAMPLES, .formats = BYTES}, recipe.pairs.push_back(std::move(pair));
        }
    }
    if (found < FEWEST_SHADERS) return error = "shaders.rpk of data2.big has not the shaders it should have", false;
    recipe.originals = std::move(vertex);
    for (uint8_t formats : {BYTES, TWO_HALVES})
        recipe.pairs.push_back({.vertex = normal_form(words(image, CLEAR_VERTEX, CLEAR_VERTEX_WORDS)), .pixel = words(image, CLEAR_PIXEL, CLEAR_PIXEL_WORDS), .rectangle = true,
                                .blends = {WAYS[0].blend}, .states = {.formats = formats, .alpha_test = false}});
    x360_log("game", "%zu pixel shaders, %zu pairs, %zu names without a vertex shader that fits", found, recipe.pairs.size(), unlike);
    return true;
}
