#include "LevelSelectLayer.hpp"
#include "archipelago/events/Connection.hpp"

bool APLevelSelectLayer::init(int page) {
    if (!LevelSelectLayer::init(page)) return false;

    this->addEventListener(DisconnectedEvent(), [this] {
        this->onBack(nullptr);
    });

    // TODO: change levels to be ones that the server sent over, check GlobalState

    return true;
}
