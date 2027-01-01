#include "LevelSelectLayer.hpp"
#include "archipelago/events/Connection.hpp"

bool APLevelSelectLayer::init(int page) {
    geode::Hook* boomHook = nullptr;
    for (auto hook : geode::Mod::get()->getHooks()) {
        if (hook->getDisplayName() == "BoomScrollLayer::init") {
            boomHook = hook;
            break;
        }
    }

    if (!boomHook) {
        geode::log::warn("could not find BoomScrollLayer::init hook!!");
        return LevelSelectLayer::init(page);
    }

    (void)boomHook->enable();
    if (!LevelSelectLayer::init(page)) return false;
    (void)boomHook->disable();

    this->addEventListener(DisconnectedEvent(), [this] {
        this->onBack(nullptr);
    });

    return true;
}
