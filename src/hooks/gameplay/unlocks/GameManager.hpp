#pragma once
#include <Geode/modify/GameManager.hpp>
#include <Geode/binding/GameManager.hpp>
#include "hooks/HookManager.hpp"

class $modify(APGameManager, GameManager) {
    AP_MARK_GAMEPLAY_HOOKS() {}

    bool isColorUnlocked(int id, UnlockType type);
    bool isIconUnlocked(int id, IconType type);
};
