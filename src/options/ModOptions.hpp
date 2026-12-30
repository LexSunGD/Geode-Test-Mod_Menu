#pragma once

#include "../ui/ModMenuPopup.hpp"
#include <vector>

inline std::vector<ModTab> buildModTabs() {
    return {
        {
            "PLAYER",
            {
                { "opt_safe_mode", "SAFE MODE", "Safe Mode.", false },
                { "opt_noclip", "NOCLIP", "Evita morir por colisiones en PlayLayer.", false },
                { "opt_ghost_trail", "GHOST TRAIL", "", false },
                { "opt_safe_land", "SAFE LANDING", "Solo cambia el check guardado.", false },
                { "opt_fast_respawn", "FAST RESPAWN", "", true },
                { "opt_lock_rot", "LOCK ROTATION", "Placeholder visual.", false },
                { "opt_mini_aura", "MINI AURA", "", false },
                { "opt_wave_pulse", "WAVE PULSE", "", true },
                { "opt_coin_radar", "COIN RADAR", "Aun no conectado a PlayLayer.", false },
                { "opt_no_shake", "NO SHAKE", "", false },
                { "opt_trail_tint", "TRAIL TINT", "", false },
                { "opt_extra_11", "EXTRA CHECK 11", "Segunda pagina automatica.", false },
                { "opt_extra_12", "EXTRA CHECK 12", "", true }
            }
        },
        {
            "VISUAL",
            {
                { "opt_grid_overlay", "GRID OVERLAY", "Muestra/oculta check visual.", true },
                { "opt_hitbox_sim", "HITBOX SIM", "", false },
                { "opt_dim_bg", "DIM BACKGROUND", "", false }
            }
        },
        {
            "BYPASS",
            {
                { "opt_unlock_all_icons", "UNLOCK ALL ICONS", "", true },
                { "opt_unlock_all_colors", "UNLOCK ALL COLORS", "ñ", false }
            }
        },
        { "EDITOR", {} },
        { "AUDIO", {} },
        { "OTHER", {} }
    };
}
