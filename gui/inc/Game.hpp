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

    class Team {
    public:
        Team(const std::string &name, int team)
            : _name(name), _teamNbr(team){}
        ~Team() = default;
        const std::string &getName() const { return _name; };
        // void addPlayer(const Player &player);
    private:
        std::string _name;
        int _teamNbr;
        // std::vector<Player> _players;
    };

    class Eggs {
    public:
        Eggs(int id, int x, int y, int teamId)
            : _id(id), _x(x), _y(y), _teamId(teamId) {}
        ~Eggs() = default;
        int getId() const { return _id; }
        void printId() const {
            std::cout << "Team ID: " << _teamId << std::endl;
            std::cout << "Position: (" << _x << ", " << _y << ")" << std::endl;
            std::cout << "Egg ID: " << _id << std::endl;
        };
        std::pair<int, int> getPosition() const { return {_x, _y}; }
        int getTeamId() const { return _teamId; }
    private:
        int _id;
        int _x;
        int _y;
        int _teamId;
        bool _spawnable = true;
    };

    class Game {
    public:
        Game(std::queue<std::string> messages) : _messages(messages) {};
        ~Game() = default;
        void traiteMessage();
        void afficheMap();
        void addTeam(const std::string &name) {
            _teamCount++;
            _teams.emplace_back(name, _teamCount);
        };
        void addEgg(int id, int x, int y, int teamId) {
            _eggs.emplace_back(id, x, y, teamId);
        };
    private:
        std::queue<std::string> _messages;
        std::vector<std::vector<std::pair<InventoryItem, int>>> _map;
        int _mapSize;
        int _unitRequest;
        std::vector<Team> _teams;
        std::vector<Eggs> _eggs;
        int _teamCount = 0;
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

} // namespace gui
