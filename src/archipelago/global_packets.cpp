#include "archipelago/events/Socket.hpp"
#include "archipelago/events/Gameplay.hpp"
#include "archipelago/events/Connection.hpp"
#include "archipelago/data/packets.hpp"
#include "hooks/HookManager.hpp"

// listens for important packets
// TODO: scroll through packet list to see if there are more lol
$on_mod(Loaded) {
    ConnectedEvent().listen([](auto, auto) { HookManager::get().toggle(true); }, 120).leak();
    DisconnectedEvent().listen([]() { HookManager::get().toggle(false); }, 120).leak();

    ReceivedSocketPacketEvent("InvalidPacket").listen([](const matjson::Value& data) {
        auto info = data.as<InvalidPacketPacket>().unwrapOrDefault(); // lol
        geode::log::error("{} packet was invalid: {}", info.type, info.text);
    }).leak();

    ReceivedSocketPacketEvent("PrintJSON").listen([](const matjson::Value& data) {
        auto info = data.as<PrintJSONPacket>().unwrapOrDefault(); // lol

        std::string str = "";

        for (auto& part : info.data) {
            // TODO: format properly (https://github.com/ArchipelagoMW/Archipelago/blob/main/docs/network%20protocol.md#jsonmessagepart)
            str += part.text.value_or("");
        }

        MessageEvent().send(MessageType::Server, str);
    }).leak();
};
