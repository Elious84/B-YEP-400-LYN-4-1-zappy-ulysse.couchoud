/*
** EPITECH PROJECT, 2024
** B-YEP-400-LYN-4-1-zappy-ulysse.couchoud
** File description:
** main.cpp
*/

#include "../inc/Infos.hpp"

int main(int ac, char **av)
{
    if (ac != 5) {
        std::cerr << "USAGE: " << av[0] << "\n\t--help  nbParams[0] isMandatory : 0\n\t-h <host> is the name of the host; localhost by default nbParams[1] isMandatory : 0\n\t-p <port> is the port number nbParams[1] isMandatory : 0" << std::endl;
        return 84;
    }
    std::string ip = av[2];
    int port = std::stoi(av[4]);

    if (port <= 0 || port > 65535) {
        std::cerr << "Port must be between 1 and 65535." << std::endl;
        return 84;
    }
    gui::Server client(ip, port);
    // gui::Gui gui;

    if (!client.connectToServer()) {
        std::cerr << "Failed to connect to server." << std::endl;
        return 84;
    }
    
    client._graphicsend = 1;
    while (client._graphicsend != 2) {
        if (client.hasMessage()) {
            std::string msg = client.popMessage();
            if (msg == "WELCOME\n") {
                client.sendMessage("GRAPHIC\n");
                client._graphicsend = 2;
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    auto messages = client.popAllMessages();
    for (const auto &message : messages) {
        std::string line;
        std::istringstream stream(message);
        while (std::getline(stream, line)) {
            if (!line.empty())
                client._messageQueue.push(line);
        }
    }
    gui::Game game(client._messageQueue);

    game.traiteMessage();
    game.afficheMap();
    // while (gui.isOpen() != true) {
    //     gui.render();
    // }
    return 0;
}
