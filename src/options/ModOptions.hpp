#pragma once

#include "../ui/ModMenuPopup.hpp"
#include <vector>

inline std::vector<ModTab> buildModTabs() {
    return {
        {
            "PLAYER",
            {   
                { "opt_safe_mode", "Safe Mode", "Disables level completion.", false },
                { "opt_noclip", "Noclip", "Prevent you from dying.", false },
                { "opt_no_solids", "No Solids", "Deactivates any solid object.", false },
                { "opt_no_spikes", "No Spikes", "Deactivates any hazard object.", false },
                { "opt_disable_portals", "Disable Portals", "Deactivates any portal object.", false },
        
                { "opt_auto_safe_mode", "Auto Safe Mode", "Automatically activates Safe Mode when detects cheats.", true },
                { "opt_jump_hack", "Jump Hack", "Removes the jump limit.", false },
                { "opt_passable_solids", "Passable Solids", "Makes passable any solids blocks.", false },
                { "opt_deadly_solids", "Deadly Solids", "Makes deadly any solid blocks", false },
                { "opt_no_mirror_portal", "No Mirror Portals", "Deactivates any mirror portal.", false },
        
                { "opt_mini_aura", "Mini Aura", "", true },
                { "opt_wave_slide", "Wave Slide", "Makes the wave slide in solid blocks.", false }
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
