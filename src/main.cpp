#include "options/ModOptions.hpp"
#include "ui/ModMenuPopup.hpp"
#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(GlobalMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto spr = CCSprite::createWithSpriteFrameName("GJ_optionsBtn_001.png");
        spr->setScale(0.75f);

        auto btn = CCMenuItemSpriteExtra::create(
            spr, this, menu_selector(GlobalMenuLayer::onOpenModMenu)
        );
        btn->setID("global-mod-menu-btn"_spr);

        if (auto bottomMenu = this->getChildByID("bottom-menu")) {
            bottomMenu->addChild(btn);
            bottomMenu->updateLayout();
        } else {
            auto fallbackMenu = CCMenu::create();
            fallbackMenu->setPosition({45.f, 45.f});
            fallbackMenu->addChild(btn);
            this->addChild(fallbackMenu);
        }

        return true;
    }

    void onOpenModMenu(CCObject*) {
        if (auto popup = ModMenuPopup::create(buildModTabs())) {
            popup->show();
        }
    }
};
