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

    auto bottomCenterMenu = this->getChildByID("bottom-center-menu");
    if (!bottomCenterMenu) return true;

    auto downloadSoundtrackButton = bottomCenterMenu->getChildByID("download-soundtrack-button");
    if (downloadSoundtrackButton) downloadSoundtrackButton->setVisible(false);

    return true;
}

void APLevelSelectLayer::updatePageWithObject(cocos2d::CCObject* layer, cocos2d::CCObject* object) {
    // we manually call updateDynamicPage on the levelpages ourselves, see BoomScrollLayer hook
}
