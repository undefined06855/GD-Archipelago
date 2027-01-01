#include <Geode/modify/LevelPage.hpp>
#include "hooks/HookManager.hpp"

class $modify(APLevelPage, LevelPage) {
    AP_MARK_GAMEPLAY_HOOKS() {}
    struct Fields {
        cocos2d::CCNode* loadingSpinner;
    };

    void updateDynamicPage(GJGameLevel* level);
    void onPlay(cocos2d::CCObject* sender);

    void addDebugLabel(GJGameLevel* level);
    void addCustomLevelElements();
};
