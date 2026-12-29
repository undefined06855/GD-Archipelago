#include "ConnectionInfoPopup.hpp"
#include "archipelago/events/Connection.hpp"
#include "archipelago/events/Gameplay.hpp"
#include "archipelago/GlobalState.hpp"
#include <asp/iter/std.hpp>

ConnectionInfoPopup* ConnectionInfoPopup::create() {
    auto ret = new ConnectionInfoPopup;
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}

bool ConnectionInfoPopup::init() {
    if (!Popup::init(327.f, 170.f)) return false;

    this->setTitle("Archipelago");
    this->setID("ConnectionInfoPopup"_spr);

    auto disconnectButton = geode::Button::createWithNode(
        ButtonSprite::create("Leave"),
        [this](geode::Button* button) {
            geode::log::debug("disconnecting from popup");
            MessageEvent().send(MessageType::Client, "Disconnected from Archipelago!");
            DisconnectEvent().send();
            this->onClose(nullptr);
        }
    );
    disconnectButton->setID("disconnect-button");
    m_mainLayer->addChildAtPosition(disconnectButton, geode::Anchor::Bottom, { 0.f, 25.f });

    auto infoButton = geode::Button::createWithSpriteFrameName(
        "GJ_infoIcon_001.png",
        [](geode::Button* button) {
            auto state = GlobalState::get();
            if (!state) return;

            // make this better in future
            // FLAlertLayerProtocol* delegate, char const* title, std::string desc, char const* btn1, char const* btn2, float width
            FLAlertLayer::create(
                nullptr,
                "Room Info",
                fmt::format(
                    "<cy>Seed</c>: {}\n"
                    "<cj>Players</c>: {} ({} <cb>players</c>, {} <cb>groups</c>, {} <cb>spectators</c>)\n"
                    "\n<co>Slot ID</c>: {}, <cd>Team</c> {}\n"
                    "<cg>Checked Locations</c>: {}, <cr>Missing locations</c>: {}",
                    state->m_seedName,
                    state->m_players.size(), 0, 0, 0, // TODO:
                    state->m_slot, state->m_team,
                    state->m_checkedLocations.size(), state->m_missingLocations.size()
                ),
                "ok", nullptr, 330.f
            )->show();
        }
    );
    infoButton->setID("info-button");
    m_mainLayer->addChildAtPosition(infoButton, geode::Anchor::TopRight, { -20.f, -20.f });

    // ui layut:
    // room info i button that probably just opens flalertlayer lol
    // progress bar to show percentage of ap completed
    // maybe button to send messages?
    // horizontally scrolling cells with level info in each one? (so much effort...)

    // idk if this would ever occur but just in case make it obvious you've disconnected
    this->addEventListener(DisconnectedEvent(), [this]() {
        auto children = m_mainLayer->getChildren()->shallowCopy()->asExt<cocos2d::CCNode>();
        for (auto child : children) {
            if (child != m_closeBtn && child != m_bgSprite) child->setVisible(false);
        }

        auto grayOutThing = cocos2d::CCLayerColor::create({ 50, 50, 50, 100 });
        grayOutThing->setID("disconnect-highlighter");
        grayOutThing->setContentSize(m_mainLayer->getContentSize() - 40.f);
        grayOutThing->ignoreAnchorPointForPosition(false);
        m_mainLayer->addChildAtPosition(grayOutThing, geode::Anchor::Center);

        auto label = geode::Label::create("Disconnected!", "bigFont.fnt");
        label->setID("disconnect-label");
        label->setScale(.675f);
        m_mainLayer->addChildAtPosition(label, geode::Anchor::Center);
    });

    return true;
}
