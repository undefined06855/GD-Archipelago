#include "GameManager.hpp"
#include "archipelago/GlobalState.hpp"

bool APGameManager::isColorUnlocked(int id, UnlockType type) {
    if (id <= 4 && (type == UnlockType::Col1 || type == UnlockType::Col2)) return true;

    return GlobalState::get()->isUnlockUnlocked(id, type);
}

bool APGameManager::isIconUnlocked(int id, IconType type) {
    if (id == 1) return true;
    if (id <= 4 && type == IconType::Cube) return true;

    return GlobalState::get()->isItemUnlocked(id, type);
}
