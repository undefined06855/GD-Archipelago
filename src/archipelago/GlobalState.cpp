#include "GlobalState.hpp"
#include "archipelago/events/Socket.hpp"
#include "archipelago/events/Connection.hpp"
#include "archipelago/events/Gameplay.hpp"
#include "utils/arc_utils.hpp"

geode::Ref<GlobalState> g_state = nullptr;

GlobalState* GlobalState::get() {
    return g_state;
}

GlobalState* GlobalState::init(ConnectedPacket connectedPacket, RoomInfoPacket roomInfoPacket) {
    geode::log::debug("Creating GlobalState");

    if (g_state) {
        geode::log::warn("Existing session found!! Disconnecting...");
        g_state = nullptr;
        DisconnectEvent().send();
    }

    auto state = new GlobalState;
    state->setup(std::move(connectedPacket), std::move(roomInfoPacket));
    g_state = state;
    return state;
}

void GlobalState::setup(ConnectedPacket connectedPacket, RoomInfoPacket roomInfoPacket) {
    m_team = connectedPacket.team;
    m_slot = connectedPacket.slot;
    m_players = std::move(connectedPacket.players);
    m_missingLocations = std::move(connectedPacket.missingLocations);
    m_checkedLocations = std::move(connectedPacket.checkedLocations);
    m_slotInfo = std::move(connectedPacket.slotInfo);
    m_hintPoints = connectedPacket.hintPoints;

    m_hintCost = roomInfoPacket.hintCost;
    m_locationCheckPoints = roomInfoPacket.locationCheckPoints;
    m_seedName = roomInfoPacket.seedName;

    m_levels = connectedPacket.slotData["levels"].as<std::vector<APLevel>>().unwrapOrDefault();

    m_progressiveUnlock = connectedPacket.slotData["settings"]["progressive_unlock"].asBool().unwrapOr(false);
    m_deathLink = connectedPacket.slotData["settings"]["death_link"].asBool().unwrapOr(false);
    m_deathLinkDeathsRequired = connectedPacket.slotData["settings"]["death_link_deaths_required"].asInt().unwrapOr(1);

    m_disconnectHandle = DisconnectedEvent().listen([this]() {
        geode::log::debug("Goodbye from GlobalState!"); // globed quote right here
        g_state = nullptr;
    });

    m_itemsHandle = ReceivedSocketPacketEvent("ReceivedItems").listen([this](const matjson::Value& data) {
        auto logItems = [this] {
            std::vector<int> items;
            for (auto& item : m_items) items.push_back(item.item);
            geode::log::info("items: {}", items);
        };

        auto packet = data.as<ReceivedItemsPacket>().unwrapOrDefault();
        if (packet.index == 0) {
            // packet index 0 is special and we should replace the inventory with the items the packet sends
            m_items.clear();
            m_lastItemIndex = 0;
            m_items.append_range(std::move(packet.items));
            logItems();
            return;
        }

        if (m_lastItemIndex + 1 != packet.index) {
            // send a Sync packet to get every item back if we missed one (but might as well also add these items for now)
            // there's no way this code ever runs because there's no way we miss a packet so idk why this is needed but
            // it's apparently recommended
            SendSocketDataEvent().send(SyncPacket{});
        }

        m_lastItemIndex = packet.index;
        m_items.append_range(std::move(packet.items));
        logItems();
    });

    m_dataStorageRetrievedHandle = ReceivedSocketPacketEvent("Retrieved").listen([this](const matjson::Value& data) {
        auto packet = data.as<RetrievedPacket>().unwrapOrDefault();

        for (auto [ key, value ] : packet.keys) {
            if (key == "icon_data") {
                auto cast = value.as<ChosenIcons>();
                if (cast.isOk()) m_icons = cast.unwrap();
            } else if (key == "progresses") {
                // json only allows strings as keys so it has to be a map of strings to values
                auto cast = value.as<std::unordered_map<std::string, LevelProgress>>();
                if (cast.isErr()) {
                    geode::log::warn("Could not load progress from server!");
                    return;
                }

                for (auto& [ str, progress ] : cast.unwrap()) {
                    auto num = geode::utils::numFromString<int>(str);
                    if (num.isErr()) continue;

                    m_progresses[num.unwrap()] = std::move(progress);
                }
            } else if (key == "stats") {
                auto cast = value.as<Stats>();
                if (cast.isOk()) m_stats = cast.unwrap();
            }
        }
    });

    // defaults for data storage structs
    // these will be overwritten when the Retrieved packet is received
    m_icons = {
        .cube = 1,
        .ship = 1,
        .ball = 1,
        .ufo = 1,
        .wave = 1,
        .robot = 1,
        .spider = 1,
        .swing = 1,
        .jetpack = 1,
        .streak = 1,
        .shipFire = 1,
        .color = 0,
        .color2 = 3,
        .glow = 12,
        .deathEffect = 1,
        .glowEnabled = false
    };

    m_stats = {
        .orbs = 0,
        .stars = 0,
        .coins = 0
    };

    // https://github.com/ArchipelagoMW/Archipelago/blob/main/docs/network%20protocol.md#Get
    SendSocketDataEvent().send(GetPacket {
        .keys = {
            "icon_data",
            "progresses",
            "stats"
        }
    });
}

int GlobalState::itemCount(int id) {
    int count = 0;
    for (auto& item : m_items) {
        if (item.item == id) count++;
    }

    return count;
}

bool GlobalState::hasItem(int id) {
    for (auto& item : m_items) {
        if (item.item == id) return true;
    }

    return false;
}

bool GlobalState::isItemUnlocked(int id, IconType type) {
    // items.py
    static const std::unordered_map<IconType, int> iconUnlockOffsets = {
        { IconType::Cube, 0 },
        { IconType::Ship, 1000 },
        { IconType::Ball, 2000 },
        { IconType::Ufo, 3000 },
        { IconType::Wave, 4000 },
        { IconType::Robot, 5000 },
        { IconType::Spider, 6000 },
        { IconType::Swing, 7000 },
        { IconType::Jetpack, 8000 },
        { IconType::DeathEffect, 11000 },
        { IconType::Special, 12000 },
        { IconType::ShipFire, 13000 }
    };

    if (!iconUnlockOffsets.contains(type)) {
        return GameManager::get()->isIconUnlocked(id, type);
    }

    int unlockID = 300'000'000 + iconUnlockOffsets.at(type) + id;
    return this->hasItem(unlockID);
}

bool GlobalState::isUnlockUnlocked(int id, UnlockType type) {
    // items.py
    static const std::unordered_map<UnlockType, int> unlockUnlockOffsets = {
        { UnlockType::Col1, 9000 },
        { UnlockType::Col2, 10000 },
        { UnlockType::Death, 11000 },
    };

    if (!unlockUnlockOffsets.contains(type)) {
        return GameManager::get()->isColorUnlocked(id, type);
    }

    int unlockID = 300'000'000 + unlockUnlockOffsets.at(type) + id;
    return this->hasItem(unlockID);
}

bool GlobalState::isGlowUnlocked() {
    return this->hasItem(300'000'000 + 14000);
}

bool GlobalState::isLevelUnlocked(const APLevel& level) {
    if (!m_progressiveUnlock) {
        // see levels.py GDLevel.to_items
        int itemToFind = level.archipelagoID*10+0;
        return this->hasItem(itemToFind);
    } else {
        auto iterator = std::find(m_levels.begin(), m_levels.end(), level);
        auto index = std::distance(std::begin(m_levels), iterator);
        return this->itemCount(200'000'000) >= index; // progressive unlock item id
    }
}

// TODO: call these functions when members are set when they need to be set (e.g. in level complete and copy rewards)
// basically basically make stats go to your normal account 100% of the time and then also copy them to the ap stats
// (and then fake things like progress and coins collected and unlocked icons and make them match the ap stats etc etc
// you get the idea)
void GlobalState::syncProgresses() {
    // m_progresses but each key is a string
    std::unordered_map<std::string, LevelProgress> progresses;

    for (auto& [ key, value ] : m_progresses) {
        progresses[fmt::to_string(key)] = value;
    }

    this->sync("progresses", std::move(progresses));
}

void GlobalState::syncIcons() {
    this->sync("icon_data", m_icons);
}

void GlobalState::syncStats() {
    this->sync("stats", m_stats);
}

// https://github.com/ArchipelagoMW/Archipelago/blob/main/docs/network%20protocol.md#Set
void GlobalState::sync(geode::ZStringView key, matjson::Value value) {
    SendSocketDataEvent().send(SetPacket {
        .key = key,
        .defaultValue = nullptr, // this could be value but then we'd have to copy
        .wantReply = false,
        .operations = {
            DataStorageOperation {
                .operation = "replace",
                .value = std::move(value)
            }
        }
    });
}
