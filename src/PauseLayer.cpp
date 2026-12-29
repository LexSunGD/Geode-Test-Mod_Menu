#include "PauseModMenu.hpp"
#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

namespace {
    std::vector<DummySegment> buildDummySegments() {
        return {
            {
                "PLAYER",
                {
                    { "dummy_auto_jump", "AUTO JUMP", "Opcion de prueba sin efecto.", true },
                    { "dummy_ghost_trail", "GHOST TRAIL", "", false },
                    { "dummy_safe_land", "SAFE LANDING", "Solo cambia el check guardado.", false },
                    { "dummy_fast_respawn", "FAST RESPAWN", "", true },
                    { "dummy_lock_rot", "LOCK ROTATION", "Placeholder visual.", false },
                    { "dummy_mini_aura", "MINI AURA", "", false },
                    { "dummy_wave_pulse", "WAVE PULSE", "", true },
                    { "dummy_coin_radar", "COIN RADAR", "Aun no conectado a PlayLayer.", false },
                    { "dummy_no_shake", "NO SHAKE", "", false },
                    { "dummy_trail_tint", "TRAIL TINT", "", false },
                    // Página 2 del segmento PLAYER (> 10 checks)
                    { "dummy_p2_opt1", "EXTRA CHECK 11", "Segunda pagina automatica.", false },
                    { "dummy_p2_opt2", "EXTRA CHECK 12", "", true }
                }
            },
            {
                "VISUAL",
                {
                    { "dummy_grid_overlay", "GRID OVERLAY", "Muestra/oculta check visual.", true },
                    { "dummy_hitbox_sim", "HITBOX SIM", "", false },
                    { "dummy_dim_bg", "DIM BACKGROUND", "", false }
                }
            },
            {
                "PRACTICE",
                {
                    { "dummy_auto_check", "AUTO CHECKPOINT", "", true },
                    { "dummy_hide_lines", "HIDE LINES", "Ejemplo de info.", false }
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
        if (auto popup = PauseModMenu::create(buildDummySegments())) {
            popup->show();
        }
    }
};
