#include <Geode/utils/async.hpp>
#include <arc/sync/mpsc.hpp>
#include <arc/future/Select.hpp>
#include <asp/iter/std.hpp>
#include <wsx/AsyncClient.hpp>
#include "events/Connection.hpp"
#include "events/Gameplay.hpp"
#include "events/Socket.hpp"
#include "utils/arc_utils.hpp"
#include "structs.hpp"

// https://github.com/ArchipelagoMW/Archipelago/blob/main/docs/network%20protocol.md
// x Client establishes WebSocket connection to Archipelago server.
// Server accepts connection and responds with a RoomInfo packet.
// TODO:? Client may send a GetDataPackage packet.
// Server sends a DataPackage packet in return. (If the client sent GetDataPackage.)
// x Client sends Connect packet in order to authenticate with the server.
// Server validates the client's packet and responds with Connected or ConnectionRefused.
// TODO: Server may send ReceivedItems to the client, in the case that the client is missing items that are queued up for it.
// TODO: Server sends PrintJSON to all players to notify them of the new client connection.

arc::Future<void> connect(ap::ConnectionData data) {
    auto info = (co_await AsyncOnceEvent<matjson::Value>(ap::ReceivedSocketPacketEvent("RoomInfo")).recv()).unwrapOrDefault().as<RoomInfoPacket>().unwrapOrDefault();
    if (std::find(info.games.begin(), info.games.end(), "Geometry Dash") == info.games.end()) {
        geode::log::warn("This server does not have GD as a game!");
        ap::AuthenticationErroredEvent().send({ "Internal#NoGD" });
        co_return;
    }

    if (info.password && data.password.empty()) {
        geode::log::warn("Password required but none provided");
        ap::AuthenticationErroredEvent().send({ "Internal#PasswordRequired" });
        co_return;
    }

    // no clue if this can be global, I hope so?
    auto uuid = geode::Mod::get()->getSavedValue("uuid", geode::utils::random::generateUUID());
    ap::SendSocketDataEvent().send(ConnectPacket{
        .password = data.password,
        .game = "Geometry Dash",
        .name = data.slot,
        .uuid = uuid,
        .version = NetworkVersion{ 0, 6, 7 },
        .itemsHandling = (int)(ItemsHandlingFlags::OtherWorlds | ItemsHandlingFlags::OwnWorld | ItemsHandlingFlags::StartingInventory),
        .tags = { "DeathLink" }, // TODO: ??
        .slotData = true
    });

    co_await arc::select(
        arc::selectee(
            AsyncOnceEvent<matjson::Value>(ap::ReceivedSocketPacketEvent("Connected")).recv(),
            [info = std::move(info)](geode::Result<matjson::Value, arc::chan::ClosedError> res) -> arc::Future<void> {
                if (res.isErr()) co_return; // ???
                auto data = res.unwrap().as<ConnectedPacket>().unwrapOrDefault();
                ap::ConnectedEvent().send(data, info);
            }
        ),

        arc::selectee(
            AsyncOnceEvent<matjson::Value>(ap::ReceivedSocketPacketEvent("ConnectionRefused")).recv(),
            [](geode::Result<matjson::Value, arc::chan::ClosedError> res) -> arc::Future<void> {
                if (res.isErr()) co_return; // ???
                auto data = res.unwrap().as<ConnectionRefusedPacket>().unwrapOrDefault();
                ap::AuthenticationErroredEvent().send(std::move(data.errors));
            }
        )
    );
}

/**
 * Handles converting events to websocket packets etc
 */
arc::Future<void> socket(ap::ConnectionData data) {
    auto result = co_await wsx::connectAsync(fmt::format("ws://{}/", data.address));
    if (result.isErr()) {
        geode::log::warn("Failed to connect to AP: {}", result.unwrapErr());
        ap::ConnectionErroredEvent().send(result.unwrapErr());
        co_return;
    }

    auto socket = std::move(result).unwrap();
    auto chan = arc::mpsc::channel<matjson::Value>();

    ap::ConnectionEstablishedEvent().send();

    bool running = true;

    auto disconnectListener = ap::DisconnectEvent().listen([&running]() {
        geode::log::info("Disconnected (manually)!");
        running = false;
    });

    auto dataListener = ap::SendSocketDataEvent().listen([&chan, &running](matjson::Value data) {
        // code in this callback is SYNC code so we can't call socket.send since it's ASYNC
        // send to the channel so it can be listened to from the async code and polled properly
        auto res = chan.trySend(std::move(data));
        if (res.isErr()) {
            geode::log::warn("internal channel full?");
            ap::MessageEvent().send(ap::MessageType::Client, "Disconnected from Archipelago: Unknown (internal channel full?).");
            running = false;
            return;
        }
    });

    geode::async::spawn(::connect(data));

    while (running) {
        // this is literally object 1268
        co_await arc::select(
            arc::selectee(chan.recv(), [&running, &socket](geode::Result<matjson::Value, arc::chan::ClosedError> res) -> arc::Future<>  {
                // needs to send message to ap server
                if (res.isErr()) {
                    geode::log::warn("internal channel closed (somehow)");
                    ap::MessageEvent().send(ap::MessageType::Client, "Disconnected from Archipelago: Unknown (internal channel closed?).");
                    running = false;
                    co_return;
                }

                (void)co_await socket.send(res.unwrap().dump(matjson::NO_INDENTATION));
            }),

            arc::selectee(socket.recv(), [&running](geode::Result<wsx::Message> res) -> arc::Future<>  {
                // received message from ap server
                if (res.isErr()) {
                    geode::log::warn("message receive error {}", res.unwrapErr());
                    ap::MessageEvent().send(ap::MessageType::Client, fmt::format("Disconnected from Archipelago: {} (message receive error).", res.unwrapErr()));
                    running = false;
                    co_return;
                }

                auto message = res.unwrap();
                if (!message.isText()) co_return; // ignore

                auto parseRes = matjson::parse(message.text());
                if (parseRes.isErr()) {
                    geode::log::warn("Invalid JSON data from server (not json): {}", message.text());
                    co_return;
                }

                auto data = parseRes.unwrap();
                if (!data.isArray()) {
                    geode::log::warn("Invalid JSON data from server (not array): {}", message.text());
                    co_return;
                }

                for (matjson::Value& packet : data) {
                    if (!packet.contains("cmd") || !packet["cmd"].isString()) continue; // ???
                    ap::ReceivedSocketPacketEvent(packet.get<std::string>("cmd").unwrap()).send(packet);
                }
            })
        );
    }

    ap::DisconnectedEvent().send();
}

$on_mod(Loaded) {
    ap::ConnectEvent().listen([](ap::ConnectionData data) {
        geode::async::runtime().spawn(socket(data));
    }).leak();
}
