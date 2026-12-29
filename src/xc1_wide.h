// SPDX-License-Identifier: GPL-3.0-or-later
// A wider picture (nxrt/monolith/wide.h): where the cameras, the UI's pieces and its masks are worked out.
#pragma once
#include "nxrt/monolith/wide.h"

namespace xc1::wide {
inline constexpr nxrt::monolith::wide::Row kRows[] = {
    {0x79e940, 21, 19}, {0x7a1c48, 20, 19}, {0x7a3928, 0, 20}, {0x7a4728, 0}, {0x7a4888, 0}, {0x7a76d0, 21, 19}, {0x7aeaa8, 21, 19},
};
inline constexpr uint16_t kMatrices[] = {0x510, 0x550};

inline float screen_width(const ::Ctx* c) {   // the UI is x24
    return nxrt::monolith::wide::read<float>(c->x[24] + 0x600);
}
inline constexpr nxrt::monolith::wide::Places kPlaces = {
    .camera = 0x65c9c4, .camera_reg = 2, .culling = 0x99e73c,
    .ui_cameras = 0x7b9a38, .matrices = kMatrices, .matrix_count = 2, .tilted_camera = 0,
    .rows = kRows, .row_count = sizeof kRows / sizeof kRows[0], .picture_file = 0xf8,
    .clip = 0x7ae4c0, .clip_piece = 19, .clip_at = 0x498, .screen_width = screen_width,
    .mask = 0x7ae65c, .mask_at = 0x30, .save_picture = 0x6f8100};
inline void install(uint64_t main_base) { nxrt::monolith::wide::install(main_base, "xc1", kPlaces); }
inline constexpr nxrt::play::GameChoice kRow = nxrt::monolith::wide::row("xc1");
}  // namespace xc1::wide
