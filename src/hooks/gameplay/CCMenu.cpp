#include "CCMenu.hpp"
#include "CCMenuItemSpriteExtra.hpp"

void APCCMenu::addListenersFor(geode::ZStringView button, std::string page) {
    auto node = geode::cast::typeinfo_cast<CCMenuItemSpriteExtra*>(this->getChildByID(button));
    if (node) {
        geode::cast::modify_cast<APCCMenuItemSpriteExtra*>(node)->addListeners(std::move(page));
    } else {
        geode::log::debug("could not add listeners for {} > {}", this, button);
    }
}
