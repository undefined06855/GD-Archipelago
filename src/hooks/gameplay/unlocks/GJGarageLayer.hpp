#pragma once
#include <Geode/modify/GJGarageLayer.hpp>
#include "hooks/HookManager.hpp"

class $modify(APGJGarageLayer, GJGarageLayer) {
    AP_MARK_GAMEPLAY_HOOKS() {
        (void)self.setHookPriorityAfterPost("GJGarageLayer::init", "capeling.garage-stats-menu");
    }

    bool init();
    void updateStatsForAP();
};
