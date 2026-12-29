#pragma once
#include <Geode/modify/MenuLayer.hpp>

class $modify(ButtonMenuLayer, MenuLayer) {
    bool init();
    void addButton(bool connected);
};
