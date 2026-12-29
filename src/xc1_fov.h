// SPDX-License-Identifier: GPL-3.0-or-later
// Field of view (nxrt/monolith/fov.h): where the player's camera hands on its angle.
#pragma once
#include "nxrt/monolith/fov.h"

namespace xc1::fov {
inline constexpr uint32_t kPlaces[] = {0x58994};
inline void install(uint64_t main_base) { nxrt::monolith::fov::install(main_base, "xc1", kPlaces); }
inline constexpr nxrt::play::GameChoice kRow = nxrt::monolith::fov::row("xc1");
}  // namespace xc1::fov
