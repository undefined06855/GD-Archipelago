#pragma once
#include <Geode/modify/PlayLayer.hpp>
#include "hooks/HookManager.hpp"

class $modify(APPlayLayer, PlayLayer) {
    AP_MARK_GAMEPLAY_HOOKS() {}
    struct Fields {
        float lastDeathlinkSendTime = 0.f;
    };

    bool init(GJGameLevel* level, bool dontCreateObjects);
    void onQuit();

    virtual void destroyPlayer(PlayerObject* player, GameObject* object);
};
