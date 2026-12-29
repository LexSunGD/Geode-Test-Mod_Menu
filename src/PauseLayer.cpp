#include "ui/PauseModMenu.hpp"
#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

namespace {
    std::vector<ModTab> buildModTabs() {
        return {
            {
                "PLAYER",
                {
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
                "PRACTICE",
                {
                    { "opt_auto_check", "AUTO CHECKPOINT", "", true },
                    { "opt_hide_lines", "HIDE LINES", "Ejemplo de info.", false }
                }
            },
            { "EDITOR", {} },
            { "AUDIO", {} },
            { "OTHER", {} }
        };
    }
}

class $modify(MyPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto spr = CCSprite::createWithSpriteFrameName("GJ_optionsBtn_001.png");
        spr->setScale(0.75f);

        auto btn = CCMenuItemSpriteExtra::create(
            spr, this, menu_selector(MyPauseLayer::onOpenPauseModMenu)
        );
        btn->setID("pause-mod-menu-btn"_spr);

        if (auto menu = this->getChildByID("right-button-menu")) {
            menu->addChild(btn);
            menu->updateLayout();
        } else {
            auto fallbackMenu = CCMenu::create();
            fallbackMenu->setPosition({45.f, 45.f});
            fallbackMenu->addChild(btn);
            this->addChild(fallbackMenu);
        }
    }

    void onOpenPauseModMenu(CCObject*) {
        if (auto popup = PauseModMenu::create(buildModTabs())) {
            popup->show();
        }
    }
};
