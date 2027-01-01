#pragma once
#include <Geode/modify/BoomScrollLayer.hpp>

class $modify(APBoomScrollLayer, BoomScrollLayer) {
    static void onModify(auto& self) {
        (void)self.m_hooks["BoomScrollLayer::init"]->disable();
    }

    bool init(cocos2d::CCArray* pages, int offset, bool looped, cocos2d::CCArray* dynamicObjects, DynamicScrollDelegate* delegate);
};
