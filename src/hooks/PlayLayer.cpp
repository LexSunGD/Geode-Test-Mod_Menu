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

    void update(float dt) {
        PlayLayer::update(dt);

        if (Mod::get()->getSavedValue<bool>("opt_jump_hack", false)) {
            if (m_player1) {
                m_player1->m_isOnGround = true;
            }
            if (m_player2) {
                m_player2->m_isOnGround = true;
            }
        }
    }
};
