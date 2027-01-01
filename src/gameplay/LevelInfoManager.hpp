#pragma once

class BasicLevelInfoEvent : public geode::Event<BasicLevelInfoEvent, bool(GJGameLevel* level), void(int id)> {
    using Event::Event;
};

class BasicLevelInfoErrorEvent : public geode::Event<BasicLevelInfoErrorEvent, bool()> {
    using Event::Event;
};

class FullLevelInfoEvent : public geode::Event<FullLevelInfoEvent, bool(GJGameLevel* level), void(int id)> {
    using Event::Event;
};

class FullLevelInfoErrorEvent : public geode::Event<FullLevelInfoErrorEvent, bool(int response), void(int id)> {
    using Event::Event;
};

class LevelInfoManager : public LevelManagerDelegate, LevelDownloadDelegate {
public:
    static LevelInfoManager& get();

    std::vector<int> m_queuedInfoIDs;
    std::deque<int> m_queuedFullInfoIDs;

    void fetchBasicLevelInfo(int id);

    virtual void loadLevelsFinished(cocos2d::CCArray* levels, char const* key);
    virtual void loadLevelsFailed(char const* key);
    virtual void loadLevelsFinished(cocos2d::CCArray* levels, char const* key, int type);
    virtual void loadLevelsFailed(char const* key, int type);
    virtual void setupPageInfo(std::string info, char const* key);

    void fetchBasicLevelInfoDone(cocos2d::CCArray* levels);
    void fetchBasicLevelInfoFailed();

    void fetchFullLevelInfo(int id);
    void instantFetchFullLevelInfo(int id);
    void nextFullLevelInfo();

    virtual void levelDownloadFinished(GJGameLevel* level);
    virtual void levelDownloadFailed(int response);
};
