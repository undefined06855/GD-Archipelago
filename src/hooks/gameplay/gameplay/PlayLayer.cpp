#include "PlayLayer.hpp"
#include "gameplay/IconManager.hpp"
#include "archipelago/events/Connection.hpp"
#include "archipelago/events/Socket.hpp"
#include "archipelago/GlobalState.hpp"

bool APPlayLayer::init(GJGameLevel* level, bool dontCreateObjects) {
    IconManager::get().loadIcons();

    if (!PlayLayer::init(level, dontCreateObjects)) return false;

    this->addEventListener(DisconnectedEvent(), [this] {
        this->onQuit();
    });

    this->addEventListener(ReceivedSocketPacketEvent("Bounced"), [this](const matjson::Value& data) {
        auto packet = data.as<BouncedPacket>().unwrapOrDefault();

        if (packet.tags.has_value() && packet.tags.value().size() == 1 && packet.tags.value().at(0) == "DeathLink") {
            if (packet.data.has_value() && packet.data.value()["time"].asFloat().unwrapOrDefault() != m_fields->lastDeathlinkSendTime) {
                geode::log::debug("received deathlink, bye bye");
                this->destroyPlayer(m_player1, nullptr);
            }
        }
    });

    return true;
}

void APPlayLayer::onQuit() {
    IconManager::get().unloadIcons();
    PlayLayer::onQuit();
}

void APPlayLayer::destroyPlayer(PlayerObject* player, GameObject* object) {
    PlayLayer::destroyPlayer(player, object);
    if (object == m_anticheatSpike || m_player1->m_isLocked || m_playerDied) return;

    auto fields = m_fields.self();

    auto gs = GlobalState::get();
    if (gs->m_deathLink && gs->m_deathLinkDeathsRequired % m_attempts == 0) {
        // is this the best way to do this?
        auto name = GJAccountManager::get()->m_accountID == 0 ? GameManager::get()->m_playerName : GJAccountManager::get()->m_username;

        // really bringing out my inner pokemon mystery dungeon for this one
        const char* deathMessage = "{} died!";
        if (object) {
            if (object->m_objectType == GameObjectType::Solid) deathMessage = "{} crashed into a wall!";
            if (object->m_objectType == GameObjectType::Slope) deathMessage = "{} crashed into a slope!";
            if (object->m_objectType == GameObjectType::Hazard) deathMessage = "{} hit a spike!";
            if (object->m_objectType == GameObjectType::AnimatedHazard) deathMessage = "{} hit a spike!";
        }

        geode::log::debug("sending deathlink bounce using format string \"{}\"", deathMessage);
        fields->lastDeathlinkSendTime = asp::time::SystemTime::now().timeSinceEpoch().millis() / 1000.f;
        SendSocketDataEvent().send(BouncePacket{
            .tags = std::vector<std::string>{ "DeathLink" },
            .data = matjson::makeObject({
                { "time", fields->lastDeathlinkSendTime },
                { "cause", fmt::format(fmt::runtime(deathMessage), name ) },
                { "source", name }
            })
        });
    }
}

// TODO: send checks....
