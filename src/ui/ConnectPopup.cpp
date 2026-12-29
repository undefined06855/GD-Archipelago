#include "ConnectPopup.hpp"
#include "archipelago/events/Connection.hpp"
#include "archipelago/events/Gameplay.hpp"
#include "archipelago/GlobalState.hpp"
#include "ui/ConnectionInfoPopup.hpp"

ConnectPopup* ConnectPopup::create() {
    auto ret = new ConnectPopup;
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}

bool ConnectPopup::init() {
    if (!Popup::init(320.f, 225.f)) return false;

    this->setTitle("Connect to Archipelago");
    this->setID("ConnectPopup"_spr);

    auto serverLabel = geode::Label::create("Server", "bigFont.fnt");
    serverLabel->setID("server-label");
    serverLabel->setScale(.5f);
    serverLabel->setAnchorPoint({ 0.f, .5f });
    m_mainLayer->addChildAtPosition(serverLabel, geode::Anchor::Top, { -148.f, -52.f });

    auto hostInput = geode::TextInput::create(150.f, "archipelago.gg");
    hostInput->setID("host-input");
    hostInput->setString(geode::Mod::get()->getSavedValue<std::string>("last-host", "archipelago.gg"));
    hostInput->setCommonFilter(geode::CommonFilter::ID);
    m_mainLayer->addChildAtPosition(hostInput, geode::Anchor::Top, { 15.f, -53.f });

    auto colon = geode::Label::create(":", "bigFont.fnt");
    colon->setID("colon");
    colon->setScale(.5f);
    m_mainLayer->addChildAtPosition(colon, geode::Anchor::Top, { 96.f, -53.f });

    auto portInput = geode::TextInput::create(40.f, "38281");
    portInput->setID("port-input");
    portInput->setFilter("0123456789");
    portInput->setString(geode::Mod::get()->getSavedValue<std::string>("last-port", "38281"));
    m_mainLayer->addChildAtPosition(portInput, geode::Anchor::Top, { 122.f, -53.f });

    auto usernameLabel = geode::Label::create("Username", "bigFont.fnt");
    usernameLabel->setID("username-label");
    usernameLabel->setScale(.5f);
    usernameLabel->setAnchorPoint({ 0.f, .5f });
    m_mainLayer->addChildAtPosition(usernameLabel, geode::Anchor::Top, { -148.f, -86.f });

    auto usernameInput = geode::TextInput::create(202.f, "GD Player");
    usernameInput->setID("username-input");
    usernameInput->setString(geode::Mod::get()->getSavedValue<std::string>("last-username", ""));
    m_mainLayer->addChildAtPosition(usernameInput, geode::Anchor::Top, { 41.f, -86.f });

    auto passwordLabel = geode::Label::create("Password", "bigFont.fnt");
    passwordLabel->setID("password-label");
    passwordLabel->setScale(.5f);
    passwordLabel->setAnchorPoint({ 0.f, .5f });
    m_mainLayer->addChildAtPosition(passwordLabel, geode::Anchor::Top, { -148.f, -119.f });

    auto passwordInput = geode::TextInput::create(202.f, "(none)");
    passwordInput->setID("password-input");
    passwordInput->setString(geode::Mod::get()->getSavedValue<std::string>("last-password", ""));
    passwordInput->setPasswordMode(true);
    m_mainLayer->addChildAtPosition(passwordInput, geode::Anchor::Top, { 41.f, -119.f });

    auto errorText = geode::Label::create("", "bigFont.fnt");
    errorText->setID("error-text");
    errorText->setBreakWords(true);
    errorText->setFitBox({ 296.f, 40.f }, .4f);
    errorText->setColor({ 243, 15, 15 });
    m_mainLayer->addChildAtPosition(errorText, geode::Anchor::Top, { 0.f, -155.f });

    auto loadingSpinner = geode::LoadingSpinner::create(20.f);
    loadingSpinner->setID("loading-spinner");
    loadingSpinner->setVisible(false);

    auto submitButton = geode::Button::createWithNode(
        ButtonSprite::create("Connect"),
        [=, this](geode::Button* button) {
            if (GlobalState::get()) {
                geode::log::warn("Already connected to Archipelago, preventing connection...");
                ConnectionInfoPopup::create()->show();
                this->onClose(nullptr);
                return;
            }

            loadingSpinner->setVisible(true);
            button->setEnabled(false);
            errorText->setString("");

            geode::Mod::get()->setSavedValue("last-host", hostInput->getString());
            geode::Mod::get()->setSavedValue("last-port", portInput->getString());
            geode::Mod::get()->setSavedValue("last-password", passwordInput->getString());
            geode::Mod::get()->setSavedValue("last-username", usernameInput->getString());

            this->addEventListener("cleanup-callback", geode::NodeEvent(this, geode::NodeEventType::OnCleanup), []() {
                DisconnectEvent().send();
            });

            ConnectEvent().send({
                .address = fmt::format("{}:{}", hostInput->getString(), portInput->getString()),
                .password = passwordInput->getString(),
                .slot = usernameInput->getString()
            });
        }
    );
    submitButton->setID("submit-button");
    submitButton->addChildAtPosition(loadingSpinner, geode::Anchor::Center);
    m_mainLayer->addChildAtPosition(submitButton, geode::Anchor::Bottom, { 0.f, 24.f });

    this->addEventListener(AuthenticationErroredEvent(), [=](std::vector<std::string> errors) {
        loadingSpinner->setVisible(false);
        submitButton->setEnabled(true);

        geode::utils::StringMap<geode::ZStringView> errorToReadable = {
            { "InvalidSlot", fmt::format("Invalid slot name \"{}\"!", usernameInput->getString()) },
            { "InvalidGame", "Geometry Dash is not a valid game on this server!" },
            { "Internal#NoGD", "Geometry Dash is not a valid game on this server!" },
            { "IncompatibleVersion", "Archipelago version incompatible!" },
            { "InvalidPassword", "Invalid password!" },
            { "InvalidItemsHandling", "Internal error (invalid items handling flags)!" },
            { "Internal#PasswordRequired", "Password required!" },
        };

        std::string errorStr = "Authentication errored: ";
        for (auto& error : errors) {
            if (errorToReadable.contains(error)) {
                errorStr += errorToReadable[error];
            } else {
                errorStr += error;
            }

            errorStr += ", ";
        }

        errorText->setText(errorStr.substr(0, errorStr.length() - 2));
    });

    this->addEventListener(ConnectionErroredEvent(), [=](geode::ZStringView error) {
        loadingSpinner->setVisible(false);
        submitButton->setEnabled(true);

        errorText->setText(fmt::format("Connection errored: {}", error));
    });

    this->addEventListener(ConnectedEvent(), [=, this](ConnectedPacket connectedPacket, RoomInfoPacket roomInfoPacket) {
        MessageEvent().send(MessageType::Client, "Connected to Archipelago!");
        this->removeEventListener("cleanup-callback");

        GlobalState::init(std::move(connectedPacket), std::move(roomInfoPacket));
        ConnectionInfoPopup::create()->show();

        this->onClose(nullptr);
    });

    return true;
}
