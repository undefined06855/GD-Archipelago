#include "BoomScrollLayer.hpp"
#include "archipelago/GlobalState.hpp"

// note that this hook gets enabled from levelselectlayer init so this only runs for levelselectlayer
bool APBoomScrollLayer::init(cocos2d::CCArray* pages, int offset, bool looped, cocos2d::CCArray* dynamicObjects, DynamicScrollDelegate* delegate) {
    auto gs = GlobalState::get();
    auto realPages = cocos2d::CCArray::createWithCapacity(gs->m_levels.size());

    // TODO: this sucks and is stupid and breaks and dies and sucks
    for (auto& levelData : gs->m_levels) {
        GJGameLevel* level;

        if (levelData.onlineData.has_value()) {
            level = GJGameLevel::create();
            level->setUserObject("ap-id"_spr, cocos2d::CCInteger::create(levelData.archipelagoID));
            level->m_levelName = levelData.onlineData->name;
            level->m_creatorName = levelData.onlineData->creator;
            level->m_levelID = levelData.onlineData->levelID;
        } else {
            level = GameLevelManager::get()->getMainLevel(levelData.archipelagoID, false);
        }

        if (gs->m_progresses.contains(levelData.archipelagoID)) {
            auto& progressData = gs->m_progresses.at(levelData.archipelagoID);
            level->m_attempts = progressData.attempts;
            level->m_practiceAttempts = progressData.practiceAttempts;
            level->m_jumps = progressData.jumps;
            level->m_normalPercent = progressData.normal;
            level->m_practicePercent = progressData.practice;
        } else {
            level->m_attempts = 0;
            level->m_practiceAttempts = 0;
            level->m_jumps = 0;
            level->m_normalPercent = 0;
            level->m_practicePercent = 0;
        }

        auto page = LevelPage::create(nullptr);
        page->updateDynamicPage(level);
        realPages->addObject(page);
    }

    // we are using one page per dynamic object instead of 3 pages and 22 dynamic objects, so just pass nullptr to
    // dynamic objects array
    return BoomScrollLayer::init(realPages, offset, looped, nullptr, delegate);
}
