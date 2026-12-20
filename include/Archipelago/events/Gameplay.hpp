#pragma once
#include <Geode/loader/Event.hpp>

namespace ap {

enum class MessageType {
    Unknown = 0,
    Client,
    Server
};

struct MessageEvent : geode::Event<MessageEvent, bool(MessageType type, geode::ZStringView message)> {
    using Event::Event;
};

}
