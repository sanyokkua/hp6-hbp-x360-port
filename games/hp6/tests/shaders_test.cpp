// SPDX-License-Identifier: MIT
// Copyright (c) 2026 sanyokkua and contributors
#include "../package.h"
#include "../shader_names.h"
#include <algorithm>
#include <cstdio>
#include <fstream>

static int failed;
#define CHECK(what) ((what) ? (void)0 : (void)(printf("FAIL line %d: %s\n", __LINE__, #what), failed++))
using package::Bytes;
static void put(Bytes &d, uint32_t v) { for (int s = 24; s >= 0; s -= 8) d.push_back((uint8_t)(v >> s)); }
static void put(Bytes &d, const std::string &s) { d.insert(d.end(), s.begin(), s.end()); }

int main(int argc, char **argv)
{
    // Pairs seen in the first runs. The first is the one a name says; a world material without a light map is also drawn on things that move.
    const auto one = [](const char *name) { const auto v = vertex_shaders_of(name); return v.empty() ? ~0u : v[0]; };
    using Numbers = std::vector<uint32_t>;
    CHECK(vertex_shaders_of("WORLD-----MN-sAV--.psb") == Numbers({396, 140}) && vertex_shaders_of("WORLD-----------F-.psb") == Numbers({266, 10}));       // the clubs
    CHECK(vertex_shaders_of("WORLD---L-MN-s--F-.psb") == Numbers({426}) && vertex_shaders_of("SKIN-----MNf----S.psb") == Numbers({137, 393}));
    CHECK(vertex_shaders_of("HAIR--------sA-FS.psb") == Numbers({11, 139, 267, 395}) && vertex_shaders_of("HAIR-----MNfsA--S.psb") == Numbers({137, 393}));       // the duel
    CHECK(vertex_shaders_of("CLOTH-----MN-s-VF-.psb") == Numbers({142, 398}) && vertex_shaders_of("CLOTH-----MN----FS.psb") == Numbers({139, 395}));       // cloth without bones
    const Numbers any = shapes();
    CHECK(any.size() == 32 && vertex_shaders_of("shadertype_ShadowMap.psb") == any);
    for (uint32_t seen : {4, 12, 20, 260, 276, 308}) CHECK(std::find(any.begin(), any.end(), seen) != any.end());       // shadows, cut-out things, marks
    CHECK(moves("WORLD-----MN-sAV--.psb", 140) && !moves("WORLD-----MN-sAV--.psb", 396) && !moves("SKIN-----MNf----S.psb", 137));
    CHECK(cut_out("WORLD---------AV--.psb") && cut_out("HAIR--------sA-FS.psb") && !cut_out("BASE-----------FS.psb") && !cut_out("HAIR-----MN----FS.psb"));
    CHECK(one("BASE---------A---.psb") == 8 && one("BASE----R--f---FS.psb") == 11 && one("SKIN-----MNf----S.psb") == 137);
    CHECK(one("HAIR----OMNfsA-FS.psb") == 155 && one("FOLIAGE------N-sAVF-.psb") == 398 && one("WORLDmnBL-MN-s-VF-.psb") == 446);
    CHECK(one("WORLD---L-MN-s--F-.psb") == 426 && one("WORLD---LRMN-s--F-.psb") == 430 && one("WORLD---LRM--s--F-.psb") == 302);
    CHECK(one("WORLD-----MN---V-.psb") == 396 && one("WORLD----RMN-s--FS.psb") == 395 && one("WORLD--BL------VF-.psb") == 318);
    CHECK(kind_of("WORLD---------AV--.psb") == Kind::EFFECT && kind_of("WORLD----R-----VF-.psb") == Kind::MODEL && kind_of("BASE---------A---.psb") == Kind::MODEL);
    CHECK(kind_of("shadertype_ShadowMap.psb") == Kind::SHADOW && kind_of("shadertype_yuv.psb") == Kind::PICTURE && kind_of("VLIT.psb") == Kind::PICTURE_AND_EFFECT);

    // RefPack: 3 bytes as they are, 5 copied from 3 before, the end with one more.
    const Bytes packed = {0x15, 0xFB, 0, 0, 0, 9, 0x0B, 0x02, 'a', 'b', 'c', 0xFD, 'x'};
    const Bytes plain = package::unpacked(packed);
    CHECK(std::string(plain.begin(), plain.end()) == "abcabcabx");
    for (size_t n = 6; n < packed.size(); n++) CHECK(package::unpacked(Bytes(packed.begin(), packed.begin() + (long)n)).empty());       // cut off
    CHECK(package::unpacked({0x15, 0xFB, 0, 0, 0, 5, 0x08, 0x20, 'a', 'b'}).empty());       // copies from before the start
    CHECK(package::unpacked({0x15, 0xFB, 0xFF, 0xFF, 0xFF, 0xFF, 0xFC}).empty() && package::unpacked({1, 2, 3}) == Bytes({1, 2, 3}));

    // A package with one asset, and one that points outside.
    Bytes p;
    put(p, "STRM"), put(p, 200), put(p, "AGRP"), put(p, 192), put(p, "GHDR"), put(p, 20), put(p, 0), put(p, 0), put(p, 0);
    for (uint32_t size : {4u, 4000u}) put(p, "ASET"), put(p, 40), put(p, 7), put(p, 0x7798), put(p, 0), put(p, 0), put(p, 116), put(p, size), put(p, 120), put(p, 0);
    put(p, "data"), put(p, "\\a\\b.psb"), p.push_back(0);
    const auto found = package::assets(p);
    CHECK(found.size() == 1 && found[0].name == "b.psb" && found[0].type == 0x7798 && found[0].offset == 116 && found[0].size == 4);
    for (size_t n = 0; n < p.size(); n++) package::assets(Bytes(p.begin(), p.begin() + (long)n));

    // An archive with two files.
    if (argc > 1)
    {
        Bytes d;
        put(d, "BIGF"), put(d, 0), put(d, 2), put(d, 40), put(d, 40), put(d, 3), put(d, "x/a"), d.push_back(0), put(d, 43), put(d, 50), put(d, "b"), d.push_back(0);
        d.resize(40), put(d, "one"), put(d, "two");
        std::ofstream(argv[1], std::ios::binary).write((const char *)d.data(), (long)d.size());
        CHECK(package::read_from_archive(argv[1], "x/a") == Bytes({'o', 'n', 'e'}));
        CHECK(package::read_from_archive(argv[1], "b").empty() && package::read_from_archive(argv[1], "c").empty() && package::read_from_archive("/nowhere", "b").empty());
    }
    if (!failed) printf("shaders_test: ok\n");
    return failed != 0;
}
