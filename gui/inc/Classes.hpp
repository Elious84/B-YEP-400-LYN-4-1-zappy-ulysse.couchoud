/*
** EPITECH PROJECT, 2024
** B-YEP-400-LYN-4-1-zappy-ulysse.couchoud
** File description:
** Classes.hpp
*/

#pragma once

#include "Includes.hpp"

namespace gui
{
    class GUI {
        public:
            GUI();
            ~GUI();
            void render();
            bool isOpen() {
                return _fermer;
            };
            // std::pair<int, int> getMousePos();
        private:
            bool _fermer;
            SDL_Window *_window;
            SDL_Renderer *_renderer;
            std::unordered_map<std::string, SDL_Texture*> _assets;
    };
}