// SPDX-License-Identifier: GPL-3.0-or-later
// Ficha de Xenoblade Chronicles: Definitive Edition (Switch 2 Edition, 2.0.0). main.npdm de 1876 B (formato NS2),
// stack 0x100000, priority 44, core 0: as in the other Monolith games with this SDK.
#include "xc1ns2_game.h"
#include "nxrt/monolith/archives.h"
#include "nxrt/monolith/picture.h"
#include "../xc1_fov.h"
#include "../xc1_wide.h"
#include "../xc1_shadows.h"
#include "nxrt/services.h"

namespace nxrt::games::xc1ns2 {

const game::Info& data_info() {
    static const game::Info info = [] {
        game::Info g;
        g.id = "xc1ns2";
        g.settings_section = "xc1";     // the section of nxrt.ini that holds this port's settings since its first release
        g.title = "Xenoblade Chronicles: Definitive Edition (Switch 2 Edition)";
        g.product = "Xenoblade Chronicles 1 NS2 PC";
        g.short_title = "Xenoblade 1";
        g.program_id = 0x0100FF500E34A000ull;
        g.version = "2.0.0";
        g.main_base = 0x7100000000ull;
        // control.nacp is not in the dump: the game keeps all languages of the original version.
        g.languages = (1u << 0) | (1u << 1) | (1u << 2) | (1u << 3) | (1u << 4) | (1u << 5) | (1u << 7) | (1u << 12) | (1u << 13) |
                      (1u << 14) | (1u << 15) | (1u << 16);
        g.platform = game::Platform::Switch2;
        g.nvn_api_minor = 30;
        g.present_interval_hz = 0;             // the game sets its own pace
        g.max_fps = 120;                       // src/xc1_frame_rate.h
        g.frame_gen_hudless_default = true;
        g.exe_name = "xc1_boot";
        g.setup_exe_name = "xc1_setup";
        g.launcher_ini = "xc1ns2_launcher.ini";
        g.game_ini = "xc1ns2.ini";
        g.shader_pack = "shader_cache.xc1ns2shc";
        g.save_folder = "Xenoblade1NS2RecompPC";
        g.jc2_mouse_default = "";
        // Rows of the settings menu that do nothing here.
        g.menu_hide = game::kHideUltrawide | game::kHidePrompts | game::kHideMouseCamera | game::kHideFpsAbovePace;
        return g;
    }();
    return info;
}

namespace {

void title_defaults(services::TitleProfile& p) {
    p.program_id = data_info().program_id;
    p.program_index = 1;            // main.npdm: the Switch 2 Edition is the second program of its title
    p.name = data_info().title;
    p.display_version = data_info().version;
    p.supported_languages = data_info().languages;
    p.account_save_size = 0x4000000;
    p.account_save_journal = 0x4000000;
    p.device_save_size = 0x4000000;
    p.device_save_journal = 0x4000000;
    p.main_thread_stack = 0x100000;
    p.main_thread_priority = 44;
    p.main_thread_core = 0;
    p.system_resource_size = 0x6000000;        // the value Xenoblade 2 starts with (same SDK)
    p.firmware = "20.0.0";
    p.user_nickname = "Player";
    p.user_uid_hi = 0x0000000000000001ull;
    p.user_uid_lo = 0x5843314e53325263ull;     // "XC1NS2Rc"
}

}  // namespace

const play::GameDefaults& play_defaults() {
    static constexpr monolith::picture::Rows picture = monolith::picture::rows("xc1");
    static constexpr play::GameChoice choices[] = {picture.choices[0], xc1::shadows::kRow, xc1::fov::kRow, xc1::wide::kRow};
    static const play::GameDefaults defaults = {.toggles = picture.toggles, .toggle_count = 4, .choices = choices, .choice_count = 4};
    return defaults;
}

const game::Info& core_info() {
    static const game::Info info = [] {
        game::Info g = data_info();
        g.title_defaults = &title_defaults;
        g.play_defaults = &play_defaults();
        g.movie_video_decoder = true;
        return g;
    }();
    return info;
}

}  // namespace nxrt::games::xc1ns2

void nxrt_register_game_xc1ns2_core() {
    nxrt::game::set_current(&nxrt::games::xc1ns2::core_info());
    nxrt::monolith::install_archives();
}
