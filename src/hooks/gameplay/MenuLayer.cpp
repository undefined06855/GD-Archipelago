#include "MenuLayer.hpp"
#include "CCMenu.hpp"

bool APMenuLayer::init() {
    if (!MenuLayer::init()) return false;

    auto mainMenu = geode::cast::modify_cast<APCCMenu*>(this->getChildByID("main-menu"));
    if (mainMenu) {
        mainMenu->addListenersFor("editor-button", "online levels");
    }

    auto bottomMenu = geode::cast::modify_cast<APCCMenu*>(this->getChildByID("bottom-menu"));
    if (bottomMenu) {
        bottomMenu->addListenersFor("dankmeme.globed2/main-menu-button", "Globed");
        bottomMenu->addListenersFor("ninxout.champions/play-btn", "Champions");
    }

    // TODO: are there more mods with buttons that need to be blocked?

    return true;
}
