// SPDX-License-Identifier: MIT
// Copyright (c) 2026 sanyokkua and contributors
#include "package.h"

#include <algorithm>
#include <cstring>
#include <fstream>

namespace package
{
namespace
{
constexpr uint32_t MOST_INDEX = 16 << 20, MOST_UNPACKED = 256 << 20;
uint32_t word(const Bytes &d, size_t at) { return (uint32_t)d[at] << 24 | (uint32_t)d[at + 1] << 16 | (uint32_t)d[at + 2] << 8 | d[at + 3]; }
bool is(const Bytes &d, size_t at, const char *tag) { return at + 4 <= d.size() && !memcmp(&d[at], tag, 4); }
bool read(std::ifstream &file, uint64_t at, Bytes &into) { return file.seekg((std::streamoff)at).read((char *)into.data(), (std::streamsize)into.size()).good(); }
std::string text(const Bytes &d, size_t at)
{
    const auto end = std::find(d.begin() + (long)std::min(at, d.size()), d.end(), 0);
    return at < d.size() && end != d.end() ? std::string(d.begin() + (long)at, end) : "";
}
}

Bytes read_from_archive(const std::string &path, const std::string &name)
{
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file) return {};
    const uint64_t length = (uint64_t)file.tellg();
    Bytes head(16);
    if (length < 16 || !read(file, 0, head) || !is(head, 0, "BIGF") || word(head, 12) > std::min<uint64_t>(length, MOST_INDEX)) return {};
    Bytes index(std::max(16u, word(head, 12)));
    if (!read(file, 0, index)) return {};
    size_t at = 16;
    for (uint32_t left = word(head, 8); left && at + 9 <= index.size(); left--)
    {
        const uint32_t offset = word(index, at), size = word(index, at + 4);
        const std::string found = text(index, at + 8);
        if (found.empty()) break;                               // no end, or no name: not an index
        at += 8 + found.size() + 1;
        if (found != name) continue;
        Bytes data(offset <= length && size <= std::min<uint64_t>(length - offset, MOST_UNPACKED) ? size : 0);
        return !data.empty() && read(file, offset, data) ? data : Bytes{};
    }
    return {};
}

Bytes unpacked(const Bytes &data)
{
    if (data.size() < 6 || data[1] != 0xFB || (data[0] != 0x15 && data[0] != 0x10)) return data;
    size_t at = data[0] == 0x15 ? 6 : 5;
    const uint32_t size = data[0] == 0x15 ? word(data, 2) : word(data, 1) & 0xFFFFFF;
    if (size > MOST_UNPACKED) return {};
    Bytes out;
    out.reserve(size);
    // Steps of 1 to 4 bytes: so many bytes as they are, then so many from an earlier place of what was unpacked.
    while (out.size() < size)
    {
        if (at + 4 > data.size() && (at >= data.size() || at + (data[at] < 0x80 ? 2 : data[at] < 0xC0 ? 3 : data[at] < 0xE0 ? 4 : 1) > data.size())) return {};
        const uint32_t a = data[at];
        size_t plain, copied = 0, back = 0;
        if (a < 0x80) plain = a & 3, copied = (a >> 2 & 7) + 3, back = ((a & 0x60) << 3) + data[at + 1] + 1, at += 2;
        else if (a < 0xC0) plain = data[at + 1] >> 6, copied = (a & 0x3F) + 4, back = ((data[at + 1] & 0x3Fu) << 8) + data[at + 2] + 1, at += 3;
        else if (a < 0xE0) plain = a & 3, copied = ((a & 0xC) << 6) + data[at + 3] + 5, back = ((a & 0x10) << 12) + ((uint32_t)data[at + 1] << 8) + data[at + 2] + 1, at += 4;
        else plain = a < 0xFC ? ((a & 0x1F) << 2) + 4 : a & 3, at += 1;
        if (plain > data.size() - at || out.size() + plain + copied > size || (copied && back > out.size() + plain)) return {};
        out.insert(out.end(), data.begin() + (long)at, data.begin() + (long)(at + plain)), at += plain;
        for (; copied; copied--) out.push_back(out[out.size() - back]);
        if (a >= 0xFC) break;
    }
    return out.size() == size ? out : Bytes{};
}

std::vector<Asset> assets(const Bytes &d)
{
    std::vector<Asset> found;
    if (!is(d, 0, "STRM") || !is(d, 8, "AGRP") || !is(d, 16, "GHDR") || d.size() < 24) return found;
    for (uint64_t at = 16ull + word(d, 20); at + 40 <= d.size() && is(d, at, "ASET"); at += word(d, at + 4))
    {
        const uint32_t type = word(d, at + 12), offset = word(d, at + 24), size = word(d, at + 28);
        const std::string whole = text(d, word(d, at + 32));
        if (size && offset < d.size() && size <= d.size() - offset) found.push_back({type, whole.substr(whole.rfind('\\') + 1), offset, size});
        if (word(d, at + 4) < 40) break;
    }
    return found;
}
} // namespace package
