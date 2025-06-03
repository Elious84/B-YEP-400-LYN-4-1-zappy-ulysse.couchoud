/*
** EPITECH PROJECT, 2024
** B-YEP-400-LYN-4-1-zappy-ulysse.couchoud
** File description:
** Map.cpp
*/

#include "../inc/Infos.hpp"

gui::Map::Map() : _pos({0, 0}), _size({12, 60}), _selected(false), _color({180, 114, 245})
{
}

void gui::Map::setPosition(std::pair<int, int> pos)
{
    _pos = pos;
}

