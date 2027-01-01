#pragma once
#include <Geode/modify/LevelSelectLayer.hpp>
#include "hooks/HookManager.hpp"

class $modify(APLevelSelectLayer, LevelSelectLayer) {
    AP_MARK_GAMEPLAY_HOOKS() {}
    bool init(int page);
    void updatePageWithObject(cocos2d::CCObject* layer, cocos2d::CCObject* object);
};
