#include "LevelPage.hpp"
#include "gameplay/LevelInfoManager.hpp"

// note that unlike vanilla, we have one APLevelPage per level and no dynamic objects

void APLevelPage::updateDynamicPage(GJGameLevel* level) {
    auto fields = m_fields.self();
    this->addDebugLabel(level);

    // if this is a downloaded level from the event, remove loading spinner, set user flag, update everything
    if (level->getUserFlag("is-downloaded-level"_spr)) {
        if (this->getUserFlag("downloaded-online"_spr)) return; // idk this fires twice for some reason
        this->setUserFlag("downloaded-online"_spr);
        geode::log::debug("online data for level {} has been downloaded", level->m_levelID);
        fields->loadingSpinner->setVisible(false);
        LevelPage::updateDynamicPage(level);
        return;
    }

    // this is not a downloaded level, is this a normal vanilla level? if so, just load normally and set nothing
    auto apIDData = static_cast<cocos2d::CCInteger*>(level->getUserObject("ap-id"_spr));
    if (!apIDData) {
        this->setUserFlag("is-normal-level"_spr);
        geode::log::debug("no ap data for level {}", level->m_levelID);
        LevelPage::updateDynamicPage(level);
        return;
    }

    // this is a non-vanilla level, which has not been downloaded yet, add loading spinner and events and fetch
    fields->loadingSpinner = geode::LoadingSpinner::create(80.f);
    fields->loadingSpinner->setID("loading-spinner"_spr);
    this->addChildAtPosition(fields->loadingSpinner, geode::Anchor::Center, { 0.f, 0.f }, { .5f, .5f }, false);

    // when we've downloaded a level, refresh the dynamic page
    this->addEventListener(BasicLevelInfoEvent(level->m_levelID), [this](GJGameLevel* level) {
        level->setUserFlag("is-downloaded-level"_spr);
        this->updateDynamicPage(level);
        this->addCustomLevelElements();
    });

    this->addEventListener(BasicLevelInfoErrorEvent(), [this]() {
        m_nameLabel->setString("Error when downloading!");
    });

    LevelInfoManager::get().fetchBasicLevelInfo(level->m_levelID);
}

void APLevelPage::addDebugLabel(GJGameLevel* level) {
    auto apIDData = static_cast<cocos2d::CCInteger*>(level->getUserObject("ap-id"_spr));

    auto existingLabelCount = 0;
    for (auto child : this->getChildrenExt()) {
        if (child->getID() == "debug-label"_spr) existingLabelCount++;
    }

    auto debugText = fmt::format(R"(
        levelID: {}
        apID: {}
        normal level: {}
        downloaded level: {}, (this)
    )", level->m_levelID, apIDData ? fmt::to_string(apIDData->getValue()) : "(none)", this->getUserFlag("is-normal-level"_spr), level->getUserFlag("is-downloaded-level"_spr));

    auto debugLabel = geode::Label::create(debugText, "chatFont.fnt");
    debugLabel->setID("debug-label"_spr);
    debugLabel->setScale(.575f);
    debugLabel->setPosition(cocos2d::CCPoint{ 103.f, 257.f - 50.f*existingLabelCount });
    this->addChild(debugLabel);
}

void APLevelPage::addCustomLevelElements() {
    auto creatorLabel = geode::Label::create(m_level->m_creatorName, "bigFont.fnt");
    creatorLabel->setID("level-creator"_spr);
    creatorLabel->setScale(.6f);

}

void APLevelPage::onPlay(cocos2d::CCObject* sender) {
    if (this->getUserFlag("is-normal-level"_spr)) {
        geode::log::debug("playing normal level");
        LevelPage::onPlay(sender);
        return;
    }

    if (!this->getUserFlag("downloaded-online"_spr)) {
        geode::log::debug("playing level not downloaded yet");
        return;
    }

    // TODO: load online levels....
}
