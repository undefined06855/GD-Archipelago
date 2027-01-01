#include "GJGarageLayer.hpp"
#include "gameplay/IconManager.hpp"
#include "archipelago/GlobalState.hpp"
#include <capeling.garage-stats-menu/stats_api.hpp>

bool APGJGarageLayer::init() {
    IconManager::get().loadIcons();
    if (!GJGarageLayer::init()) return false;

    this->addOnExitCallback([] { IconManager::get().unloadIcons(); });
    this->updateStatsForAP();
    this->addEventListener(StatChangeEvent(), [this] { this->updateStatsForAP(); });

    return true;
}

void APGJGarageLayer::updateStatsForAP() {
    auto gs = GlobalState::get();
    const geode::utils::StringMap<int> stats = {
        { "stars", gs->m_stats.stars },
        { "orbs", gs->m_stats.stars },
        { "coins", gs->m_stats.stars }
    };

    auto container = this->getChildByID("capeling.garage-stats-menu/stats-container");
    if (!container) return;

    for (auto wrapper : container->getChildrenExt()) wrapper->setVisible(false);

    for (auto& [ key, value ] : stats) {
        auto wrapper = container->getChildByID(fmt::format("{}-container", key));
        if (!wrapper) continue;

        auto label = geode::cast::typeinfo_cast<geode::Label*>(wrapper->getChildByID(fmt::format("{}-label", key)));
        if (!label) continue;

        label->setText(fmt::to_string(value));
        wrapper->updateLayout();
        wrapper->setVisible(true);
    }

    container->updateLayout();
}
