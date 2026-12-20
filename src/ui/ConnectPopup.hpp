#pragma once
#include <Geode/ui/Popup.hpp>

namespace ap {

class ConnectPopup : public geode::Popup {
public:
    static ConnectPopup* create();
    bool init();
};

}
