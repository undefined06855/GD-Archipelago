#include "PlayLayer.hpp"
#include "archipelago/events/Connection.hpp"

bool APPlayLayer::init(GJGameLevel* level, bool dontCreateObjects) {
    if (!PlayLayer::init(level, dontCreateObjects)) return false;

    this->addEventListener(DisconnectedEvent(), [this] {
        this->onQuit();
    });

    return true;
}

// TODO: send checks....
