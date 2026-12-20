#include "ChatOverlay.hpp"
#include "events/Gameplay.hpp"

ap::ChatOverlay* ap::ChatOverlay::create() {
    auto ret = new ap::ChatOverlay;
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}

bool ap::ChatOverlay::init() {
    if (!CCNode::init()) return false;

    auto winSize = cocos2d::CCDirector::get()->getWinSize();
    this->setContentSize(winSize);
    this->setPosition({ 5.f, 5.f });

    this->setLayout(
        geode::SimpleColumnLayout::create()
            ->setGap(5.f)
            ->setMainAxisScaling(geode::AxisScaling::Grow)
            ->setCrossAxisScaling(geode::AxisScaling::Grow)
            ->setMainAxisAlignment(geode::MainAxisAlignment::End)
            ->setCrossAxisAlignment(geode::CrossAxisAlignment::Start)
    );

    this->addEventListener(ap::MessageEvent(), [this](ap::MessageType type, geode::ZStringView message) {
        auto winSize = cocos2d::CCDirector::get()->getWinSize();

        // TODO: make this more readable?
        auto label = geode::Label::create(message, "bigFont.fnt");
        label->setMaxWidth((winSize.width / 2.f) / .3f);
        label->setScale(.3f);

        switch (type) {
            case MessageType::Unknown: label->setColor({ 175, 175, 175 }); break;
            case MessageType::Client: label->setColor({ 51, 149, 240 }); break;
            // TODO: i think ap messages are coloured? (check global_packets, maybe use setRuns?)
            case MessageType::Server: label->setColor({ 240, 120, 51 }); break;
        }

        label->runAction(cocos2d::CCSequence::create(
            cocos2d::CCDelayTime::create(2.f),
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

void ap::ChatOverlay::addToOverlay() {
    auto overlay = geode::OverlayManager::get();
    if (overlay->getChildByType<ap::ChatOverlay>()) return;
    overlay->addChild(this);
}

$on_mod(Loaded) {
    ap::ChatOverlay::create()->addToOverlay();
}

$on_game(TexturesLoaded) {
    ap::ChatOverlay::create()->addToOverlay();
}
