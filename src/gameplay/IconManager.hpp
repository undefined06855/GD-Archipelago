#pragma once
#include "archipelago/data/structs.hpp"

// because this doesn't have hooks
// if it wasn't inlined, these could be GameManager hooks...
class IconManager {
public:
    static IconManager& get();

    ChosenIcons m_prevIcons;

    void loadIcons();
    void unloadIcons();
};
