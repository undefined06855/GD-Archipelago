#include "LevelInfoManager.hpp"
#include <asp/iter/std.hpp>
#include <asp/iter/Split.hpp>

LevelInfoManager& LevelInfoManager::get() {
    static LevelInfoManager instance;
    return instance;
}

void LevelInfoManager::fetchBasicLevelInfo(int id) {
    m_queuedInfoIDs.push_back(id);

    // wait a frame for other fetches to be sent so they can all be batched in one request
    static bool waiting = false;
    if (!waiting) {
        waiting = true;
        geode::Loader::get()->queueInMainThread([this] {
            auto glm = GameLevelManager::get();
            glm->m_levelManagerDelegate = this;
            geode::log::debug("fetching {}", m_queuedInfoIDs);
            glm->getOnlineLevels(GJSearchObject::create(
                SearchType::MapPackOnClick,
                asp::iter::from(m_queuedInfoIDs).join(",")
            ));

            m_queuedInfoIDs.clear();
            waiting = false;
        });
    }
}

void LevelInfoManager::loadLevelsFinished(cocos2d::CCArray* levels, char const* key) { this->fetchBasicLevelInfoDone(levels); }
void LevelInfoManager::loadLevelsFailed(char const* key) { this->fetchBasicLevelInfoFailed(); }
void LevelInfoManager::loadLevelsFinished(cocos2d::CCArray* levels, char const* key, int type) { this->fetchBasicLevelInfoDone(levels); }
void LevelInfoManager::loadLevelsFailed(char const* key, int type) { this->fetchBasicLevelInfoFailed(); }
void LevelInfoManager::setupPageInfo(std::string info, char const* key) {}

void LevelInfoManager::fetchBasicLevelInfoDone(cocos2d::CCArray* levels) {
    geode::log::debug("Loading levels finished");
    for (auto level : levels->asExt<GJGameLevel*>()) {
        BasicLevelInfoEvent(level->m_levelID).send(level);
    }

    auto glm = GameLevelManager::get();
    if (glm->m_levelManagerDelegate == this) {
        GameLevelManager::get()->m_levelManagerDelegate = nullptr;
    }
}

void LevelInfoManager::fetchBasicLevelInfoFailed() {
    geode::log::warn("Basic level info fetching failed!");
    BasicLevelInfoErrorEvent().send();

    auto glm = GameLevelManager::get();
    if (glm->m_levelManagerDelegate == this) {
        GameLevelManager::get()->m_levelManagerDelegate = nullptr;
    }
}

void LevelInfoManager::fetchFullLevelInfo(int id) {
    auto glm = GameLevelManager::get();
    if (glm->hasDownloadedLevel(id)) {
        geode::log::debug("has downloaded level for level {}!", id);
        FullLevelInfoEvent(id).send(glm->getSavedLevel(id));
        return;
    }

    geode::log::debug("no downloaded level for level {}, downloading", id);
    m_queuedInfoIDs.push_back(id);
    if (m_queuedInfoIDs.size() > 1) {
        this->instantFetchFullLevelInfo(id);
    } else {
        // else, another level is being fetched and this level will be fetched right after
        geode::log::debug("(queued)");
    }
}

void LevelInfoManager::instantFetchFullLevelInfo(int id) {
    geode::log::debug("downloading next level fully, {}", id);
    auto glm = GameLevelManager::get();
    glm->m_levelDownloadDelegate = this;
    glm->downloadLevel(id, false, 0);
}

void LevelInfoManager::levelDownloadFinished(GJGameLevel* level) {
    geode::log::debug("Full level info fetching finished");
    FullLevelInfoEvent(m_queuedFullInfoIDs.front()).send(level);
    this->nextFullLevelInfo();
}

void LevelInfoManager::levelDownloadFailed(int response) {
    geode::log::warn("Full level info fetching failed!");
    FullLevelInfoErrorEvent(m_queuedFullInfoIDs.front()).send(response);
    this->nextFullLevelInfo();
}

void LevelInfoManager::nextFullLevelInfo() {
    auto glm = GameLevelManager::get();

    m_queuedFullInfoIDs.pop_front();
    if (m_queuedFullInfoIDs.size() != 0) {
        // TODO: this might rate limit
        this->instantFetchFullLevelInfo(m_queuedFullInfoIDs.front());
    } else if (glm->m_levelDownloadDelegate == this) {
        glm->m_levelDownloadDelegate = nullptr;
    }
}
