#include "ChatOverlay.hpp"
#include "archipelago/events/Gameplay.hpp"

ChatOverlay* ChatOverlay::create() {
    auto ret = new ChatOverlay;
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}

bool ChatOverlay::init() {
    if (!CCNode::init()) return false;

    auto winSize = cocos2d::CCDirector::get()->getWinSize();
    this->setContentSize(winSize);
    this->setPosition({ 5.f, 5.f });
    this->setID("ChatOverlay"_spr);

    this->setLayout(
        geode::SimpleColumnLayout::create()
            ->setGap(5.f)
            ->setMainAxisScaling(geode::AxisScaling::Grow)
            ->setCrossAxisScaling(geode::AxisScaling::Grow)
            ->setMainAxisAlignment(geode::MainAxisAlignment::End)
            ->setCrossAxisAlignment(geode::CrossAxisAlignment::Start)
    );

    this->addEventListener(MessageEvent(), [this](MessageType type, geode::ZStringView message) {
        auto winSize = cocos2d::CCDirector::get()->getWinSize();

        if (message.starts_with("Warning: your client does not support compressed websocket connections")) return; // TODO: lol

        // TODO: make this more readable?
        auto label = geode::Label::create(message, "bigFont.fnt");
        label->setMaxWidth((winSize.width * .6f) / .3f);
        label->setScale(.3f);

        switch (type) {
            case MessageType::Unknown: label->setColor({ 175, 175, 175 }); break;
            case MessageType::Client: label->setColor({ 51, 149, 240 }); break;
            // check global_packets for colour todo, maybe use setRuns in future?
            case MessageType::Server: label->setColor({ 240, 120, 51 }); break;
        }

        label->runAction(cocos2d::CCSequence::create(
            cocos2d::CCDelayTime::create(3.f),
            cocos2d::CCFadeOut::create(2.f),
            geode::cocos::CallFuncExt::create([=, this]() {
                label->removeFromParent();
                this->updateLayout();
            }),
            nullptr
        ));

        this->addChild(label);
        this->updateLayout();
    });

    return true;
}

void ChatOverlay::addToOverlay() {
    auto overlay = geode::OverlayManager::get();
    if (overlay->getChildByType<ChatOverlay>()) return;
    overlay->addChild(this);
}

$on_mod(Loaded) {
    ChatOverlay::create()->addToOverlay();
}

$on_game(TexturesLoaded) {
    ChatOverlay::create()->addToOverlay();
}
