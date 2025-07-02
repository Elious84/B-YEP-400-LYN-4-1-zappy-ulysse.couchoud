/*
** EPITECH PROJECT, 2024
** test
** File description:
** Parser.hpp
*/

#pragma once

#include <QString>
#include <QStringList>
#include "Includes.hpp"

namespace Game {

    enum class Direction {
        NORTH = 0,
        EAST,
        SOUTH,
        WEST
    };

    class Player {
        public:
            Player(int id, int level, int x, int y, int teamId, Direction orientation) :
                _id(id), _level(level), _x(x), _y(y), _teamId(teamId), _orientation(orientation) {};
            int getId() const { return _id; };
            int getLevel() const { return _level; };
            int getX() const { return _x; };
            int getY() const { return _y; };
            int getTeamId() const { return _teamId; };
            int getFood() const { return _food; }
            int getLinemate() const { return _linemate; }
            int getDeraumere() const { return _deraumere; }
            int getSibur() const { return _sibur; }
            int getMendiane() const { return _mendiane; }
            int getPhiras() const { return _phiras; }
            int getThystame() const { return _thystame; }
            Direction getOrientation() const { return _orientation; };
            void setLevel(int level) { _level = level; };
            void setX(int x) { _x = x; };
            void setY(int y) { _y = y; };
            void setOrientation(Direction orientation) { _orientation = orientation; };
            void addItem(const QString &itemType, int quantity)
            {
                if (itemType == "food") {
                    _food = quantity;
                } else if (itemType == "linemate") {
                    _linemate = quantity;
                } else if (itemType == "deraumere") {
                    _deraumere = quantity;
                } else if (itemType == "sibur") {
                    _sibur = quantity;
                } else if (itemType == "mendiane") {
                    _mendiane = quantity;
                } else if (itemType == "phiras") {
                    _phiras = quantity;
                } else if (itemType == "thystame") {
                    _thystame = quantity;
                }
            };
            void setAlive(bool isAlive) { _isAlive = isAlive; };
            bool isAlive() const { return _isAlive; };
        private:
            int _id;
            int _level;
            int _x;
            int _y;
            int _teamId;
            Direction _orientation;
            int _food = 0;
            int _linemate = 0;
            int _deraumere = 0;
            int _sibur = 0;
            int _mendiane = 0;
            int _phiras = 0;
            int _thystame = 0;
            bool _isAlive = true;
    };

    class Team {
        public:
            Team(const QString &teamName, int id) : _name(teamName), _id(id) {};
            QString getName() const { return _name; };
            int getId() const { return _id; };
        private:
            QString _name;
            int _id;
    };

    class Egg {
        private :
            int _id;
            int _x;
            int _y;
            int _teamId;
            bool _isHatched = false;
        public:
            Egg(int id = 0, int x = 0, int y = 0, int teamId = 0) :
                _id(id), _x(x), _y(y), _teamId(teamId) {};
            bool isHatched() const { return _isHatched; };
            void setHatched(bool hatched) { _isHatched = hatched; };
            int getId() const { return _id; };
            int getX() const { return _x; };
            int getY() const { return _y; };
            int getTeamId() const { return _teamId; };
    };

    class Tiles {
        private :
            int _food = 0;
            int _linemate = 0;
            int _deraumere = 0;
            int _sibur = 0;
            int _mendiane = 0;
            int _phiras = 0;
            int _thystame = 0;
            int _x = 0;
            int _y = 0;
        public:
            Tiles(int x = 0, int y = 0) :
                _x(x), _y(y) {};

            void setItems(int *items)
            {
                _food = items[0];
                _linemate = items[1];
                _deraumere = items[2];
                _sibur = items[3];
                _mendiane = items[4];
                _phiras = items[5];
                _thystame = items[6];
            };
            int getX() const { return _x; };
            int getY() const { return _y; };
            int getFood() const { return _food; }
            int getLinemate() const { return _linemate; }
            int getDeraumere() const { return _deraumere; }
            int getSibur() const { return _sibur; }
            int getMendiane() const { return _mendiane; }
            int getPhiras() const { return _phiras; }
            int getThystame() const { return _thystame; }
            void drawTile() const
            {
                printf("Tile at (%d, %d): Food: %d, Linemate: %d, Deraumere: %d, Sibur: %d, Mendiane: %d, Phiras: %d, Thystame: %d\n",
                       _x, _y, _food, _linemate, _deraumere, _sibur, _mendiane, _phiras, _thystame);
            };
    };

    class Map {
        public:
            Map(int width = 0, int height = 0)
                : _width(width), _height(height)
                {
                    _tiles.resize(width * height);
                    for (int i = 0; i < width * height; ++i) {
                        _tiles[i] = Tiles(i % width, i / width);
                    }
                };
            Map(const Map &map) {
                _width = map.getWidth();
                _height = map.getHeight();
                _tiles = map.getTiles();
            };
            void drawMap() const {
                for (auto &tile : _tiles) {
                    tile.drawTile();
                }
            };
            void setTile(int x, int y, int *items) {
                for (auto &tile : _tiles) {
                    if (tile.getX() == x && tile.getY() == y) {
                        tile.setItems(items);
                        return;
                    }
                }
            };
            std::vector<Tiles> getTiles() const { return _tiles; };
            int getWidth() const { return _width; };
            int getHeight() const { return _height; };
            int getTotalFood() const {
                int ret = 0;
                for (auto tile : _tiles)
                    ret += tile.getFood();
                return ret;
            }
            int getTotalLinemate() const {
                int ret = 0;
                for (auto tile : _tiles)
                    ret += tile.getLinemate();
                return ret;
            }
            int getTotalDeraumere() const {
                int ret = 0;
                for (auto tile : _tiles)
                    ret += tile.getDeraumere();
                return ret;
            }
            int getTotalSibur() const {
                int ret = 0;
                for (auto tile : _tiles)
                    ret += tile.getSibur();
                return ret;
            }
            int getTotalMendiane() const {
                int ret = 0;
                for (auto tile : _tiles)
                    ret += tile.getMendiane();
                return ret;
            }
            int getTotalPhiras() const {
                int ret = 0;
                for (auto tile : _tiles)
                    ret += tile.getPhiras();
                return ret;
            }
            int getTotalThystame() const {
                int ret = 0;
                for (auto tile : _tiles)
                    ret += tile.getThystame();
                return ret;
            }
        private:
            int _width;
            int _height;
            std::vector<Tiles> _tiles;      
    };
};

