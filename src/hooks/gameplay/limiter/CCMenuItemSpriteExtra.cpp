#include "CCMenuItemSpriteExtra.hpp"
#include "archipelago/GlobalState.hpp"
#include "archipelago/events/Connection.hpp"

APCCMenuItemSpriteExtra::Fields::Fields()
    : origFunction(nullptr)
    , apSprite(nullptr) {}

void APCCMenuItemSpriteExtra::apDisable() {
    geode::log::debug("ap disabling button {}", this);
    auto fields = m_fields.self();

    fields->origColor = this->getColor();
    this->setColor({ 120, 120, 120 });

    fields->apSprite = cocos2d::CCSprite::create("ap-logo-med.png"_spr);
    fields->apSprite->setID("ap-logo"_spr);
    fields->apSprite->setZOrder(10);
    this->addChildAtPosition(fields->apSprite, geode::Anchor::Center, { 0.f, 0.f }, { .5f, .5f }, false);

    fields->origFunction = m_pfnSelector;
    geode::cocos::CCMenuItemExt::assignCallback<CCMenuItemSpriteExtra>(this, [this](auto) {
        FLAlertLayer::create(
            "Archipelago",
            fmt::format("You <cr>cannot</c> access <cy>{}</c> during an <co>Archipelago</c>!", m_fields->page),
            "ok"
        )->show();
    });
}

void APCCMenuItemSpriteExtra::apEnable() {
    geode::log::debug("ap enabling button {}", this);
    auto fields = m_fields.self();

    m_pfnSelector = fields->origFunction;
    this->setColor(fields->origColor);

    fields->apSprite->removeFromParent();
    fields->apSprite = nullptr;
}

void APCCMenuItemSpriteExtra::addListeners(std::string page) {
    auto fields = m_fields.self();

    fields->page = std::move(page);

    auto cast = geode::cast::typeinfo_cast<cocos2d::CCRGBAProtocol*>(this->getNormalImage());
    if (cast) cast->setCascadeColorEnabled(true);
    this->setCascadeColorEnabled(true);

    if (GlobalState::get()) this->apDisable();
    this->addEventListener(ConnectedEvent(), [this](auto, auto) { this->apDisable(); });
    this->addEventListener(DisconnectedEvent(), [this] { this->apEnable(); });
}
