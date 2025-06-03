/*
** EPITECH PROJECT, 2024
** B-YEP-400-LYN-4-1-zappy-ulysse.couchoud
** File description:
** main.cpp
*/

#include "../inc/Classes.hpp"

int main()
{
    gui::GUI gui;

    while (gui.isOpen() != true) {
        gui.render();
    }
    return 0;
}
