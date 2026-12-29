// SPDX-License-Identifier: GPL-3.0-or-later
// The picture in a save (320x180, three bytes a pixel, .tmb), as in XC3 and XCX (their *_save_picture.h). main+0x6f7ef0 draws the scene into a
// small texture, but through a second, temporary texture object over the same memory; later main+0x7ae8c0 (object +0x528 is the texture, +0x500
// the pixels) reads it straight from that memory. On the console the GPU wrote it there. Here the drawing went into a Vulkan image that was freed
// with the temporary object, so a save would hold whatever the memory held before.
// The texture gets its image before the drawing, the temporary object shares it, and it is copied into the memory before the game reads it.
#pragma once
#include <atomic>
#include <cstdint>
#include <cstring>

#include "nxrt/abi.h"
#include "nxrt/hooks.h"
#include "nxrt/log.h"
#include "nxrt/nvn.h"

namespace xc1::save_picture {

inline std::atomic<uint64_t> g_drawn[4];   // the last textures drawn that way: only those are copied back
inline std::atomic<unsigned> g_next{0};

inline uint64_t rd(uint64_t a) { uint64_t v; std::memcpy(&v, reinterpret_cast<const void*>(static_cast<uintptr_t>(a)), 8); return v; }
inline uint64_t nvn_of(uint64_t texture) { return texture ? rd(texture + 0x18) : 0; }

// main+0x6f7f68: the texture (x19) has its size, the temporary object is made next.
inline void on_draw(::Ctx* c, uint64_t, void*) {
    const uint64_t t = nvn_of(c->x[19]);
    if (!t || !nxrt::nvn::texture_hold_image(t)) {
        NXLOG_W("xc1", "save picture: no image to draw it into");
        return;
    }
    for (const auto& d : g_drawn) if (d.load() == t) return;
    g_drawn[g_next.fetch_add(1) % 4].store(t);
}

inline int on_read(::Ctx* c, uint64_t, void*) {
    const uint64_t t = nvn_of(rd(c->x[0] + 0x528));
    if (!t) return 0;
    for (const auto& d : g_drawn) {
        if (d.load() != t) continue;
        if (nxrt::nvn::texture_read_back(t)) NXLOG_I("xc1", "save picture: read back");
        else NXLOG_W("xc1", "save picture: could not be read back, it will be black");
        break;
    }
    return 0;
}

inline void install(uint64_t main_base) {
    nxrt::hook_add_inline(main_base + 0x6f7f68, on_draw);
    nxrt::hook_add_entry(main_base + 0x7ae8c0, on_read);
}

}  // namespace xc1::save_picture
