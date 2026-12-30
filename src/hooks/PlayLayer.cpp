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

    // Evita congelar levelComplete(); en su lugar, si safe mode está activo,
    // marca como práctica o bloquea solo el guardado de estadísticas/récord.
    void showNewBest(bool p0, int p1, int p2, bool p3, bool p4, bool p5) {
        if (isSafeModeActive()) {
            return;
        }
        PlayLayer::showNewBest(p0, p1, p2, p3, p4, p5);
    }
};
