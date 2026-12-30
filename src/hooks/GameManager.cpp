#include <Geode/Geode.hpp>
#include <Geode/modify/GameManager.hpp>

using namespace geode::prelude;

class $modify(GlobalGameManager, GameManager) {
    bool isIconUnlocked(int id, IconType type) {
        if (Mod::get()->getSavedValue<bool>("opt_unlock_all_icons", false)) {
            return true;
        }
        return GameManager::isIconUnlocked(id, type);
    }
};
