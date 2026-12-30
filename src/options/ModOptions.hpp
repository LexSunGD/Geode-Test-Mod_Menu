#pragma once

#include "../ui/ModMenuPopup.hpp"
#include <Geode/Geode.hpp>
#include <vector>

inline std::vector<ModTab> buildModTabs() {
    return {
        {
            "PLAYER",
            {
                // id, name, info, defaultState, isCheat
                { "opt_safe_mode", "Safe Mode", "Disables level completion.", false, false },
                { "opt_noclip", "Noclip", "Prevent you from dying.", false, true },
                { "opt_no_solids", "No Solids", "Deactivates any solid object.", false, true },
                { "opt_no_spikes", "No Spikes", "Deactivates any hazard object.", false, true },
                { "opt_disable_portals", "Disable Portals", "Deactivates any portal object.", false, true },

                { "opt_auto_safe_mode", "Auto Safe Mode", "Automatically activates Safe Mode when detects cheats.", true, false },
                { "opt_jump_hack", "Jump Hack", "Removes the jump limit.", false, true },
                { "opt_passable_solids", "Passable Solids", "Makes passable any solids blocks.", false, true },
                { "opt_deadly_solids", "Deadly Solids", "Makes deadly any solid blocks", false, true },
                { "opt_no_mirror_portal", "No Mirror Portals", "Deactivates any mirror portal.", false, true },

                { "opt_mini_aura", "Mini Aura", "", true, false },
                { "opt_wave_slide", "Wave Slide", "Makes the wave slide in solid blocks.", false, true }
            }
        },
        {
            "VISUAL",
            {
                { "opt_grid_overlay", "GRID OVERLAY", "Muestra/oculta check visual.", true, false },
                { "opt_hitbox_sim", "HITBOX SIM", "", false, false },
                { "opt_dim_bg", "DIM BACKGROUND", "", false, false }
            }
        },
        {
            "BYPASS",
            {
                { "opt_unlock_all_icons", "UNLOCK ALL ICONS", "", true, false },
                { "opt_unlock_all_colors", "UNLOCK ALL COLORS", "ñ", false, false }
            }
        },
        { "EDITOR", {} },
        { "AUDIO", {} },
        { "OTHER", {} }
    };
}

inline bool isAnyCheatActive() {
    auto* mod = geode::Mod::get();
    const auto tabs = buildModTabs();
    for (const auto& tab : tabs) {
        for (const auto& opt : tab.options) {
            if (!opt.isCheat) {
                continue;
            }
            if (mod->getSavedValue<bool>(opt.id, opt.defaultState)) {
                return true;
            }
        }
    }
    return false;
}

inline bool isSafeModeActive() {
    auto* mod = geode::Mod::get();
    bool manualSafe = mod->getSavedValue<bool>("opt_safe_mode", false);
    if (manualSafe) {
        return true;
    }
    bool autoSafe = mod->getSavedValue<bool>("opt_auto_safe_mode", true);
    return autoSafe && isAnyCheatActive();
}
