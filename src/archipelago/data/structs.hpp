#pragma once

struct APLevel {
    struct OnlineData {
        std::string name;
        int levelID;
        std::string creator;
        std::string pool;
    };

    std::string name;
    int archipelagoID;
    int coins;
    int coinRequirement;
    std::vector<std::string> pools;
    std::optional<OnlineData> onlineData;

    bool operator==(const APLevel& other) {
        return this->archipelagoID == other.archipelagoID;
    }
};

template <>
struct matjson::Serialize<APLevel> {
    static geode::Result<APLevel> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(std::string name, value["ap_name"].asString());
        GEODE_UNWRAP_INTO(int id, value["ap_id"].asInt());
        GEODE_UNWRAP_INTO(std::vector<std::string> pools, value["pools"].as<std::vector<std::string>>());
        GEODE_UNWRAP_INTO(bool isOnline, value["is_online"].asBool());
        GEODE_UNWRAP_INTO(int coins, value["coins"].asInt());
        GEODE_UNWRAP_INTO(int coinRequirement, value["coin_requirement"].asInt());

        if (isOnline) {
            GEODE_UNWRAP_INTO(std::string onlineName, value["online_name"].asString());
            GEODE_UNWRAP_INTO(int onlineID, value["online_id"].asInt());
            GEODE_UNWRAP_INTO(std::string onlineCreator, value["online_creator"].asString());
            GEODE_UNWRAP_INTO(std::string onlinePool, value["online_pool"].asString());
            return geode::Ok(std::move(APLevel { name, id, coins, coinRequirement, pools, APLevel::OnlineData{ onlineName, onlineID, onlineCreator, onlinePool } }));
        } else {
            return geode::Ok(std::move(APLevel { name, id, coins, coinRequirement, pools, std::nullopt }));
        }
    }

    static matjson::Value toJson(const APLevel& version) {
        // cant be bothered also we don't need it
        geode::log::error("APLevel toJson is not implemented!");
        return matjson::makeObject({  });
    }
};

// saved to data storage
// basically everything that can be in the little info dialog
struct LevelProgress {
    int attempts, practiceAttempts, jumps;
    float normal, practice;

    bool coin1, coin2, coin3;
};

template <>
struct matjson::Serialize<LevelProgress> {
    static geode::Result<LevelProgress> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(int attempts, value["attempts"].asInt());
        GEODE_UNWRAP_INTO(int practiceAttempts, value["practice_attempts"].asInt());
        GEODE_UNWRAP_INTO(int jumps, value["jumps"].asInt());
        GEODE_UNWRAP_INTO(float normal, value["normal"].asFloat());
        GEODE_UNWRAP_INTO(float practice, value["practice"].asFloat());
        GEODE_UNWRAP_INTO(bool coin1, value["coin1"].asBool());
        GEODE_UNWRAP_INTO(bool coin2, value["coin2"].asBool());
        GEODE_UNWRAP_INTO(bool coin3, value["coin3"].asBool());

        return geode::Ok(std::move(LevelProgress { attempts, practiceAttempts, jumps, normal, practice, coin1, coin2, coin3 }));
    }

    static matjson::Value toJson(const LevelProgress& progress) {
        return matjson::makeObject({
            { "attempts", progress.attempts },
            { "practice_attempts", progress.practiceAttempts },
            { "jumps", progress.jumps },
            { "normal", progress.normal },
            { "practice", progress.practice },
            { "coin1", progress.coin1 },
            { "coin2", progress.coin2 },
            { "coin3", progress.coin3 },
        });
    }
};

// saved to data storage
// TODO: robot animations are special and funky and stored in gsm do we care about that
struct ChosenIcons {
    int cube, ship, ball, ufo, wave, robot, spider, swing, jetpack;
    int streak, shipFire, color, color2, glow, deathEffect;
    bool glowEnabled;
};

template <>
struct matjson::Serialize<ChosenIcons> {
    static geode::Result<ChosenIcons> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(int cube, value["cube"].asInt());
        GEODE_UNWRAP_INTO(int ship, value["ship"].asInt());
        GEODE_UNWRAP_INTO(int ball, value["ball"].asInt());
        GEODE_UNWRAP_INTO(int ufo, value["ufo"].asInt());
        GEODE_UNWRAP_INTO(int wave, value["wave"].asInt());
        GEODE_UNWRAP_INTO(int robot, value["robot"].asInt());
        GEODE_UNWRAP_INTO(int spider, value["spider"].asInt());
        GEODE_UNWRAP_INTO(int swing, value["swing"].asInt());
        GEODE_UNWRAP_INTO(int jetpack, value["jetpack"].asInt());
        GEODE_UNWRAP_INTO(int streak, value["streak"].asInt());
        GEODE_UNWRAP_INTO(int shipFire, value["ship_fire"].asInt());
        GEODE_UNWRAP_INTO(int color, value["color"].asInt());
        GEODE_UNWRAP_INTO(int color2, value["color2"].asInt());
        GEODE_UNWRAP_INTO(int glow, value["glow"].asInt());
        GEODE_UNWRAP_INTO(int deathEffect, value["death_effect"].asInt());
        GEODE_UNWRAP_INTO(bool glowEnabled, value["glow_enabled"].asBool());

        return geode::Ok(std::move(ChosenIcons {
            cube, ship, ball, ufo, wave, robot, spider, swing, jetpack,
            streak, shipFire, color, color2, glow, deathEffect, glowEnabled
        }));
    }

    static matjson::Value toJson(const ChosenIcons& icons) {
        return matjson::makeObject({
            { "cube", icons.cube },
            { "ship", icons.ship },
            { "ball", icons.ball },
            { "ufo", icons.ufo },
            { "wave", icons.wave },
            { "robot", icons.robot },
            { "spider", icons.spider },
            { "swing", icons.swing },
            { "jetpack", icons.jetpack },
            { "streak", icons.streak },
            { "ship_fire", icons.shipFire },
            { "color", icons.color },
            { "color2", icons.color2 },
            { "glow", icons.glow },
            { "death_effect", icons.deathEffect },
            { "glow_enabled", icons.glowEnabled }
        });
    }
};

// saved to data storage
// only the important stats are needed
struct Stats {
    int orbs, stars, coins;
};

template <>
struct matjson::Serialize<Stats> {
    static geode::Result<Stats> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(int orbs, value["orbs"].asInt());
        GEODE_UNWRAP_INTO(int stars, value["stars"].asInt());
        GEODE_UNWRAP_INTO(int coins, value["coins"].asInt());

        return geode::Ok(std::move(Stats { orbs, stars, coins }));
    }

    static matjson::Value toJson(const Stats& stats) {
        return matjson::makeObject({
            { "orbs", stats.orbs },
            { "stars", stats.stars },
            { "coins", stats.coins }
        });
    }
};
