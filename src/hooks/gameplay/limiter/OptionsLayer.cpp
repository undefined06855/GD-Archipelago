#include "OptionsLayer.hpp"
#include "CCMenu.hpp"

void APOptionsLayer::customSetup() {
    OptionsLayer::customSetup();

    geode::NodeIDs::provideFor(this);

    auto optionsMenu = geode::cast::modify_cast<APCCMenu*>(m_optionsMenu);
    optionsMenu->addListenersFor("account-button", "account settings");

    auto vaultMenu = geode::cast::modify_cast<APCCMenu*>(m_mainLayer->getChildByID("vault-menu"));
    if (vaultMenu) {
        vaultMenu->addListenersFor("vault-button", "The Vault");
    }
}
