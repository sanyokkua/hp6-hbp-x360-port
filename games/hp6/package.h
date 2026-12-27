// SPDX-License-Identifier: MIT
// Copyright (c) 2026 sanyokkua and contributors
// The game's archives and packages, as far as the port reads them. No size or offset of a file is trusted.
//   <name>.big      "BIGF", size (little endian), number of files, size of the index; per file offset, size, name with a zero
//   an .rpk in it   packed with RefPack (15 FB, size), then "STRM": "ASET" entries of 40 bytes with id, type, offset, size and place of the name
#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace package
{
using Bytes = std::vector<uint8_t>;
struct Asset { uint32_t type; std::string name; uint32_t offset, size; };      // name: what follows the last backslash

Bytes read_from_archive(const std::string &path, const std::string &name);     // empty: not there, or cut off
Bytes unpacked(const Bytes &data);                                             // as it is when it is not packed; empty: broken
std::vector<Asset> assets(const Bytes &package);                               // only those that lie whole inside
} // namespace package
