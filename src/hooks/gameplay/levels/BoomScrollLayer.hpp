#pragma once
#include <Geode/modify/BoomScrollLayer.hpp>

class $modify(APBoomScrollLayer, BoomScrollLayer) {
    static void onModify(auto& self) {
        auto hook = self.m_hooks.at("BoomScrollLayer::init");
        geode::Loader::get()->queueInMainThread([hook] {
            (void)hook->disable();
        });
    }

    bool init(cocos2d::CCArray* pages, int offset, bool looped, cocos2d::CCArray* dynamicObjects, DynamicScrollDelegate* delegate);
};
