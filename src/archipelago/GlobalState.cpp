#include "GlobalState.hpp"
#include "archipelago/events/Connection.hpp"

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

}
