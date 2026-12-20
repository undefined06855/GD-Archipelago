#pragma once
#include <Geode/loader/Event.hpp>
#include "structs.hpp"

namespace ap {

struct ConnectionData {
    geode::ZStringView address;
    geode::ZStringView password; // empty = no password
    geode::ZStringView slot;
};

struct ConnectEvent : geode::Event<ConnectEvent, bool(ConnectionData data)> {
    using Event::Event;
};

struct ConnectionErroredEvent : geode::Event<ConnectionErroredEvent, bool(geode::ZStringView error)> {
    using Event::Event;
};

struct ConnectionEstablishedEvent : geode::Event<ConnectionEstablishedEvent, bool()> {
    using Event::Event;
};

struct ConnectedEvent : geode::Event<ConnectedEvent, bool(ConnectedPacket connectedPacket, RoomInfoPacket roomInfoPacket)> {
    using Event::Event;
};

struct AuthenticationErroredEvent : geode::Event<AuthenticationErroredEvent, bool(std::vector<std::string> errors)> {
    using Event::Event;
};

struct DisconnectEvent : geode::Event<DisconnectEvent, bool()> {
    using Event::Event;
};

struct DisconnectedEvent : geode::Event<DisconnectedEvent, bool()> {
    using Event::Event;
};

}
