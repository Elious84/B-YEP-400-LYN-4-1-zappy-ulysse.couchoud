/*
** EPITECH PROJECT, 2024
** B-YEP-400-LYN-4-1-zappy-ulysse.couchoud
** File description:
** Game.cpp
*/

#include "../inc/Infos.hpp"

void gui::Game::traiteMessage()
{
    while (_messages.empty() == false) {
        std::string message = _messages.front();
        _messages.pop();

        std::string type = message.substr(0, message.find(' '));
        if (type == "msz") {
            int mapWidth = std::stoi(message.substr(4, message.find(' ', 4) - 4));
            int mapHeight = std::stoi(message.substr(message.find(' ', 4) + 1));
            _mapSize = mapHeight * mapWidth;

            _map = std::vector<std::vector<std::pair<InventoryItem, int>>>(
                _mapSize,
                std::vector<std::pair<InventoryItem, int>>(7, std::make_pair(FOOD, 0))
            );
            for (auto &cell : _map) {
                for (int i = 0; i < 7; ++i) {
                    cell[i].first = static_cast<InventoryItem>(i);
                    cell[i].second = 0;
                }
            }
        } else if (type == "bct") {
            std::istringstream stream(message);
            std::string cmd;
            int x, y, quantities[7];

            stream >> cmd >> x >> y;
            for (int i = 0; i < 7; ++i)
                stream >> quantities[i];
            int mapSide = static_cast<int>(std::sqrt(_mapSize));
            int cell = y * mapSide + x;
            for (int i = 0; i < 7; ++i) {
                _map[cell][i].first = static_cast<InventoryItem>(i);
                _map[cell][i].second = quantities[i];
            }
        } else if (type == "sgt") {
            _unitRequest = std::stoi(message.substr(4));
        } else if (type == "tna") {
            std::string teamName = message.substr(4);
            addTeam(teamName);
        } else if (type == "enw") {
            std::istringstream stream(message);
            std::string cmd;
            std::string eggStr, teamStr;
            int x, y;
            stream >> cmd >> eggStr >> teamStr >> x >> y;
            int eggNumber = std::stoi(eggStr.substr(1));
            int teamNumber = std::stoi(teamStr.substr(1));

            std::cout << "Egg spawned: " << eggNumber << " for team: " << teamNumber << " at (" << x << ", " << y << ")" << std::endl;
            _eggs.emplace_back(eggNumber, x, y, teamNumber);
        }
    }
}

void gui::Game::afficheMap()
{
    for (int y = 0; y < static_cast<int>(_map.size()); ++y) {
        for (int i = 0; i < 7; ++i) {
            std::cout << "(" << _map[y][i].first << ":" << _map[y][i].second << ") ";
        }
        std::cout << std::endl;
    }
    for (const auto &team : _teams) {
        std::cout << "Team: " << team.getName() << std::endl;
    }
    for (const auto &egg : _eggs) {
        std::cout << "Egg ID: " << egg.getId() << " at (" << egg.getPosition().first << ", " << egg.getPosition().second << ") for Team ID: " << egg.getTeamId() << std::endl;
    }
}
