#include "GameManager.hpp"
#include "archipelago/GlobalState.hpp"

bool APGameManager::isColorUnlocked(int id, UnlockType type) {
    // TODO: check ap unlocks
    return false;
}

bool APGameManager::isIconUnlocked(int id, IconType type) {
    // TODO: check ap unlocks
    return false;
}

int APGameManager::getPlayerFrame() {
    auto state = GlobalState::get();
    if (!state) return GameManager::getPlayerFrame();
    else return state->m_icons.cube;
}

int APGameManager::getPlayerShip() {
    auto state = GlobalState::get();
    if (!state) return GameManager::getPlayerShip();
    else return state->m_icons.ship;
}

int APGameManager::getPlayerBall() {
    auto state = GlobalState::get();
    if (!state) return GameManager::getPlayerBall();
    else return state->m_icons.ball;
}

int APGameManager::getPlayerBird() {
    auto state = GlobalState::get();
    if (!state) return GameManager::getPlayerBird();
    else return state->m_icons.ufo;
}

int APGameManager::getPlayerDart() {
    auto state = GlobalState::get();
    if (!state) return GameManager::getPlayerDart();
    else return state->m_icons.wave;
}

int APGameManager::getPlayerRobot() {
    auto state = GlobalState::get();
    if (!state) return GameManager::getPlayerRobot();
    else return state->m_icons.robot;
}

int APGameManager::getPlayerSpider() {
    auto state = GlobalState::get();
    if (!state) return GameManager::getPlayerSpider();
    else return state->m_icons.spider;
}

int APGameManager::getPlayerSwing() {
    auto state = GlobalState::get();
    if (!state) return GameManager::getPlayerSwing();
    else return state->m_icons.swing;
}

int APGameManager::getPlayerJetpack() {
    auto state = GlobalState::get();
    if (!state) return GameManager::getPlayerJetpack();
    else return state->m_icons.jetpack;
}

int APGameManager::getPlayerStreak() {
    auto state = GlobalState::get();
    if (!state) return GameManager::getPlayerStreak();
    else return state->m_icons.streak;
}

int APGameManager::getPlayerShipFire() {
    auto state = GlobalState::get();
    if (!state) return GameManager::getPlayerShipFire();
    else return state->m_icons.shipFire;
}

int APGameManager::getPlayerColor() {
    auto state = GlobalState::get();
    if (!state) return GameManager::getPlayerColor();
    else return state->m_icons.color;
}

int APGameManager::getPlayerColor2() {
    auto state = GlobalState::get();
    if (!state) return GameManager::getPlayerColor2();
    else return state->m_icons.color2;
}

bool APGameManager::getPlayerGlow() {
    auto state = GlobalState::get();
    if (!state) return GameManager::getPlayerGlow();
    else return state->m_icons.glowEnabled;
}

int APGameManager::getPlayerGlowColor() {
    auto state = GlobalState::get();
    if (!state) return GameManager::getPlayerGlowColor();
    else return state->m_icons.glow;
}

int APGameManager::getPlayerDeathEffect() {
    auto state = GlobalState::get();
    if (!state) return GameManager::getPlayerDeathEffect();
    else return state->m_icons.deathEffect;
}
