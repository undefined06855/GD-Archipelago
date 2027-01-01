#include <Geode/utils/async.hpp>
#include <arc/sync/mpsc.hpp>
#include <arc/future/Select.hpp>
#include <arc/future/UtilPollables.hpp>
#include <arc/time/Sleep.hpp>
#include <asp/iter/std.hpp>
#include <wsx/AsyncClient.hpp>
#include "archipelago/events/Connection.hpp"
#include "archipelago/events/Gameplay.hpp"
#include "archipelago/events/Socket.hpp"
#include "utils/arc_utils.hpp"
#include "archipelago/data/packets.hpp"

// https://github.com/ArchipelagoMW/Archipelago/blob/main/docs/network%20protocol.md
// x Client establishes WebSocket connection to Archipelago server.
// x Server accepts connection and responds with a RoomInfo packet.
// TODO:? Client may send a GetDataPackage packet.
// TODO:? Server sends a DataPackage packet in return. (If the client sent GetDataPackage.)
// x Client sends Connect packet in order to authenticate with the server.
// x Server validates the client's packet and responds with Connected or ConnectionRefused.
// TODO: Server may send ReceivedItems to the client, in the case that the client is missing items that are queued up for it.
// Server sends PrintJSON to all players to notify them of the new client connection.

arc::Future<void> connect(ConnectionData data) {
    auto info = (co_await ap::AsyncOnceEvent<matjson::Value>(ReceivedSocketPacketEvent("RoomInfo")).recv()).unwrapOrDefault().as<RoomInfoPacket>().unwrapOrDefault();

    // dont think this check strictly needs to exist since itll fail after ConnectPacket anyway but this is a simple check
    if (std::find(info.games.begin(), info.games.end(), "Geometry Dash") == info.games.end()) {
        geode::log::warn("This server does not have GD as a game!");
        geode::Loader::get()->queueInMainThread([] {
            AuthenticationErroredEvent().send({ "Internal#NoGD" });
        });
        co_return;
    }

    // again not required but might as well check early
    if (info.password && data.password.empty()) {
        geode::log::warn("Password required but none provided");
        geode::Loader::get()->queueInMainThread([] {
            AuthenticationErroredEvent().send({ "Internal#PasswordRequired" });
        });
        co_return;
    }

    // no clue if uuid should be global, I hope so?
    auto uuid = geode::Mod::get()->getSavedValue("uuid", geode::utils::random::generateUUID());
    SendSocketDataEvent().send(ConnectPacket{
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
            ap::AsyncOnceEvent<matjson::Value>(ReceivedSocketPacketEvent("Connected")).recv(),
            [info = std::move(info)](geode::Result<matjson::Value, arc::chan::ClosedError> res) -> arc::Future<void> {
                if (res.isErr()) co_return; // ???
                auto data = res.unwrap().as<ConnectedPacket>().unwrapOrDefault();

                geode::Loader::get()->queueInMainThread([data = std::move(data), info = std::move(info)]() {
                    ConnectedEvent().send(data, info);
                });

                // optional
                SendSocketDataEvent().send(StatusUpdatePacket{
                    .status = ClientStatus::Playing
                });

                // re-send ReceivedItems because by the time we receive it since it's in the same block as Connected,
                // the GlobalState won't be around at this time to accept it
                auto itemsData = co_await ap::AsyncOnceEvent<matjson::Value>(ReceivedSocketPacketEvent("ReceivedItems")).recv();
                geode::Loader::get()->queueInMainThread([itemsData = std::move(itemsData)] {
                geode::Loader::get()->queueInMainThread([itemsData = std::move(itemsData)] {
                    ReceivedSocketPacketEvent("ReceivedItems").send(itemsData.unwrapOrDefault());
                });
                });
            }
        ),

        arc::selectee(
            ap::AsyncOnceEvent<matjson::Value>(ReceivedSocketPacketEvent("ConnectionRefused")).recv(),
            [](geode::Result<matjson::Value, arc::chan::ClosedError> res) -> arc::Future<void> {
                if (res.isErr()) co_return; // ???
                auto data = res.unwrap().as<ConnectionRefusedPacket>().unwrapOrDefault();
                geode::Loader::get()->queueInMainThread([data = std::move(data)]() {
                    AuthenticationErroredEvent().send(std::move(data.errors));
                });
            }
        )
    );
}

// Handles converting events to websocket packets etc
arc::Future<void> socket(ConnectionData data) {
    auto result = co_await wsx::connectAsync(fmt::format("ws://{}/", data.address));
    if (result.isErr()) {
        geode::log::warn("Failed to connect to AP at {}: {}", data.address, result.unwrapErr());
        geode::Loader::get()->queueInMainThread([result = std::move(result)]() {
            ConnectionErroredEvent().send(result.unwrapErr());
        });
        co_return;
    }

    auto socket = std::move(result).unwrap();
    auto chan = arc::mpsc::channel<matjson::Value>();
    auto disconnectFlag = arc::mpsc::channel<std::monostate>();

    geode::Loader::get()->queueInMainThread([] {
        ConnectionEstablishedEvent().send();
    });

    auto disconnectListener = DisconnectEvent().listen([&disconnectFlag]() {
        geode::log::info("Disconnected (manually)!");
        (void)disconnectFlag.trySend({});
    });

    auto dataListener = SendSocketDataEvent().listen([&chan, &disconnectFlag](matjson::Value data) {
        // code in this callback is SYNC code and in some random thread so we can't call socket.send since it's ASYNC
        // send to the channel so it can be listened to from the async code and polled properly in the correct thread
        geode::log::trace("sending data:\n{}", data.dump());
        geode::log::trace("send step 1");
        auto res = chan.trySend(std::move(data));
        if (res.isErr()) {
            geode::log::warn("internal channel full?");
            geode::Loader::get()->queueInMainThread([] {
                MessageEvent().send(MessageType::Client, "Disconnected from Archipelago: Unknown (internal channel full?).");
            });
            (void)disconnectFlag.trySend({});
        }
    });

    geode::async::spawn(::connect(data));

    bool running = true;
    while (running) {
        geode::log::trace("continue");
        // this is literally object 1268 but cooler
        co_await arc::select(
            arc::selectee(disconnectFlag.recv(), [&running](auto) -> arc::Future<> {
                geode::log::trace("disconnect flag");
                running = false;
                co_return;
            }),

            arc::selectee(arc::sleep(asp::Duration::fromSecs(5)), [&running, &socket] -> arc::Future<> {
                auto res = co_await socket.ping();
                if (res.isErr()) {
                    geode::log::warn("ping failed: {}", res.unwrapErr());
                    geode::Loader::get()->queueInMainThread([res = std::move(res)] {
                        MessageEvent().send(MessageType::Client, fmt::format("Disconnected from Archipelago: Ping failed: {}.", res.unwrapErr()));
                    });

                    running = false;
                }

                co_return;
            }),

            arc::selectee(chan.recv(), [&running, &socket](geode::Result<matjson::Value, arc::chan::ClosedError> res) -> arc::Future<> {
                geode::log::trace("send step 2");

                // needs to send message to ap server
                if (res.isErr()) {
                    geode::log::warn("internal channel closed (somehow)");
                    geode::Loader::get()->queueInMainThread([] {
                        MessageEvent().send(MessageType::Client, "Disconnected from Archipelago: Unknown (internal channel closed?).");
                    });

                    running = false;
                    co_return;
                }

                geode::log::trace("send step 3");

                // archipelago wants an array of our packets, but i developed the events with a one-packet-per-event
                // mindset, so we need to wrap in an array containing one element (the packet)
                (void)co_await socket.send(fmt::format("[{}]", res.unwrap().dump(matjson::NO_INDENTATION)));
            }),

            arc::selectee(socket.recv(), [&running](geode::Result<wsx::Message> res) -> arc::Future<> {
                // received message from ap server
                if (res.isErr()) {
                    geode::log::warn("message receive error {}", res.unwrapErr());
                    geode::Loader::get()->queueInMainThread([res = std::move(res)]() {
                        MessageEvent().send(MessageType::Client, fmt::format("Disconnected from Archipelago: {} (message receive error).", res.unwrapErr()));
                    });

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

                geode::log::trace("received:\n{}", data.dump());

                for (matjson::Value& packet : data) {
                    if (!packet.contains("cmd") || !packet["cmd"].isString()) continue; // ???
                    geode::Loader::get()->queueInMainThread([packet = std::move(packet)]() {
                        ReceivedSocketPacketEvent(packet.get<std::string>("cmd").unwrap()).send(packet);
                    });
                }

                co_return;
            })
        );
    }

    geode::log::trace("sending disconnected event next frame");
    geode::Loader::get()->queueInMainThread([data = std::move(data)]() {
        DisconnectedEvent().send();
    });
}

$on_mod(Loaded) {
    ConnectEvent().listen([](ConnectionData data) {
        geode::async::runtime().spawn(::socket(data));
    }).leak();
}
