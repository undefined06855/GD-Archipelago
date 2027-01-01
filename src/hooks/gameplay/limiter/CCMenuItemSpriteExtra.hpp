#pragma once
#include <Geode/modify/CCMenuItemSpriteExtra.hpp>

class $modify(APCCMenuItemSpriteExtra, CCMenuItemSpriteExtra) {
    struct Fields {
        Fields();

        cocos2d::SEL_MenuHandler origFunction;
        cocos2d::ccColor3B origColor;

        std::string page;
        cocos2d::CCSprite* apSprite;
    };

    void apDisable();
    void apEnable();

public:
    void addListeners(std::string page);
};
