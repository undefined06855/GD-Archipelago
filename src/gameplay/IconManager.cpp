#include "IconManager.hpp"
#include "archipelago/GlobalState.hpp"

IconManager& IconManager::get() {
    static IconManager instance;
    return instance;
}

// sad functions

void IconManager::loadIcons() {
    auto gm = GameManager::get();
    auto gs = GlobalState::get();
    if (!gs) {
        // ???
        geode::log::warn("attempted to load AP icons while not in an AP!!!");
        return;
    }

    m_prevIcons.cube = gm->m_playerFrame;
    m_prevIcons.ship = gm->m_playerShip;
    m_prevIcons.ball = gm->m_playerBall;
    m_prevIcons.ufo = gm->m_playerBird;
    m_prevIcons.wave = gm->m_playerDart;
    m_prevIcons.robot = gm->m_playerRobot;
    m_prevIcons.spider = gm->m_playerSpider;
    m_prevIcons.swing = gm->m_playerSwing;
    m_prevIcons.jetpack = gm->m_playerJetpack;
    m_prevIcons.streak = gm->m_playerStreak;
    m_prevIcons.shipFire = gm->m_playerShipFire;
    m_prevIcons.color = gm->m_playerColor;
    m_prevIcons.color2 = gm->m_playerColor2;
    m_prevIcons.glow = gm->m_playerGlowColor;
    m_prevIcons.deathEffect = gm->m_playerDeathEffect;
    m_prevIcons.glowEnabled = gm->m_playerGlow;

    gm->m_playerFrame = gs->m_icons.cube;
    gm->m_playerShip = gs->m_icons.ship;
    gm->m_playerBall = gs->m_icons.ball;
    gm->m_playerBird = gs->m_icons.ufo;
    gm->m_playerDart = gs->m_icons.wave;
    gm->m_playerRobot = gs->m_icons.robot;
    gm->m_playerSpider = gs->m_icons.spider;
    gm->m_playerSwing = gs->m_icons.swing;
    gm->m_playerJetpack = gs->m_icons.jetpack;
    gm->m_playerStreak = gs->m_icons.streak;
    gm->m_playerShipFire = gs->m_icons.shipFire;
    gm->m_playerColor = gs->m_icons.color;
    gm->m_playerColor2 = gs->m_icons.color2;
    gm->m_playerGlowColor = gs->m_icons.glow;
    gm->m_playerDeathEffect = gs->m_icons.deathEffect;
    gm->m_playerGlow = gs->m_icons.glowEnabled;
}

void IconManager::unloadIcons() {
    auto gm = GameManager::get();

    gm->m_playerFrame = m_prevIcons.cube;
    gm->m_playerShip = m_prevIcons.ship;
    gm->m_playerBall = m_prevIcons.ball;
    gm->m_playerBird = m_prevIcons.ufo;
    gm->m_playerDart = m_prevIcons.wave;
    gm->m_playerRobot = m_prevIcons.robot;
    gm->m_playerSpider = m_prevIcons.spider;
    gm->m_playerSwing = m_prevIcons.swing;
    gm->m_playerJetpack = m_prevIcons.jetpack;
    gm->m_playerStreak = m_prevIcons.streak;
    gm->m_playerShipFire = m_prevIcons.shipFire;
    gm->m_playerColor = m_prevIcons.color;
    gm->m_playerColor2 = m_prevIcons.color2;
    gm->m_playerGlowColor = m_prevIcons.glow;
    gm->m_playerDeathEffect = m_prevIcons.deathEffect;
    gm->m_playerGlow = m_prevIcons.glowEnabled;
}
