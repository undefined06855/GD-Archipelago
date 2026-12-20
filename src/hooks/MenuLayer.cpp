#include "MenuLayer.hpp"
#include "ui/ConnectPopup.hpp"

bool HookedMenuLayer::init() {
    if (!MenuLayer::init()) return false;

    auto bottomMenu = this->getChildByID("bottom-menu");
    if (!bottomMenu) return true;

    // TODO: pull a globed and change button colour when connected
    auto button = geode::cocos::CCMenuItemExt::createSpriteExtra(
        geode::CircleButtonSprite::createWithSprite("ap-logo-med.png"_spr, 1.f, geode::CircleBaseColor::Blue, geode::CircleBaseSize::MediumAlt),
        [](CCMenuItemSpriteExtra* button) {
            ap::ConnectPopup::create()->show();
        }
    );

    button->setID("game-button"_spr);
    bottomMenu->addChild(button);

    return true;
}
