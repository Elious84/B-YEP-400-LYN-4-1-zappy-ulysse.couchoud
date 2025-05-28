// NOTE : THIS IS A SKELETON !
// DO NOT USE THIS FILE AS A REFERENCE
// NOR USE IT AS A TEMPLATE

#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Network.hpp>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <queue>
#include <mutex>

class gui {
public:
    gui(const std::string& host, int port);
    ~gui();

    void run();

private:
    // Window and rendering
    sf::RenderWindow window;
    sf::View worldView;
    sf::View uiView;

    // World state
    int worldWidth;
    int worldHeight;
    std::vector<std::vector<std::map<std::string, int>>> worldMap; // [y][x][resource] = count

    // Network
    sf::TcpSocket serverSocket;
    std::queue<std::string> messageQueue;
    std::mutex queueMutex;

    // Resources
    std::map<std::string, sf::Texture> textures;
    std::map<std::string, std::unique_ptr<sf::Sprite>> sprites;

    // UI elements
    sf::Font font;
    sf::Text statusText;

    // Methods
    bool connectToServer(const std::string& host, int port);
    void handleEvents();
    void update();
    void render();
    void processServerMessages();
    void sendCommand(const std::string& command);
    void receiveServerData();

    // Helper methods
    void loadResources();
    void setupViews();
    void drawWorld();
    void drawUI();
    void handleWindowResize();

    // Constants
    static constexpr float TILE_SIZE = 32.0f;
    static constexpr float UI_HEIGHT = 100.0f;
};