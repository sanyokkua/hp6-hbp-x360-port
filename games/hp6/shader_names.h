// SPDX-License-Identifier: MIT
// Copyright (c) 2026 sanyokkua and contributors
// From the name of a pixel shader to the vertex shaders it is drawn with. A name is the kind of material and 13 places, a letter where
// something is on: "WORLD---LRMN-s--F-.psb". The number of a vertex shader is a sum of what it does. The rule was found with the pairs of the
// first runs (menus, films, the Burrow, flying, the clubs) and holds for all of them.
#pragma once
#include <cstdint>
#include <string>
#include <vector>

constexpr uint32_t VERTEX_SHADERS = 512;
enum Vertex : uint32_t { SHADOWED = 1, FOGGED = 2, COLOURED = 4, NORMAL = 8, BLENDED = 16, LIGHTMAP = 32, MORE_UV = 64, BUMPS = 128, STILL = 256 };      // STILL: without bones
enum class Kind { MODEL, EFFECT, SHADOW, PICTURE, PICTURE_AND_EFFECT };        // EFFECT: a plain world material, which particles use as well

inline bool of_world(const std::string &name) { return name.starts_with("WORLD") || name.starts_with("FOLIAGE"); }
inline size_t places_at(const std::string &name)               // where the 13 places begin; 0: not a material
{
    for (const char *kind : {"WORLD", "FOLIAGE", "BASE", "SKIN", "CLOTH", "HAIR"})
        if (name.starts_with(kind)) return std::string(kind).size();
    return 0;
}
inline Kind kind_of(const std::string &name)
{
    if (const size_t at = places_at(name)) return of_world(name) && name.find_first_of("BLRMNO", at) == std::string::npos ? Kind::EFFECT : Kind::MODEL;
    return name == "shadertype_ShadowMap.psb" ? Kind::SHADOW : name == "VLIT.psb" || name == "shadertype_worldshadow.psb" ? Kind::PICTURE_AND_EFFECT : Kind::PICTURE;
}
inline bool cut_out(const std::string &name) { const size_t at = places_at(name); return at && name.find('A', at) != std::string::npos; }      // drawn with the alpha test, too
inline bool moves(const std::string &name, uint32_t vertex) { return of_world(name) && !(vertex & STILL); }      // a world material on a thing with bones: a cauldron, a banner
// What a mesh is drawn with where only its shape and its first texture count: its shadow, a cut-out thing's depth, a mark in the alpha channel. The number
// says what the mesh holds, so every sum of these can come; light, fog and bumps are never in it.
inline std::vector<uint32_t> shapes()
{
    std::vector<uint32_t> all;
    for (uint32_t v = 0; v < VERTEX_SHADERS; v++) if ((v & COLOURED) && !(v & (SHADOWED | FOGGED | BUMPS))) all.push_back(v);
    return all;
}
inline std::vector<uint32_t> vertex_shaders_of(const std::string &name)
{
    const size_t at = places_at(name);
    if (!at)
    {
        if (name == "shadertype_ShadowMap.psb") return shapes();
        if (name == "shadertype_worldshadow.psb") return {STILL | COLOURED, STILL | COLOURED | FOGGED};
        if (name == "shadertype_Bloom.psb") return {STILL | COLOURED, STILL | COLOURED | BLENDED | LIGHTMAP | MORE_UV};
        return {STILL | COLOURED, STILL | COLOURED | FOGGED};
    }
    const std::string places = name.substr(at, name.find('.') - at);
    const auto on = [&](const char *letters) { return places.find_first_of(letters) != std::string::npos; };
    const uint32_t vertex = NORMAL | (on("S") ? SHADOWED : 0u) | (on("F") ? FOGGED : 0u) | (on("V") || (on("L") && on("R")) ? COLOURED : 0u) |
            (on("BO") ? BLENDED : 0u) | (on("L") ? LIGHTMAP : 0u) | (on("N") ? BUMPS : 0u);
    if (name.starts_with("HAIR") && !on("N")) return {vertex, vertex | BUMPS, STILL | vertex, STILL | vertex | BUMPS};       // the same strands, drawn with what their bumps need
    if (of_world(name) && on("L")) return {STILL | vertex};     // light maps belong to what stands still
    if (of_world(name)) return {STILL | vertex, vertex};
    return {vertex, STILL | vertex};                            // cloth and the like are also on things without bones: a curtain
}
