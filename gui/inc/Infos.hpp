/*
** EPITECH PROJECT, 2024
** B-YEP-400-LYN-4-1-zappy-ulysse.couchoud
** File description:
** Infos.hpp
*/

#pragma once

#include "Classes.hpp"

namespace gui
{
    class Teams {
        public:
            Teams();
            ~Teams() = default;

            void addTeam(const std::string &teamName) {
                _teams.push_back(teamName);
            }

            const std::vector<std::string>& getTeams() const {
                return _teams;
            }

        private:
            std::vector<std::string> _teams;
    };
} // namespace gui
