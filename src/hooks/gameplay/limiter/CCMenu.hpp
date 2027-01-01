#pragma once
#include <Geode/modify/CCMenu.hpp>

class $modify(APCCMenu, cocos2d::CCMenu) {
    void addListenersFor(geode::ZStringView button, std::string page);
};
