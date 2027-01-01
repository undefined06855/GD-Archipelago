#include "BoomScrollLayer.hpp"
#include "archipelago/GlobalState.hpp"

// note that this hook gets enabled from levelselectlayer init so this only runs for levelselectlayer
bool APBoomScrollLayer::init(cocos2d::CCArray* pages, int offset, bool looped, cocos2d::CCArray* dynamicObjects, DynamicScrollDelegate* delegate) {
    auto gs = GlobalState::get();
    auto realDynamicObjects = cocos2d::CCArray::createWithCapacity(gs->m_levels.size());
    auto realPages = cocos2d::CCArray::createWithCapacity(gs->m_levels.size());

    // TODO: this sucks and is stupid and breaks and dies and sucks
    for (auto& levelData : gs->m_levels) {
        realPages->addObject(LevelPage::create(nullptr));

        auto level = GJGameLevel::create();

        if (gs->m_progresses.contains(levelData.archipelagoID)) {
            auto& progressData = gs->m_progresses.at(levelData.archipelagoID);
            level->m_attempts = progressData.attempts;
            level->m_practiceAttempts = progressData.practiceAttempts;
            level->m_jumps = progressData.jumps;
            level->m_normalPercent = progressData.normal;
            level->m_practicePercent = progressData.practice;
        }

        if (levelData.onlineData.has_value()) {
            level->m_levelName = levelData.onlineData->name;
            level->m_creatorName = levelData.onlineData->creator;
            level->m_levelID = levelData.onlineData->levelID;
        } else {
            level->m_levelName = levelData.name;
            level->m_creatorName = "RobTop";
            level->m_levelID = levelData.archipelagoID / 10;
            level->m_levelString = GameLevelManager::get()->getMainLevel(levelData.archipelagoID / 10, false)->m_levelString;
        }

        realDynamicObjects->addObject(level);
    }

    if (!BoomScrollLayer::init(realPages, offset, looped, realDynamicObjects, delegate)) return false;


    return true;
}
