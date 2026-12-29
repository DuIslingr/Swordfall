// SPDX-License-Identifier: GPL-3.0-or-later
// Where this game asks how far away something is and which effects its picture has (nxrt/monolith/picture.h has the settings and what each
// kind of place does).
#pragma once
#include "nxrt/monolith/picture.h"

namespace xc1::picture {
using nxrt::monolith::picture::Kind;
inline constexpr nxrt::monolith::picture::Place kPlaces[] = {
    {0x6bae30, Kind::Squared1}, {0x6bc150, Kind::Squared1}, {0x73e710, Kind::Squared1}, {0x73e86c, Kind::Squared1}, {0x73f804, Kind::Squared1}, {0x740a80, Kind::Squared1}, {0x740c88, Kind::Squared1},   // scenery
    {0x6bb5bc, Kind::Sum10}, {0x6bc338, Kind::Sum10},   // scenery
    {0x6bf064, Kind::Sum21},   // scenery
    {0x6b1ab8, Kind::Area0},   // characters, enemies and objects
    {0x6b0504, Kind::Area0},   // whether the textures of something this small are loaded
    {0x6f221c, Kind::BlurX8}, {0x6ef694, Kind::BlurX8},   // motion blur: the update, then the flag for the shaders
    {0x6f2230, Kind::FieldX9}, {0x6f2238, Kind::FieldX9},   // depth of field: the scene, then a menu
    {0x6d33dc, Kind::OutlineS0},   // outlines
};
inline void install(uint64_t main_base) { nxrt::monolith::picture::install(main_base, "xc1", kPlaces); }
}  // namespace xc1::picture
