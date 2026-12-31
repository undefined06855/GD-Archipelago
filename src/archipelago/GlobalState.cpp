#include "GlobalState.hpp"
#include "archipelago/events/Socket.hpp"
#include "archipelago/events/Connection.hpp"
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

    m_pingOnConnect = (asp::time::Instant::now().rawNanos() / 1000000000.0) - roomInfoPacket.time; // idk if this is right

    if (connectedPacket.slotData.contains("levels")) {
        m_levels = connectedPacket.slotData["levels"].as<std::vector<APLevel>>().unwrapOrDefault();
    }

    if (connectedPacket.slotData.contains("settings")) {
        // TODO: parse settings needed
    }

    m_disconnectHandle = DisconnectedEvent().listen([this]() {
        geode::log::debug("Goodbye from GlobalState!"); // globed quote right here
        g_state = nullptr;
    });

    m_dataStorageRetrievedHandle = ReceivedSocketPacketEvent("Retrieved").listen([this](const matjson::Value& data) {
        auto keys = data.get<std::unordered_map<std::string, matjson::Value>>("keys");
        if (keys.isErr()) return;

        for (auto [ key, value ] : keys.unwrap()) {
            if (key == "icon_data") {
                m_icons = value.as<ChosenIcons>().unwrapOrDefault();
            } else if (key == "progresses") {
                // json only allows strings as keys so it has to be a map of strings to values
                auto progresses = value.as<std::unordered_map<std::string, LevelProgress>>().unwrapOrDefault();
                for (auto& [ str, progress ] : progresses) {
                    auto num = geode::utils::numFromString<int>(str);
                    if (num.isErr()) continue;

                    m_progresses[num.unwrap()] = std::move(progress);
                }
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

    // https://github.com/ArchipelagoMW/Archipelago/blob/main/docs/network%20protocol.md#Get
    SendSocketDataEvent().send(GetPacket {
        .keys = {
            "icon_data",
            "progresses"
        }
    });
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

// https://github.com/ArchipelagoMW/Archipelago/blob/main/docs/network%20protocol.md#Set
void GlobalState::sync(geode::ZStringView key, matjson::Value value) {
    SendSocketDataEvent().send(SetPacket {
        .key = key,
        .defaultValue = nullptr, // this could be value but then we'd have to copy
        .wantReply = false,
        .operations = {
            DataStorageOperation{
                .operation = "replace",
                .value = std::move(value)
            }
        }
    });
}
