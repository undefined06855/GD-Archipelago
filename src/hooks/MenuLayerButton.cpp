#include "MenuLayerButton.hpp"
#include "ui/ConnectPopup.hpp"
#include "ui/ConnectionInfoPopup.hpp"
#include "archipelago/GlobalState.hpp"
#include "archipelago/events/Connection.hpp"

void ButtonMenuLayer::addButton(bool connected) {
    auto bottomMenu = this->getChildByID("bottom-menu");
    if (!bottomMenu) return;

    auto col = connected ? geode::CircleBaseColor::Blue : geode::CircleBaseColor::Green;
    auto button = geode::cocos::CCMenuItemExt::createSpriteExtra(
        geode::CircleButtonSprite::createWithSprite("ap-logo-med.png"_spr, 1.f, col, geode::CircleBaseSize::MediumAlt),
        [](CCMenuItemSpriteExtra* button) {
            if (GlobalState::get()) ConnectionInfoPopup::create()->show();
            else ConnectPopup::create()->show();
        }
    );

    button->setID("game-button"_spr);

    auto existing = bottomMenu->getChildByID("game-button"_spr);
    if (existing) {
        bottomMenu->insertAfter(button, existing);
        existing->removeFromParent();
    } else {
        bottomMenu->addChild(button);
    }

    bottomMenu->updateLayout();
}

bool ButtonMenuLayer::init() {
    if (!MenuLayer::init()) return false;

    this->addButton(GlobalState::get());
    this->addEventListener(ConnectedEvent(), [this](auto, auto) { this->addButton(true); });
    this->addEventListener(DisconnectedEvent(), [this] { this->addButton(false); });

    return true;
}
