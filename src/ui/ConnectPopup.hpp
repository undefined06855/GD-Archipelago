#pragma once
#include <Geode/ui/Popup.hpp>

class ConnectPopup : public geode::Popup {
public:
    static ConnectPopup* create();
    bool init();
};
