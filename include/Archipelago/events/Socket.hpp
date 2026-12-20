#pragma once
#include <Geode/loader/Event.hpp>

namespace ap {

struct SendSocketDataEvent : geode::Event<SendSocketDataEvent, bool(matjson::Value data)> {
    using Event::Event;
};

struct ReceivedSocketPacketEvent : geode::Event<ReceivedSocketPacketEvent, bool(const matjson::Value& data), void(std::string packetType)> {
    using Event::Event;
};

}
