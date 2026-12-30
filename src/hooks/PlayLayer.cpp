#include "../options/ModOptions.hpp"
#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(ModPlayLayer, PlayLayer) {
    void destroyPlayer(PlayerObject* player, GameObject* object) {
        if (object != m_anticheatSpike && Mod::get()->getSavedValue<bool>("opt_noclip", false)) {
            return;
        }
        PlayLayer::destroyPlayer(player, object);
    }

    void levelComplete() {
        if (isSafeModeActive()) {
            return;
        }
        PlayLayer::levelComplete();
    }
};
