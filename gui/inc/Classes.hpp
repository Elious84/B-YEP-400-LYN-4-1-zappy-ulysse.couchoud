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
    class Gui {
        public:
            Gui();
            ~Gui();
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
    
    class Server {
    public:
        Server(std::string ip, int port);
        ~Server();
        bool connectToServer();
        bool hasMessage();
        std::string popMessage();
        void listenForMessages();
        bool sendMessage(const std::string& msg);
        int _graphicsend;
        std::string _map;
        void appendToMap(const std::string& msg) {
            _map += msg; // ici, msg est toujours bien formée
        };
        void affichequeue(){
            std::lock_guard<std::mutex> lock(_mutex);
            while (!_messages.empty()) {
                std::cout << "Message in queue: " << popMessage() << std::endl;
            }
        };
        int nombreOfMessages() {
            std::lock_guard<std::mutex> lock(_mutex);
            return _messages.size();
        };
    private:
        std::string _ip;
        int _port;
        bool _connected;
        int _serverSocket;
        struct sockaddr_in _serverAddr;
        std::queue<std::string> _messages;
        std::mutex _mutex;
        std::thread _listenThread;
        std::atomic<bool> _stopThread;
    };

    class IObject {
        public :
            virtual ~IObject() = default;
            virtual void setPosition(std::pair<int, int>) = 0;
    };

    class Map : public IObject {
        public:
            Map();
            ~Map() override = default;
            void setPosition(std::pair<int, int> pos) override;
        private :
            std::pair<int, int> _pos;
            std::pair<int, int> _size;
            bool _selected;
            std::vector<int> _color;
    };
}