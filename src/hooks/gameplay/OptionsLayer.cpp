#include "OptionsLayer.hpp"
#include "CCMenu.hpp"

void APOptionsLayer::customSetup() {
    OptionsLayer::customSetup();

    geode::NodeIDs::provideFor(this);

    auto optionsMenu = geode::cast::modify_cast<APCCMenu*>(m_optionsMenu);
    optionsMenu->addListenersFor("account-button", "account settings");
}
