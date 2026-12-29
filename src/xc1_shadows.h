// SPDX-License-Identifier: GPL-3.0-or-later
// The sun's shadow maps (nxrt/monolith/shadows.h). One map of 2048 and two of 1024 for each of nine frames, about 0.2 GB: 1.5x adds 0.27, 2x 0.65.
#pragma once
#include "nxrt/monolith/shadows.h"

namespace xc1::shadows {
inline constexpr nxrt::monolith::shadows::Place kPlaces[] = {
    {0x6f9b08, 2, 3, true}, {0x6f9b44, 2, 3, true},   // the memory of the maps of 1024 and of 2048
    {0x6efef8, 9, 0, false}, {0x6effe8, 9, 0, false}, {0x6f00e4, 9, 0, false},   // the size a scene asks for
};
inline void install(uint64_t main_base) { nxrt::monolith::shadows::install(main_base, "xc1", kPlaces, 2048, 2); }
inline constexpr nxrt::play::GameChoice kRow = nxrt::monolith::shadows::row(
    "xc1", 3,
    "太阳阴影的精细程度是游戏原本的几倍，边缘更清晰、更稳定。1.5 倍约多用 0.3 GB 内存和显存，2 倍约 0.65 GB。下次启动游戏时生效。",
    "How many times finer than in the original the sun's shadows are, with sharper and steadier edges. 1.5x takes about 0.3 GB more memory, also on the graphics card, 2x about 0.65 GB. Applies the next time the game starts.");
}  // namespace xc1::shadows
