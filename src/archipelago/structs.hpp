#pragma once

struct NetworkVersion {
    int major;
    int minor;
    int build;
};

template <>
struct matjson::Serialize<NetworkVersion> {
    static geode::Result<NetworkVersion> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(int major, value["major"].asInt());
        GEODE_UNWRAP_INTO(int minor, value["minor"].asInt());
        GEODE_UNWRAP_INTO(int build, value["build"].asInt());
        return geode::Ok(NetworkVersion { major, minor, build });
    }

    static matjson::Value toJson(const NetworkVersion& version) {
        return matjson::makeObject({
            { "major", version.major },
            { "minor", version.minor },
            { "build", version.build },
            { "class", "Version" }
        });
    }
};

struct NetworkPlayer {
    int team;
    int slot;
    std::string alias;
    std::string name;
};

template <>
struct matjson::Serialize<NetworkPlayer> {
    static geode::Result<NetworkPlayer> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(int team, value["team"].asInt());
        GEODE_UNWRAP_INTO(int slot, value["slot"].asInt());
        GEODE_UNWRAP_INTO(std::string alias, value["alias"].asString());
        GEODE_UNWRAP_INTO(std::string name, value["name"].asString());
        return geode::Ok(NetworkPlayer { team, slot, alias, name });
    }

    static matjson::Value toJson(const NetworkPlayer& player) {
        return matjson::makeObject({
            { "team", player.team },
            { "slot", player.slot },
            { "alias", player.alias },
            { "name", player.name }
        });
    }
};

enum class SlotType {
    Spectator = 0,
    Player = 1 << 0,
    Group = 1 << 1,
};
inline SlotType operator|(SlotType a, SlotType b) { return SlotType(fmt::underlying(a) | fmt::underlying(b)); }

template <>
struct matjson::Serialize<SlotType> {
    static geode::Result<SlotType> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(int type, value.asInt());
        return geode::Ok(static_cast<SlotType>(type));
    }

    static matjson::Value toJson(const SlotType& type) {
        return static_cast<int>(type);
    }
};

struct NetworkSlot {
    std::string name;
    std::string game;
    SlotType type;
    std::vector<int> groupMembers;
};

template <>
struct matjson::Serialize<NetworkSlot> {
    static geode::Result<NetworkSlot> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(std::string name, value["name"].asString());
        GEODE_UNWRAP_INTO(std::string game, value["game"].asString());
        GEODE_UNWRAP_INTO(SlotType type, value["type"].as<SlotType>());
        auto groupMembers = value["group_members"].as<std::vector<int>>().unwrapOr(std::vector<int>{});
        return geode::Ok(NetworkSlot { name, game, type, groupMembers });
    }

    static matjson::Value toJson(const NetworkSlot& slot) {
        return matjson::makeObject({
            { "name", slot.name },
            { "game", slot.game },
            { "type", slot.type },
            { "group_members", slot.groupMembers }
        });
    }
};

inline geode::Result<std::unordered_map<int, NetworkSlot>> slotInfoFromJson(const matjson::Value& value) {
    GEODE_UNWRAP_INTO(auto entries, value.as<std::unordered_map<std::string, NetworkSlot>>());
    std::unordered_map<int, NetworkSlot> slotInfo;
    for (auto& [ key, slot ] : entries) {
        auto res = geode::utils::numFromString<int>(key);
        if (res.isErr()) {
            geode::log::warn("invalid slot key \"{}\"!", key);
            continue;
        }

        slotInfo[res.unwrap()] = std::move(slot);
    }

    return geode::Ok(std::move(slotInfo));
}

inline matjson::Value slotInfoToJson(const std::unordered_map<int, NetworkSlot>& slotInfo) {
    auto json = matjson::makeObject({});
    for (auto& [ id, slot ] : slotInfo) {
        json[fmt::to_string(id)] = matjson::Value(slot);
    }

    return json;
}

enum class NetworkItemFlags {
    Nothing = 0,
    LogicalAdvancement = 1 << 0,
    EspeciallyUseful = 1 << 1,
    Trap = 1 << 2,
};
inline NetworkItemFlags operator|(NetworkItemFlags a, NetworkItemFlags b) { return NetworkItemFlags(fmt::underlying(a) | fmt::underlying(b)); }


struct NetworkItem {
    std::int64_t item;
    std::int64_t location;
    int player;
    int flags;
};

template <>
struct matjson::Serialize<NetworkItem> {
    static geode::Result<NetworkItem> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(std::int64_t item, value["item"].asInt());
        GEODE_UNWRAP_INTO(std::int64_t location, value["location"].asInt());
        GEODE_UNWRAP_INTO(int player, value["player"].asInt());
        GEODE_UNWRAP_INTO(int flags, value["flags"].asInt());
        return geode::Ok(NetworkItem { item, location, player, flags });
    }

    static matjson::Value toJson(const NetworkItem& item) {
        return matjson::makeObject({
            { "item", item.item },
            { "location", item.location },
            { "player", item.player },
            { "flags", item.flags }
        });
    }
};

enum class HintStatus {
    Unspecified = 0,
    NoPriority = 10,
    Avoid = 20,
    Priority = 30,
    Found = 40,
};

template <>
struct matjson::Serialize<HintStatus> {
    static geode::Result<HintStatus> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(int status, value.asInt());
        return geode::Ok(static_cast<HintStatus>(status));
    }

    static matjson::Value toJson(const HintStatus& status) {
        return static_cast<int>(status);
    }
};

struct Hint {
    int receivingPlayer;
    int findingPlayer;
    std::int64_t location;
    std::int64_t item;
    bool found;
    std::string entrance;
    int itemFlags;
    HintStatus status;
};

template <>
struct matjson::Serialize<Hint> {
    static geode::Result<Hint> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(int receivingPlayer, value["receiving_player"].asInt());
        GEODE_UNWRAP_INTO(int findingPlayer, value["finding_player"].asInt());
        GEODE_UNWRAP_INTO(std::int64_t location, value["location"].asInt());
        GEODE_UNWRAP_INTO(std::int64_t item, value["item"].asInt());
        GEODE_UNWRAP_INTO(bool found, value["found"].asBool());
        auto entrance = value["entrance"].as<std::string>().unwrapOr("");
        auto itemFlags = value["item_flags"].as<int>().unwrapOr(0);
        auto status = value["status"].as<HintStatus>().unwrapOr(HintStatus::Unspecified);
        return geode::Ok(Hint { receivingPlayer, findingPlayer, location, item, found, entrance, itemFlags, status });
    }

    static matjson::Value toJson(const Hint& hint) {
        return matjson::makeObject({
            { "receiving_player", hint.receivingPlayer },
            { "finding_player", hint.findingPlayer },
            { "location", hint.location },
            { "item", hint.item },
            { "found", hint.found },
            { "entrance", hint.entrance },
            { "item_flags", hint.itemFlags },
            { "status", hint.status }
        });
    }
};

enum class Permission {
    Disabled = 0b000,
    Enabled = 0b001,
    Goal = 0b010,
    Auto = 0b110,
    AutoEnabled = 0b111,
};

template <>
struct matjson::Serialize<Permission> {
    static geode::Result<Permission> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(int permission, value.asInt());
        return geode::Ok(static_cast<Permission>(permission));
    }

    static matjson::Value toJson(const Permission& permission) {
        return static_cast<int>(permission);
    }
};

enum class ClientStatus {
    Unknown = 0,
    Connected = 5,
    Ready = 10,
    Playing = 20,
    Goal = 30,
};

template <>
struct matjson::Serialize<ClientStatus> {
    static geode::Result<ClientStatus> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(int status, value.asInt());
        return geode::Ok(static_cast<ClientStatus>(status));
    }

    static matjson::Value toJson(const ClientStatus& status) {
        return static_cast<int>(status);
    }
};

enum class ItemsHandlingFlags {
    None = 0,
    OtherWorlds = 1 << 0,
    OwnWorld = 1 << 1,
    StartingInventory = 1 << 2,
};
inline ItemsHandlingFlags operator|(ItemsHandlingFlags a, ItemsHandlingFlags b) { return ItemsHandlingFlags(fmt::underlying(a) | fmt::underlying(b)); }


struct JSONMessagePart {
    std::optional<std::string> type;
    std::optional<std::string> text;
    std::optional<std::string> color;
    std::optional<int> flags;
    std::optional<int> player;
    std::optional<HintStatus> hintStatus;
};

template <>
struct matjson::Serialize<JSONMessagePart> {
    static geode::Result<JSONMessagePart> fromJson(const matjson::Value& value) {
        JSONMessagePart part;
        GEODE_UNWRAP_INTO(part.type, value["type"].as<std::optional<std::string>>());
        GEODE_UNWRAP_INTO(part.text, value["text"].as<std::optional<std::string>>());
        GEODE_UNWRAP_INTO(part.color, value["color"].as<std::optional<std::string>>());
        GEODE_UNWRAP_INTO(part.flags, value["flags"].as<std::optional<int>>());
        GEODE_UNWRAP_INTO(part.player, value["player"].as<std::optional<int>>());
        GEODE_UNWRAP_INTO(part.hintStatus, value["hint_status"].as<std::optional<HintStatus>>());
        return geode::Ok(std::move(part));
    }

    static matjson::Value toJson(const JSONMessagePart& part) {
        auto json = matjson::makeObject({});
        if (part.type) json["type"] = part.type.value();
        if (part.text) json["text"] = part.text.value();
        if (part.color) json["color"] = part.color.value();
        if (part.flags) json["flags"] = part.flags.value();
        if (part.player) json["player"] = part.player.value();
        if (part.hintStatus) json["hint_status"] = part.hintStatus.value();
        return json;
    }
};

struct GameData {
    std::unordered_map<std::string, std::int64_t> itemNameToId;
    std::unordered_map<std::string, std::int64_t> locationNameToId;
    std::string checksum;
};

template <>
struct matjson::Serialize<GameData> {
    static geode::Result<GameData> fromJson(const matjson::Value& value) {
        GameData data;
        GEODE_UNWRAP_INTO(data.itemNameToId, value["item_name_to_id"].as<std::unordered_map<std::string, std::int64_t>>());
        GEODE_UNWRAP_INTO(data.locationNameToId, value["location_name_to_id"].as<std::unordered_map<std::string, std::int64_t>>());
        GEODE_UNWRAP_INTO(data.checksum, value["checksum"].asString());
        return geode::Ok(std::move(data));
    }

    static matjson::Value toJson(const GameData& data) {
        return matjson::makeObject({
            { "item_name_to_id", data.itemNameToId },
            { "location_name_to_id", data.locationNameToId },
            { "checksum", data.checksum }
        });
    }
};

struct DataPackageObject {
    std::unordered_map<std::string, GameData> games;
};

template <>
struct matjson::Serialize<DataPackageObject> {
    static geode::Result<DataPackageObject> fromJson(const matjson::Value& value) {
        DataPackageObject data;
        GEODE_UNWRAP_INTO(data.games, value["games"].as<std::unordered_map<std::string, GameData>>());
        return geode::Ok(std::move(data));
    }

    static matjson::Value toJson(const DataPackageObject& data) {
        return matjson::makeObject({
            { "games", data.games }
        });
    }
};

struct DataStorageOperation {
    std::string operation;
    matjson::Value value;
};

template <>
struct matjson::Serialize<DataStorageOperation> {
    static geode::Result<DataStorageOperation> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(std::string operation, value["operation"].asString());
        return geode::Ok(DataStorageOperation { operation, value["value"] });
    }

    static matjson::Value toJson(const DataStorageOperation& operation) {
        return matjson::makeObject({
            { "operation", operation.operation },
            { "value", operation.value }
        });
    }
};

struct DeathLinkData {
    double time;
    std::optional<std::string> cause;
    std::string source;
};

template <>
struct matjson::Serialize<DeathLinkData> {
    static geode::Result<DeathLinkData> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(double time, value["time"].asDouble());
        GEODE_UNWRAP_INTO(auto cause, value["cause"].as<std::optional<std::string>>());
        GEODE_UNWRAP_INTO(std::string source, value["source"].asString());
        return geode::Ok(DeathLinkData { time, cause, source });
    }

    static matjson::Value toJson(const DeathLinkData& data) {
        auto json = matjson::makeObject({
            { "time", data.time },
            { "source", data.source }
        });
        if (data.cause) json["cause"] = data.cause.value();
        return json;
    }
};


















struct RoomInfoPacket {
    NetworkVersion version;
    NetworkVersion generatorVersion;
    std::vector<std::string> tags;
    bool password;
    std::unordered_map<std::string, Permission> permissions;
    int hintCost;
    int locationCheckPoints;
    std::vector<std::string> games;
    std::unordered_map<std::string, std::string> datapackageChecksums;
    std::string seedName;
    double time;
};

template <>
struct matjson::Serialize<RoomInfoPacket> {
    static geode::Result<RoomInfoPacket> fromJson(const matjson::Value& value) {
        RoomInfoPacket packet;
        GEODE_UNWRAP_INTO(packet.version, value["version"].as<NetworkVersion>());
        GEODE_UNWRAP_INTO(packet.generatorVersion, value["generator_version"].as<NetworkVersion>());
        GEODE_UNWRAP_INTO(packet.tags, value["tags"].as<std::vector<std::string>>());
        GEODE_UNWRAP_INTO(packet.password, value["password"].asBool());
        GEODE_UNWRAP_INTO(packet.permissions, value["permissions"].as<std::unordered_map<std::string, Permission>>());
        GEODE_UNWRAP_INTO(packet.hintCost, value["hint_cost"].asInt());
        GEODE_UNWRAP_INTO(packet.locationCheckPoints, value["location_check_points"].asInt());
        GEODE_UNWRAP_INTO(packet.games, value["games"].as<std::vector<std::string>>());
        GEODE_UNWRAP_INTO(packet.datapackageChecksums, value["datapackage_checksums"].as<std::unordered_map<std::string, std::string>>());
        GEODE_UNWRAP_INTO(packet.seedName, value["seed_name"].asString());
        GEODE_UNWRAP_INTO(packet.time, value["time"].asDouble());
        return geode::Ok(std::move(packet));
    }

    static matjson::Value toJson(const RoomInfoPacket& packet) {
        return matjson::makeObject({
            { "cmd", "RoomInfo" },
            { "version", packet.version },
            { "generator_version", packet.generatorVersion },
            { "tags", packet.tags },
            { "password", packet.password },
            { "permissions", packet.permissions },
            { "hint_cost", packet.hintCost },
            { "location_check_points", packet.locationCheckPoints },
            { "games", packet.games },
            { "datapackage_checksums", packet.datapackageChecksums },
            { "seed_name", packet.seedName },
            { "time", packet.time }
        });
    }
};

struct ConnectionRefusedPacket {
    std::vector<std::string> errors;
};

template <>
struct matjson::Serialize<ConnectionRefusedPacket> {
    static geode::Result<ConnectionRefusedPacket> fromJson(const matjson::Value& value) {
        auto errors = value["errors"].as<std::vector<std::string>>().unwrapOr(std::vector<std::string>{});
        return geode::Ok(ConnectionRefusedPacket { errors });
    }

    static matjson::Value toJson(const ConnectionRefusedPacket& packet) {
        return matjson::makeObject({
            { "cmd", "ConnectionRefused" },
            { "errors", packet.errors }
        });
    }
};

struct ConnectedPacket {
    int team;
    int slot;
    std::vector<NetworkPlayer> players;
    std::vector<std::int64_t> missingLocations;
    std::vector<std::int64_t> checkedLocations;
    std::unordered_map<std::string, matjson::Value> slotData;
    std::unordered_map<int, NetworkSlot> slotInfo;
    int hintPoints;
};

template <>
struct matjson::Serialize<ConnectedPacket> {
    static geode::Result<ConnectedPacket> fromJson(const matjson::Value& value) {
        ConnectedPacket packet;
        GEODE_UNWRAP_INTO(packet.team, value["team"].asInt());
        GEODE_UNWRAP_INTO(packet.slot, value["slot"].asInt());
        GEODE_UNWRAP_INTO(packet.players, value["players"].as<std::vector<NetworkPlayer>>());
        GEODE_UNWRAP_INTO(packet.missingLocations, value["missing_locations"].as<std::vector<std::int64_t>>());
        GEODE_UNWRAP_INTO(packet.checkedLocations, value["checked_locations"].as<std::vector<std::int64_t>>());
        packet.slotData = value["slot_data"].as<std::unordered_map<std::string, matjson::Value>>().unwrapOr(
            std::unordered_map<std::string, matjson::Value> {}
        );
        GEODE_UNWRAP_INTO(packet.slotInfo, slotInfoFromJson(value["slot_info"]));
        GEODE_UNWRAP_INTO(packet.hintPoints, value["hint_points"].asInt());
        return geode::Ok(std::move(packet));
    }

    static matjson::Value toJson(const ConnectedPacket& packet) {
        return matjson::makeObject({
            { "cmd", "Connected" },
            { "team", packet.team },
            { "slot", packet.slot },
            { "players", packet.players },
            { "missing_locations", packet.missingLocations },
            { "checked_locations", packet.checkedLocations },
            { "slot_data", packet.slotData },
            { "slot_info", slotInfoToJson(packet.slotInfo) },
            { "hint_points", packet.hintPoints }
        });
    }
};

struct ReceivedItemsPacket {
    int index;
    std::vector<NetworkItem> items;
};

template <>
struct matjson::Serialize<ReceivedItemsPacket> {
    static geode::Result<ReceivedItemsPacket> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(int index, value["index"].asInt());
        GEODE_UNWRAP_INTO(auto items, value["items"].as<std::vector<NetworkItem>>());
        return geode::Ok(ReceivedItemsPacket { index, std::move(items) });
    }

    static matjson::Value toJson(const ReceivedItemsPacket& packet) {
        return matjson::makeObject({
            { "cmd", "ReceivedItems" },
            { "index", packet.index },
            { "items", packet.items }
        });
    }
};

struct LocationInfoPacket {
    std::vector<NetworkItem> locations;
};

template <>
struct matjson::Serialize<LocationInfoPacket> {
    static geode::Result<LocationInfoPacket> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(auto locations, value["locations"].as<std::vector<NetworkItem>>());
        return geode::Ok(LocationInfoPacket { std::move(locations) });
    }

    static matjson::Value toJson(const LocationInfoPacket& packet) {
        return matjson::makeObject({
            { "cmd", "LocationInfo" },
            { "locations", packet.locations }
        });
    }
};

struct RoomUpdatePacket {
    std::optional<NetworkVersion> version;
    std::optional<NetworkVersion> generatorVersion;
    std::optional<std::vector<std::string>> tags;
    std::optional<bool> password;
    std::optional<std::unordered_map<std::string, Permission>> permissions;
    std::optional<int> hintCost;
    std::optional<int> locationCheckPoints;
    std::optional<std::vector<std::string>> games;
    std::optional<std::unordered_map<std::string, std::string>> datapackageChecksums;
    std::optional<std::string> seedName;
    std::optional<double> time;
    std::optional<int> team;
    std::optional<int> slot;
    std::optional<std::vector<NetworkPlayer>> players;
    std::optional<std::vector<std::int64_t>> checkedLocations;
    std::optional<std::unordered_map<std::string, matjson::Value>> slotData;
    std::optional<std::unordered_map<int, NetworkSlot>> slotInfo;
    std::optional<int> hintPoints;
};

template <>
struct matjson::Serialize<RoomUpdatePacket> {
    static geode::Result<RoomUpdatePacket> fromJson(const matjson::Value& value) {
        RoomUpdatePacket packet;
        GEODE_UNWRAP_INTO(packet.version, value["version"].as<std::optional<NetworkVersion>>());
        GEODE_UNWRAP_INTO(packet.generatorVersion, value["generator_version"].as<std::optional<NetworkVersion>>());
        GEODE_UNWRAP_INTO(packet.tags, value["tags"].as<std::optional<std::vector<std::string>>>());
        GEODE_UNWRAP_INTO(packet.password, value["password"].as<std::optional<bool>>());
        GEODE_UNWRAP_INTO(packet.permissions, value["permissions"].as<std::optional<std::unordered_map<std::string, Permission>>>());
        GEODE_UNWRAP_INTO(packet.hintCost, value["hint_cost"].as<std::optional<int>>());
        GEODE_UNWRAP_INTO(packet.locationCheckPoints, value["location_check_points"].as<std::optional<int>>());
        GEODE_UNWRAP_INTO(packet.games, value["games"].as<std::optional<std::vector<std::string>>>());
        GEODE_UNWRAP_INTO(packet.datapackageChecksums, value["datapackage_checksums"].as<std::optional<std::unordered_map<std::string, std::string>>>());
        GEODE_UNWRAP_INTO(packet.seedName, value["seed_name"].as<std::optional<std::string>>());
        GEODE_UNWRAP_INTO(packet.time, value["time"].as<std::optional<double>>());
        GEODE_UNWRAP_INTO(packet.team, value["team"].as<std::optional<int>>());
        GEODE_UNWRAP_INTO(packet.slot, value["slot"].as<std::optional<int>>());
        GEODE_UNWRAP_INTO(packet.players, value["players"].as<std::optional<std::vector<NetworkPlayer>>>());
        GEODE_UNWRAP_INTO(packet.checkedLocations, value["checked_locations"].as<std::optional<std::vector<std::int64_t>>>());
        GEODE_UNWRAP_INTO(packet.slotData, value["slot_data"].as<std::optional<std::unordered_map<std::string, matjson::Value>>>());
        if (value.contains("slot_info")) {
            GEODE_UNWRAP_INTO(auto slotInfo, slotInfoFromJson(value["slot_info"]));
            packet.slotInfo = std::move(slotInfo);
        }
        GEODE_UNWRAP_INTO(packet.hintPoints, value["hint_points"].as<std::optional<int>>());
        return geode::Ok(std::move(packet));
    }

    static matjson::Value toJson(const RoomUpdatePacket& packet) {
        auto json = matjson::makeObject({
            { "cmd", "RoomUpdate" }
        });
        if (packet.version) json["version"] = packet.version.value();
        if (packet.generatorVersion) json["generator_version"] = packet.generatorVersion.value();
        if (packet.tags) json["tags"] = packet.tags.value();
        if (packet.password) json["password"] = packet.password.value();
        if (packet.permissions) json["permissions"] = packet.permissions.value();
        if (packet.hintCost) json["hint_cost"] = packet.hintCost.value();
        if (packet.locationCheckPoints) json["location_check_points"] = packet.locationCheckPoints.value();
        if (packet.games) json["games"] = packet.games.value();
        if (packet.datapackageChecksums) json["datapackage_checksums"] = packet.datapackageChecksums.value();
        if (packet.seedName) json["seed_name"] = packet.seedName.value();
        if (packet.time) json["time"] = packet.time.value();
        if (packet.team) json["team"] = packet.team.value();
        if (packet.slot) json["slot"] = packet.slot.value();
        if (packet.players) json["players"] = packet.players.value();
        if (packet.checkedLocations) json["checked_locations"] = packet.checkedLocations.value();
        if (packet.slotData) json["slot_data"] = packet.slotData.value();
        if (packet.slotInfo) {
            json["slot_info"] = slotInfoToJson(packet.slotInfo.value());
        }
        if (packet.hintPoints) json["hint_points"] = packet.hintPoints.value();
        return json;
    }
};

struct PrintJSONPacket {
    std::vector<JSONMessagePart> data;
    std::optional<std::string> type;
    std::optional<int> receiving;
    std::optional<NetworkItem> item;
    std::optional<bool> found;
    std::optional<int> team;
    std::optional<int> slot;
    std::optional<std::string> message;
    std::optional<std::vector<std::string>> tags;
    std::optional<int> countdown;
};

template <>
struct matjson::Serialize<PrintJSONPacket> {
    static geode::Result<PrintJSONPacket> fromJson(const matjson::Value& value) {
        PrintJSONPacket packet;
        GEODE_UNWRAP_INTO(packet.data, value["data"].as<std::vector<JSONMessagePart>>());
        GEODE_UNWRAP_INTO(packet.type, value["type"].as<std::optional<std::string>>());
        GEODE_UNWRAP_INTO(packet.receiving, value["receiving"].as<std::optional<int>>());
        GEODE_UNWRAP_INTO(packet.item, value["item"].as<std::optional<NetworkItem>>());
        GEODE_UNWRAP_INTO(packet.found, value["found"].as<std::optional<bool>>());
        GEODE_UNWRAP_INTO(packet.team, value["team"].as<std::optional<int>>());
        GEODE_UNWRAP_INTO(packet.slot, value["slot"].as<std::optional<int>>());
        GEODE_UNWRAP_INTO(packet.message, value["message"].as<std::optional<std::string>>());
        GEODE_UNWRAP_INTO(packet.tags, value["tags"].as<std::optional<std::vector<std::string>>>());
        GEODE_UNWRAP_INTO(packet.countdown, value["countdown"].as<std::optional<int>>());
        return geode::Ok(std::move(packet));
    }

    static matjson::Value toJson(const PrintJSONPacket& packet) {
        auto json = matjson::makeObject({
            { "cmd", "PrintJSON" },
            { "data", packet.data }
        });
        if (packet.type) json["type"] = packet.type.value();
        if (packet.receiving) json["receiving"] = packet.receiving.value();
        if (packet.item) json["item"] = packet.item.value();
        if (packet.found) json["found"] = packet.found.value();
        if (packet.team) json["team"] = packet.team.value();
        if (packet.slot) json["slot"] = packet.slot.value();
        if (packet.message) json["message"] = packet.message.value();
        if (packet.tags) json["tags"] = packet.tags.value();
        if (packet.countdown) json["countdown"] = packet.countdown.value();
        return json;
    }
};

struct DataPackagePacket {
    DataPackageObject data;
};

template <>
struct matjson::Serialize<DataPackagePacket> {
    static geode::Result<DataPackagePacket> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(auto data, value["data"].as<DataPackageObject>());
        return geode::Ok(DataPackagePacket { std::move(data) });
    }

    static matjson::Value toJson(const DataPackagePacket& packet) {
        return matjson::makeObject({
            { "cmd", "DataPackage" },
            { "data", packet.data }
        });
    }
};

struct BouncedPacket {
    std::optional<std::vector<int>> teams;
    std::optional<std::vector<std::string>> games;
    std::optional<std::vector<int>> slots;
    std::optional<std::vector<std::string>> tags;
    std::optional<std::string> chainOperator;
    std::optional<matjson::Value> data;
};

template <>
struct matjson::Serialize<BouncedPacket> {
    static geode::Result<BouncedPacket> fromJson(const matjson::Value& value) {
        BouncedPacket packet;
        GEODE_UNWRAP_INTO(packet.teams, value["teams"].as<std::optional<std::vector<int>>>());
        GEODE_UNWRAP_INTO(packet.games, value["games"].as<std::optional<std::vector<std::string>>>());
        GEODE_UNWRAP_INTO(packet.slots, value["slots"].as<std::optional<std::vector<int>>>());
        GEODE_UNWRAP_INTO(packet.tags, value["tags"].as<std::optional<std::vector<std::string>>>());
        GEODE_UNWRAP_INTO(packet.chainOperator, value["operator"].as<std::optional<std::string>>());
        GEODE_UNWRAP_INTO(packet.data, value["data"].as<std::optional<matjson::Value>>());
        return geode::Ok(std::move(packet));
    }

    static matjson::Value toJson(const BouncedPacket& packet) {
        auto json = matjson::makeObject({
            { "cmd", "Bounced" }
        });
        if (packet.teams) json["teams"] = packet.teams.value();
        if (packet.games) json["games"] = packet.games.value();
        if (packet.slots) json["slots"] = packet.slots.value();
        if (packet.tags) json["tags"] = packet.tags.value();
        if (packet.chainOperator) json["operator"] = packet.chainOperator.value();
        if (packet.data) json["data"] = packet.data.value();
        return json;
    }
};

struct InvalidPacketPacket {
    std::string type;
    std::optional<std::string> originalCmd;
    std::string text;
};

template <>
struct matjson::Serialize<InvalidPacketPacket> {
    static geode::Result<InvalidPacketPacket> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(std::string type, value["type"].asString());
        GEODE_UNWRAP_INTO(auto originalCmd, value["original_cmd"].as<std::optional<std::string>>());
        GEODE_UNWRAP_INTO(std::string text, value["text"].asString());
        return geode::Ok(InvalidPacketPacket { type, originalCmd, text });
    }

    static matjson::Value toJson(const InvalidPacketPacket& packet) {
        return matjson::makeObject({
            { "cmd", "InvalidPacket" },
            { "type", packet.type },
            { "original_cmd", packet.originalCmd.has_value() ? matjson::Value(packet.originalCmd.value()) : matjson::Value(nullptr) },
            { "text", packet.text }
        });
    }
};

struct RetrievedPacket {
    std::unordered_map<std::string, matjson::Value> keys;
};

template <>
struct matjson::Serialize<RetrievedPacket> {
    static geode::Result<RetrievedPacket> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(auto keys, value["keys"].as<std::unordered_map<std::string, matjson::Value>>());
        return geode::Ok(RetrievedPacket { std::move(keys) });
    }

    static matjson::Value toJson(const RetrievedPacket& packet) {
        return matjson::makeObject({
            { "cmd", "Retrieved" },
            { "keys", packet.keys }
        });
    }
};

struct SetReplyPacket {
    std::string key;
    matjson::Value value;
    std::optional<matjson::Value> originalValue;
    int slot;
};

template <>
struct matjson::Serialize<SetReplyPacket> {
    static geode::Result<SetReplyPacket> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(std::string key, value["key"].asString());
        GEODE_UNWRAP_INTO(auto originalValue, value["original_value"].as<std::optional<matjson::Value>>());
        GEODE_UNWRAP_INTO(int slot, value["slot"].asInt());
        return geode::Ok(SetReplyPacket { key, value["value"], originalValue, slot });
    }

    static matjson::Value toJson(const SetReplyPacket& packet) {
        auto json = matjson::makeObject({
            { "cmd", "SetReply" },
            { "key", packet.key },
            { "value", packet.value },
            { "slot", packet.slot }
        });
        if (packet.originalValue) json["original_value"] = packet.originalValue.value();
        return json;
    }
};


















struct ConnectPacket {
    std::string password;
    std::string game;
    std::string name;
    std::string uuid;
    NetworkVersion version;
    int itemsHandling;
    std::vector<std::string> tags;
    bool slotData;
};

template <>
struct matjson::Serialize<ConnectPacket> {
    static geode::Result<ConnectPacket> fromJson(const matjson::Value& value) {
        ConnectPacket packet;
        GEODE_UNWRAP_INTO(packet.password, value["password"].asString());
        GEODE_UNWRAP_INTO(packet.game, value["game"].asString());
        GEODE_UNWRAP_INTO(packet.name, value["name"].asString());
        GEODE_UNWRAP_INTO(packet.uuid, value["uuid"].asString());
        GEODE_UNWRAP_INTO(packet.version, value["version"].as<NetworkVersion>());
        GEODE_UNWRAP_INTO(packet.itemsHandling, value["items_handling"].asInt());
        GEODE_UNWRAP_INTO(packet.tags, value["tags"].as<std::vector<std::string>>());
        GEODE_UNWRAP_INTO(packet.slotData, value["slot_data"].asBool());
        return geode::Ok(std::move(packet));
    }

    static matjson::Value toJson(const ConnectPacket& packet) {
        return matjson::makeObject({
            { "cmd", "Connect" },
            { "password", packet.password },
            { "game", packet.game },
            { "name", packet.name },
            { "uuid", packet.uuid },
            { "version", packet.version },
            { "items_handling", packet.itemsHandling },
            { "tags", packet.tags },
            { "slot_data", packet.slotData }
        });
    }
};

struct ConnectUpdatePacket {
    int itemsHandling;
    std::vector<std::string> tags;
};

template <>
struct matjson::Serialize<ConnectUpdatePacket> {
    static geode::Result<ConnectUpdatePacket> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(int itemsHandling, value["items_handling"].asInt());
        GEODE_UNWRAP_INTO(auto tags, value["tags"].as<std::vector<std::string>>());
        return geode::Ok(ConnectUpdatePacket { itemsHandling, std::move(tags) });
    }

    static matjson::Value toJson(const ConnectUpdatePacket& packet) {
        return matjson::makeObject({
            { "cmd", "ConnectUpdate" },
            { "items_handling", packet.itemsHandling },
            { "tags", packet.tags }
        });
    }
};

struct SyncPacket {};

template <>
struct matjson::Serialize<SyncPacket> {
    static geode::Result<SyncPacket> fromJson(const matjson::Value&) {
        return geode::Ok(SyncPacket {});
    }

    static matjson::Value toJson(const SyncPacket&) {
        return matjson::makeObject({
            { "cmd", "Sync" }
        });
    }
};

struct LocationChecksPacket {
    std::vector<std::int64_t> locations;
};

template <>
struct matjson::Serialize<LocationChecksPacket> {
    static geode::Result<LocationChecksPacket> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(auto locations, value["locations"].as<std::vector<std::int64_t>>());
        return geode::Ok(LocationChecksPacket { std::move(locations) });
    }

    static matjson::Value toJson(const LocationChecksPacket& packet) {
        return matjson::makeObject({
            { "cmd", "LocationChecks" },
            { "locations", packet.locations }
        });
    }
};

struct LocationScoutsPacket {
    std::vector<std::int64_t> locations;
    int createAsHint;
};

template <>
struct matjson::Serialize<LocationScoutsPacket> {
    static geode::Result<LocationScoutsPacket> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(auto locations, value["locations"].as<std::vector<std::int64_t>>());
        auto createAsHint = value["create_as_hint"].as<int>().unwrapOr(0);
        return geode::Ok(LocationScoutsPacket { std::move(locations), createAsHint });
    }

    static matjson::Value toJson(const LocationScoutsPacket& packet) {
        return matjson::makeObject({
            { "cmd", "LocationScouts" },
            { "locations", packet.locations },
            { "create_as_hint", packet.createAsHint }
        });
    }
};

struct CreateHintsPacket {
    std::vector<std::int64_t> locations;
    std::optional<int> player;
    std::optional<HintStatus> status;
};

template <>
struct matjson::Serialize<CreateHintsPacket> {
    static geode::Result<CreateHintsPacket> fromJson(const matjson::Value& value) {
        CreateHintsPacket packet;
        GEODE_UNWRAP_INTO(packet.locations, value["locations"].as<std::vector<std::int64_t>>());
        GEODE_UNWRAP_INTO(packet.player, value["player"].as<std::optional<int>>());
        GEODE_UNWRAP_INTO(packet.status, value["status"].as<std::optional<HintStatus>>());
        return geode::Ok(std::move(packet));
    }

    static matjson::Value toJson(const CreateHintsPacket& packet) {
        auto json = matjson::makeObject({
            { "cmd", "CreateHints" },
            { "locations", packet.locations }
        });
        if (packet.player) json["player"] = packet.player.value();
        if (packet.status) json["status"] = packet.status.value();
        return json;
    }
};

struct UpdateHintPacket {
    int player;
    std::int64_t location;
    std::optional<HintStatus> status;
};

template <>
struct matjson::Serialize<UpdateHintPacket> {
    static geode::Result<UpdateHintPacket> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(int player, value["player"].asInt());
        GEODE_UNWRAP_INTO(std::int64_t location, value["location"].asInt());
        GEODE_UNWRAP_INTO(auto status, value["status"].as<std::optional<HintStatus>>());
        return geode::Ok(UpdateHintPacket { player, location, status });
    }

    static matjson::Value toJson(const UpdateHintPacket& packet) {
        auto json = matjson::makeObject({
            { "cmd", "UpdateHint" },
            { "player", packet.player },
            { "location", packet.location }
        });
        if (packet.status) json["status"] = packet.status.value();
        return json;
    }
};

struct StatusUpdatePacket {
    ClientStatus status;
};

template <>
struct matjson::Serialize<StatusUpdatePacket> {
    static geode::Result<StatusUpdatePacket> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(ClientStatus status, value["status"].as<ClientStatus>());
        return geode::Ok(StatusUpdatePacket { status });
    }

    static matjson::Value toJson(const StatusUpdatePacket& packet) {
        return matjson::makeObject({
            { "cmd", "StatusUpdate" },
            { "status", packet.status }
        });
    }
};

struct SayPacket {
    std::string text;
};

template <>
struct matjson::Serialize<SayPacket> {
    static geode::Result<SayPacket> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(std::string text, value["text"].asString());
        return geode::Ok(SayPacket { text });
    }

    static matjson::Value toJson(const SayPacket& packet) {
        return matjson::makeObject({
            { "cmd", "Say" },
            { "text", packet.text }
        });
    }
};

struct GetDataPackagePacket {
    std::optional<std::vector<std::string>> games;
};

template <>
struct matjson::Serialize<GetDataPackagePacket> {
    static geode::Result<GetDataPackagePacket> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(auto games, value["games"].as<std::optional<std::vector<std::string>>>());
        return geode::Ok(GetDataPackagePacket { std::move(games) });
    }

    static matjson::Value toJson(const GetDataPackagePacket& packet) {
        auto json = matjson::makeObject({
            { "cmd", "GetDataPackage" }
        });
        if (packet.games) json["games"] = packet.games.value();
        return json;
    }
};

struct BouncePacket {
    std::optional<std::vector<int>> teams;
    std::optional<std::vector<std::string>> games;
    std::optional<std::vector<int>> slots;
    std::optional<std::vector<std::string>> tags;
    std::optional<std::string> chainOperator;
    std::optional<matjson::Value> data;
};

template <>
struct matjson::Serialize<BouncePacket> {
    static geode::Result<BouncePacket> fromJson(const matjson::Value& value) {
        BouncePacket packet;
        GEODE_UNWRAP_INTO(packet.teams, value["teams"].as<std::optional<std::vector<int>>>());
        GEODE_UNWRAP_INTO(packet.games, value["games"].as<std::optional<std::vector<std::string>>>());
        GEODE_UNWRAP_INTO(packet.slots, value["slots"].as<std::optional<std::vector<int>>>());
        GEODE_UNWRAP_INTO(packet.tags, value["tags"].as<std::optional<std::vector<std::string>>>());
        GEODE_UNWRAP_INTO(packet.chainOperator, value["operator"].as<std::optional<std::string>>());
        GEODE_UNWRAP_INTO(packet.data, value["data"].as<std::optional<matjson::Value>>());
        return geode::Ok(std::move(packet));
    }

    static matjson::Value toJson(const BouncePacket& packet) {
        auto json = matjson::makeObject({
            { "cmd", "Bounce" }
        });
        if (packet.teams) json["teams"] = packet.teams.value();
        if (packet.games) json["games"] = packet.games.value();
        if (packet.slots) json["slots"] = packet.slots.value();
        if (packet.tags) json["tags"] = packet.tags.value();
        if (packet.chainOperator) json["operator"] = packet.chainOperator.value();
        if (packet.data) json["data"] = packet.data.value();
        return json;
    }
};

struct GetPacket {
    std::vector<std::string> keys;
};

template <>
struct matjson::Serialize<GetPacket> {
    static geode::Result<GetPacket> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(auto keys, value["keys"].as<std::vector<std::string>>());
        return geode::Ok(GetPacket { std::move(keys) });
    }

    static matjson::Value toJson(const GetPacket& packet) {
        return matjson::makeObject({
            { "cmd", "Get" },
            { "keys", packet.keys }
        });
    }
};

struct SetPacket {
    std::string key;
    matjson::Value defaultValue;
    bool wantReply;
    std::vector<DataStorageOperation> operations;
};

template <>
struct matjson::Serialize<SetPacket> {
    static geode::Result<SetPacket> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(std::string key, value["key"].asString());
        auto wantReply = value["want_reply"].as<bool>().unwrapOr(false);
        GEODE_UNWRAP_INTO(auto operations, value["operations"].as<std::vector<DataStorageOperation>>());
        return geode::Ok(SetPacket { key, value["default"], wantReply, std::move(operations) });
    }

    static matjson::Value toJson(const SetPacket& packet) {
        return matjson::makeObject({
            { "cmd", "Set" },
            { "key", packet.key },
            { "default", packet.defaultValue },
            { "want_reply", packet.wantReply },
            { "operations", packet.operations }
        });
    }
};

struct SetNotifyPacket {
    std::vector<std::string> keys;
};

template <>
struct matjson::Serialize<SetNotifyPacket> {
    static geode::Result<SetNotifyPacket> fromJson(const matjson::Value& value) {
        GEODE_UNWRAP_INTO(auto keys, value["keys"].as<std::vector<std::string>>());
        return geode::Ok(SetNotifyPacket { std::move(keys) });
    }

    static matjson::Value toJson(const SetNotifyPacket& packet) {
        return matjson::makeObject({
            { "cmd", "SetNotify" },
            { "keys", packet.keys }
        });
    }
};
