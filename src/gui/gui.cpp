// NOTE : THIS IS A SKELETON !
// DO NOT USE THIS FILE AS A REFERENCE
// NOR USE IT AS A TEMPLATE

#include "../../include/gui/gui.hpp"
#include <iostream>
#include <sstream>
#include <thread>

gui::gui(const std::string& host, int port) :
    window(sf::VideoMode(sf::Vector2u(1024, 768)), "Zappy GUI"),
    worldWidth(0),
    worldHeight(0),
    serverSocket(),
    messageQueue(),
    queueMutex(),
    textures(),
    sprites(),
    font(),
    statusText(font, "", 20)
{
    window.setFramerateLimit(60);

    // Load resources
    loadResources();

    // Setup views
    setupViews();

    // Connect to server
    if (!connectToServer(host, port)) {
        throw std::runtime_error("Failed to connect to server");
    }

    // Start network thread
    std::thread networkThread(&gui::receiveServerData, this);
    networkThread.detach();
}

gui::~gui() {
    if (window.isOpen()) {
        window.close();
    }
}

void gui::run() {
    while (window.isOpen()) {
        handleEvents();
        update();
        render();
    }
}

bool gui::connectToServer(const std::string& host, int port) {
    auto status = serverSocket.connect(sf::IpAddress::resolve(host).value(), static_cast<unsigned short>(port));
    if (status != sf::Socket::Status::Done) {
        return false;
    }

    // Send GRAPHIC command to authenticate
    sendCommand("GRAPHIC\n");
    return true;
}

void gui::handleEvents() {
    std::optional<sf::Event> event;
    while ((event = window.pollEvent())) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        } else if (event->is<sf::Event::Resized>()) {
            handleWindowResize();
        } else if (event->is<sf::Event::MouseWheelScrolled>()) {
            auto* scroll = event->getIf<sf::Event::MouseWheelScrolled>();
            if (scroll) {
                float zoom = 1.0f - scroll->delta * 0.1f;
                worldView.zoom(zoom);
            }
        }
    }
}

void gui::update() {
    processServerMessages();
}

void gui::render() {
    window.clear(sf::Color(50, 50, 50));

    // Draw world
    window.setView(worldView);
    drawWorld();

    // Draw UI
    window.setView(uiView);
    drawUI();

    window.display();
}

void gui::processServerMessages() {
    std::lock_guard<std::mutex> lock(queueMutex);
    while (!messageQueue.empty()) {
        std::string message = messageQueue.front();
        messageQueue.pop();

        // Process different types of messages
        if (message.find("msz") == 0) {
            // Map size
            std::istringstream iss(message);
            std::string cmd;
            iss >> cmd >> worldWidth >> worldHeight;
            worldMap.resize(worldHeight, std::vector<std::map<std::string, int>>(worldWidth));
        }
        else if (message.find("bct") == 0) {
            // Tile content
            std::istringstream iss(message);
            std::string cmd;
            int x, y;
            iss >> cmd >> x >> y;

            // Clear existing resources
            worldMap[y][x].clear();

            // Parse resources
            std::string resource;
            int count;
            while (iss >> resource >> count) {
                worldMap[y][x][resource] = count;
            }
        }
        // Add more message processing as needed
    }
}

void gui::sendCommand(const std::string& command) {
    if (serverSocket.send(command.c_str(), command.length()) != sf::Socket::Status::Done) {
        std::cerr << "Failed to send command: " << command << std::endl;
    }
}

void gui::receiveServerData() {
    char buffer[4096];
    std::size_t received;

    while (window.isOpen()) {
        if (serverSocket.receive(buffer, sizeof(buffer), received) == sf::Socket::Status::Done) {
            std::string message(buffer, received);
            std::lock_guard<std::mutex> lock(queueMutex);
            messageQueue.push(message);
        }
    }
}

void gui::loadResources() {
    // Load textures for resources
    const std::vector<std::string> resources = {
        "food", "linemate", "deraumere", "sibur", "mendiane", "phiras", "thystame"
    };

    for (const auto& resource : resources) {
        if (!textures[resource].loadFromFile("assets/" + resource + ".png")) {
            std::cerr << "Failed to load texture: " << resource << std::endl;
        }
        sprites[resource] = std::make_unique<sf::Sprite>(textures[resource]);
        sprites[resource]->setScale(sf::Vector2f(
            TILE_SIZE / textures[resource].getSize().x,
            TILE_SIZE / textures[resource].getSize().y
        ));
    }

    // Load font
    if (!font.openFromFile("assets/font.ttf")) {
        std::cerr << "Failed to load font" << std::endl;
    }

    statusText.setFont(font);
    statusText.setCharacterSize(20);
    statusText.setFillColor(sf::Color::White);
}

void gui::setupViews() {
    // World view
    worldView = window.getDefaultView();
    worldView.setViewport(sf::FloatRect(sf::Vector2f(0.f, 0.f),
        sf::Vector2f(1.f, 1.f - UI_HEIGHT / window.getSize().y)));

    // UI view
    uiView = window.getDefaultView();
    uiView.setViewport(sf::FloatRect(sf::Vector2f(0.f, 1.f - UI_HEIGHT / window.getSize().y),
        sf::Vector2f(1.f, UI_HEIGHT / window.getSize().y)));
}

void gui::drawWorld() {
    // Draw grid
    for (int y = 0; y < worldHeight; ++y) {
        for (int x = 0; x < worldWidth; ++x) {
            // Draw tile background
            sf::RectangleShape tile(sf::Vector2f(TILE_SIZE, TILE_SIZE));
            tile.setPosition(sf::Vector2f(x * TILE_SIZE, y * TILE_SIZE));
            tile.setFillColor(sf::Color(100, 100, 100));
            tile.setOutlineThickness(1);
            tile.setOutlineColor(sf::Color::Black);
            window.draw(tile);

            // Draw resources
            for (const auto& [resource, count] : worldMap[y][x]) {
                if (count > 0) {
                    sprites[resource]->setPosition(sf::Vector2f(x * TILE_SIZE, y * TILE_SIZE));
                    window.draw(*sprites[resource]);
                }
            }
        }
    }
}

void gui::drawUI() {
    // Draw status text
    statusText.setString("Connected to server");
    statusText.setPosition(sf::Vector2f(10.f, 10.f));
    window.draw(statusText);
}

void gui::handleWindowResize() {
    sf::Vector2u size = window.getSize();
    window.setView(sf::View(sf::FloatRect(sf::Vector2f(0.f, 0.f),
        sf::Vector2f(static_cast<float>(size.x), static_cast<float>(size.y)))));
    setupViews();
}