#pragma once
#include <Geode/ui/Popup.hpp>

class ConnectionInfoPopup : public geode::Popup {
public:
    static ConnectionInfoPopup* create();
    bool init();
};
