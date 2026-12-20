#include "events/Socket.hpp"
#include "events/Gameplay.hpp"
#include "structs.hpp"

// listens for important packets
// TODO: scroll through packet list to see if there are more lol
$on_mod(Loaded) {
    ap::ReceivedSocketPacketEvent("InvalidPacket").listen([](const matjson::Value& data) {
        auto info = data.as<InvalidPacketPacket>().unwrapOrDefault(); // lol
        geode::log::error("{} packet was invalid: {}", info.type, info.text);
    }).leak();

    ap::ReceivedSocketPacketEvent("PrintJSON").listen([](const matjson::Value& data) {
        auto info = data.as<PrintJSONPacket>().unwrapOrDefault(); // lol

        std::string str = "";

        for (auto& part : info.data) {
            // TODO: format properly (https://github.com/ArchipelagoMW/Archipelago/blob/main/docs/network%20protocol.md#jsonmessagepart)
            str += part.text.value_or("");
        }

        ap::MessageEvent().send(ap::MessageType::Server, str);
    }).leak();
};
