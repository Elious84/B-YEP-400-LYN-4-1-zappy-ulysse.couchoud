/*
** EPITECH PROJECT, 2024
** B-YEP-400-LYN-4-1-zappy-ulysse.couchoud
** File description:
** Game.hpp
*/

#include "Includes.hpp"

namespace gui
{
    enum InventoryItem {
        FOOD = 0,
        LINEMATE,
        DERAUMERE,
        SIBUR,
        MENDIANE,
        PHIRAS,
        THYSTAME
    };

    enum Protocole{
        msz = 0,
        bct,
        tna,
        pnw,
        ppo,
        plv,
        pin,
        pex,
        pbc,
        pic,
        pie,
        pfk,
        pdr,
        pgt,
        pdi,
        enw,
        ebo,
        edi,
        sgt,
        sst,
        seg,
        smg,
        suc,
        sbp
    };

    class Game {
    public:
        Game(std::queue<std::string> messages) : _messages(messages) {};
        ~Game() = default;
        void traiteMessage();
        void afficheMap();
    private:
        std::queue<std::string> _messages;
        std::vector<std::vector<std::pair<InventoryItem, int>>> _map;
        int _unitRequest;
        std::vector<std::pair<std::pair<int, int>, std::pair<int, int>>> _egg; // eggnbr, team, posx, posy
    };

    enum Orientation {
        NORTH = 0,
        EAST,
        SOUTH,
        WEST
    };

    // class Player {
    // public:
    //     Player(int x, int y, int level, int id, Orientation orientation = NORTH, bool alive = true)
    //         : _x(x), _y(y), _level(level), _id(id), _orientation(orientation), _alive(alive) {}
    //     ~Player() = default;
    //     void addItem(InventoryItem item, int quantity);
    //     void removeItem(InventoryItem item, int quantity);
    //     int getItemQuantity(InventoryItem item) const;
    //     void setPosition(int x, int y);
    //     std::pair<int, int> getPosition() const;
    //     int getLevel() const;
    //     int getId() const;
    // private:
    //     int _x;
    //     int _y;
    //     int _level;
    //     int _id;
    //     bool _alive;
    //     std::vector<std::pair<InventoryItem, int>> _inventory;
    //     Orientation _orientation;
    // };

    // class Team {
    // public:
    //     Team(const std::string &name)
    //         : _name(name) {}
    //     ~Team() = default;
    //     void addPlayer(const Player &player);
    // private:
    //     std::string _name;
    //     std::vector<Player> _players;
    // };
} // namespace gui
