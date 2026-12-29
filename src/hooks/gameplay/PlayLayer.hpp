#pragma once
#include <Geode/modify/PlayLayer.hpp>
#include "hooks/HookManager.hpp"

class $modify(APPlayLayer, PlayLayer) {
    AP_MARK_GAMEPLAY_HOOKS();
    bool init(GJGameLevel* level, bool dontCreateObjects);
};
