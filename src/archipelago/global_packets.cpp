#include "events/Socket.hpp"
#include "events/Gameplay.hpp"
#include "structs.hpp"

// listens for important packets
$on_mod(Loaded) {
    ap::ReceivedSocketPacketEvent("InvalidPacket").listen([](const matjson::Value& data) {
        auto info = data.as<InvalidPacketPacket>().unwrapOrDefault(); // lol
        geode::log::error("{} packet was invalid: {}", info.type, info.text);
    }).leak()
};
