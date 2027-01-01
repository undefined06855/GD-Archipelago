#include "HookManager.hpp"
#include "archipelago/events/Connection.hpp"
#include <dankmeme.globed2/soft-link/Wrappers.hpp>

HookManager& HookManager::get() {
    static HookManager instance;
    return instance;
}

void HookManager::addHook(std::shared_ptr<geode::Hook> hook) {
    // insta disabling hooks doesnt work
    geode::Loader::get()->queueInMainThread([hook] {
        (void)hook->disable();
    });

    m_hooks.push_back(hook);
}

class QueueRibbon : public cocos2d::CCNode {};
class GenericButton : public cocos2d::CCMenuItem {};

void HookManager::toggle(bool enabled) {
    geode::log::info("toggling {} hooks to {}", m_hooks.size(), enabled);
    for (auto hook : m_hooks) {
        auto res = hook->toggle(enabled);
        if (res.isErr()) {
            geode::log::warn("Could not toggle {} hook: {}!", hook->getDisplayName(), res.unwrapErr());
        }
    }

    // disconnect from globed
    if (globed::api::available()) {
        geode::log::info("disconnecting from globed");
        globed::api::net::disconnect();
    }

    // disconnect from champions queueing
    auto championsOverlay = geode::OverlayManager::get()->getChildByID("ninxout.champions/overlay-node");
    if (championsOverlay) {
        auto championsRibbon = championsOverlay->getChildByType<QueueRibbon>();
        if (championsRibbon) {
            auto menu = championsRibbon->getChildByType<cocos2d::CCMenu>();
            if (menu) {
                geode::log::info("disconnecting from champions");
                auto button = menu->getChildByType<GenericButton>();
                if (button) button->activate();
            }
        }
    }

    // mods to disable hooks for when entering an ap (since marking incompat is very mean when you're not going to be
    // in an ap 24/7)
    // if this is too evil for the index i can remove it's not super necessary
    static const std::vector<const char*> modsToDisable = {
        "weebify.separate_dual_icons", // not sure how it will handle messing with icon unlocks
        "zilko.icon_gradients", // prevent bypassing colour unlocks by using icon gradients
    };

    if (enabled) {
        // disable all hooks from the mods
        m_hookStates.clear();
        for (auto modID : modsToDisable) {
            auto mod = geode::Loader::get()->getLoadedMod(modID);
            if (!mod) continue;

            geode::log::debug("disabling hooks for {}", mod->getName());
            for (auto hook : mod->getHooks()) {
                m_hookStates[hook] = hook->isEnabled();
                (void)hook->disable();
            }
        }
    } else {
        // restore hook states
        for (auto& [hook, state] : m_hookStates) {
            (void)hook->toggle(state);
        }
    }
}

$on_mod(Loaded) {
    ConnectedEvent().listen([](auto, auto) { HookManager::get().toggle(true); }, 120).leak();
    DisconnectedEvent().listen([] { HookManager::get().toggle(false); }, 120).leak();
}
