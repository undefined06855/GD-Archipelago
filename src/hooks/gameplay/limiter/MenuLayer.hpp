#pragma once
#include <Geode/modify/MenuLayer.hpp>

class $modify(APMenuLayer, MenuLayer) {
    static void onModify(auto& self) {
        // to allow disabling buttons from other mods during an AP
        (void)self.setHookPriorityPost("MenuLayer::init", geode::Priority::Late);
    }

    bool init();
};
