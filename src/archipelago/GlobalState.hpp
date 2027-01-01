#pragma once
#include "archipelago/data/structs.hpp"
#include "archipelago/data/packets.hpp"

// this just handles global state and keeps it synced, to do anything you should still be sending the events
class GlobalState : public cocos2d::CCObject {
    geode::ListenerHandle m_dataStorageRetrievedHandle;
    geode::ListenerHandle m_itemsHandle;
    geode::ListenerHandle m_disconnectHandle;
public:
    static GlobalState* get();
    static GlobalState* init(ConnectedPacket connectedPacket, RoomInfoPacket roomInfoPacket);
    void setup(ConnectedPacket connectedPacket, RoomInfoPacket roomInfoPacket);

    int m_team;
    int m_slot;
    std::vector<NetworkPlayer> m_players;
    std::vector<int64_t> m_missingLocations;
    std::vector<int64_t> m_checkedLocations;
    std::vector<APLevel> m_levels;
    std::unordered_map<int, NetworkSlot> m_slotInfo;
    int m_hintPoints;

    int m_hintCost;
    int m_locationCheckPoints;
    std::string m_seedName;

    int m_lastItemIndex;
    std::vector<NetworkItem> m_items;

    std::unordered_map<int, LevelProgress> m_progresses;
    ChosenIcons m_icons;
    Stats m_stats;

    bool m_progressiveUnlock;
    bool m_deathLink;
    int m_deathLinkDeathsRequired;

    int itemCount(int id);
    bool hasItem(int id);

    bool isItemUnlocked(int id, IconType type);
    bool isUnlockUnlocked(int id, UnlockType type);
    bool isGlowUnlocked();

    bool isLevelUnlocked(const APLevel& level);

    void syncProgresses();
    void syncIcons();
    void syncStats();
    void sync(geode::ZStringView key, matjson::Value value);
};
