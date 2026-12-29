struct OnlineLevel {
    std::string name;
    int levelID;
    std::string creator;
    std::string pool;
};

struct APLevel {
    std::string name;
    int archipelagoID;
    int coins;
    int coinRequirement;
    std::vector<std::string> pools;
    std::optional<OnlineLevel> onlineData;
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
            return geode::Ok(std::move(APLevel { name, id, coins, coinRequirement, pools, OnlineLevel{ onlineName, onlineID, onlineCreator, onlinePool } }));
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
