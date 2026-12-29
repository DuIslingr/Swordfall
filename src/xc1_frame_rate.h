// SPDX-License-Identifier: GPL-3.0-or-later
// 90 and 120 fps, picked by the settings menu's frame limit (nxrt/monolith/frame_rate.h). The game moves by the time that passed (its frame step,
// main+0x5480, is the measured time, at most two frames of 30), and so do its materials and effects. What holds it at 60 is
//   main+0x98ba00   the display's refresh period (vtable slot +0xc8 of the graphics object). The frame wait lasts interval x period.
// A few things are done once per frame instead; above 60 fps each is brought back to what it does at 60:
//   main+0x677d18   once per frame, s0 = the frame's length x 30: taken note of
//   main+0x677dc0   the light follows the time of day by a tenth (s4) of the way per frame
//   main+0x44907c, 0x4490f4   a character's counters of frames in which it moves without getting anywhere. A party member may only run while
//                   they are low, so with twice the frames it walked behind.
//   main+0x604f80   (this, step) the menus' buttons: held keys are timed with the step's second number, the game's nominal frame
//
// At any rate, 60 too:
//   main+0x69004c   the light changes to a new place's over some seconds: s0 = 1 / what is left, the part to go in this frame. What is left
//                   counts time and the part counts frames, so shadows swept across the ground after a cut and then crept.
//
// Cutscenes (main+0x5a6220 begins one, main+0x5a6380 ends it) and films play at 60: their cuts are made for it.
//
// Which places these are is known from masagrator/xc1fsr's notes on the Switch 1 version, whose code is not used.
#pragma once
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstring>

#include "nxrt/abi.h"
#include "nxrt/hooks.h"
#include "nxrt/monolith/frame.h"
#include "nxrt/monolith/frame_rate.h"
#include "nxrt/movie_vdec.h"

namespace xc1::frame_rate {
namespace rate = nxrt::monolith::frame_rate;

inline std::atomic<bool> g_cutscene{false}, g_counts{true};
inline std::atomic<float> g_frames{1.0f};       // the frame's length in frames of 1/60 s

inline float f32_at(uint64_t a) { float v; std::memcpy(&v, reinterpret_cast<const void*>(static_cast<uintptr_t>(a)), sizeof v); return v; }

inline int on_period(::Ctx* c, uint64_t, void*) {
    using clock = std::chrono::steady_clock;
    static thread_local clock::time_point next{};
    if (const auto now = clock::now(); now >= next) {       // asked many times per frame
        next = now + std::chrono::milliseconds(4);
        rate::set("xc1", g_cutscene.load(std::memory_order_relaxed) || nxrt::media::is_movie_playing() ? 60 : rate::wanted());
    }
    const float period = 1.0f / static_cast<float>(rate::g_rate.load(std::memory_order_relaxed));
    c->v[0].d[0] = 0;
    c->v[0].d[1] = 0;
    c->v[0].f[0] = period;
#ifdef __linux__        // the frame wait asks again and again: most of what is left is slept here
    const uint32_t from = static_cast<uint32_t>(c->x[30]);
    const float periods = from == 0x97972c ? static_cast<float>(*reinterpret_cast<const int32_t*>(static_cast<uintptr_t>(c->x[21]))) : from == 0x9797b0 ? 2.0f : 0.0f;
    static const bool busy = std::getenv("NXRT_BUSY_WAITS") != nullptr;
    if (const float s = nxrt::monolith::frame::sleep_time(period, periods, c->v[8].f[0]); s > 0.0f && !busy)
        nxrt::monolith::frame::sleep_ns(static_cast<uint64_t>(s * 1e9f));
#endif
    return 1;
}

inline void on_frame(::Ctx* c, uint64_t, void*) {
    static rate::Tick tick;     // the main thread's
    const float frames = c->v[0].f[0] * 2;
    g_frames.store(frames, std::memory_order_relaxed);
    g_counts.store(tick.next(frames), std::memory_order_relaxed);
}
inline void on_time_of_day(::Ctx* c, uint64_t, void*) { c->v[4].f[0] = rate::ease(c->v[4].f[0], f32_at(c->x[19] + 0x3928) * 2); }
inline void on_count(::Ctx* c, uint64_t, void*) {       // w8 = the counter + 1, about to be stored
    if (!g_counts.load(std::memory_order_relaxed)) c->x[8] = static_cast<uint32_t>(c->x[8]) - 1;
}
inline int on_buttons(::Ctx* c, uint64_t, void*) {
    const float r = rate::part_of_60(g_frames.load(std::memory_order_relaxed));
    if (r == 1.0f || rate::g_rate.load(std::memory_order_relaxed) <= 60) return 0;
    static thread_local float step[8];
    std::memcpy(step, reinterpret_cast<const void*>(static_cast<uintptr_t>(c->x[1])), sizeof step);
    step[1] *= r;
    c->x[1] = reinterpret_cast<uint64_t>(step);
    return 0;
}

// The part of the way for this frame: `part` = 1 / what is left, `speed` = the frame's length as the rest counts it.
inline float blend_part(float part, float speed) { return part > 0.0f && part < 1.0f && speed > 0.0f && speed < 1.0f ? part * speed : part; }
inline void on_light(::Ctx* c, uint64_t, void*) { c->v[0].f[0] = blend_part(c->v[0].f[0], f32_at(c->x[20] + 0x38f4)); }

inline int on_cutscene(::Ctx*, uint64_t, void* begins) {
    g_cutscene.store(begins != nullptr, std::memory_order_relaxed);
    return 0;
}

inline void install(uint64_t main_base) {
    nxrt::hook_add_entry(main_base + 0x98ba00, on_period);
    nxrt::hook_add_inline(main_base + 0x677d18, on_frame);
    nxrt::hook_add_inline(main_base + 0x677dc0, on_time_of_day);
    for (const uint32_t at : {0x44907cu, 0x4490f4u}) nxrt::hook_add_inline(main_base + at, on_count);
    nxrt::hook_add_entry(main_base + 0x604f80, on_buttons);
    nxrt::hook_add_inline(main_base + 0x69004c, on_light);
    static char begins;
    nxrt::hook_add_entry(main_base + 0x5a6220, on_cutscene, &begins);
    nxrt::hook_add_entry(main_base + 0x5a6380, on_cutscene);
}

}  // namespace xc1::frame_rate
