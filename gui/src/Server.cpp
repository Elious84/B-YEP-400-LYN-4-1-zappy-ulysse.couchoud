/*
** EPITECH PROJECT, 2024
** B-YEP-400-LYN-4-1-zappy-ulysse.couchoud
** File description:
** Server.cpp
*/

#include "../inc/Classes.hpp"

gui::Server::Server(std::string ip, int port)
    : _ip(ip), _port(port), _connected(false), _stopThread(false) {}

gui::Server::~Server()
{
    _stopThread = true;
    if (_listenThread.joinable()) {
        _listenThread.join();
    }
    if (_connected) {
        close(_serverSocket);
    }
    _connected = false;
}

bool gui::Server::connectToServer()
{
    struct addrinfo hints{}, *res = nullptr;

    hints.ai_family = AF_INET; // IPv4
    hints.ai_socktype = SOCK_STREAM;

    int status = getaddrinfo(_ip.c_str(), std::to_string(_port).c_str(), &hints, &res);
    if (status != 0 || !res) {
        std::cerr << "Erreur getaddrinfo : " << gai_strerror(status) << "\n";
        return false;
    }

    _serverSocket = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (_serverSocket < 0) {
        std::cerr << "Erreur socket()\n";
        freeaddrinfo(res);
        return false;
    }

    if (connect(_serverSocket, res->ai_addr, res->ai_addrlen) < 0) {
        std::cerr << "Connexion échouée\n";
        freeaddrinfo(res);
        return false;
    }

    freeaddrinfo(res);
    _connected = true;
    _listenThread = std::thread(&Server::listenForMessages, this);
    return true;
}

bool gui::Server::hasMessage()
{
    std::lock_guard<std::mutex> lock(_mutex);
    return !_messages.empty();
}

std::string gui::Server::popMessage()
{
    std::lock_guard<std::mutex> lock(_mutex);
    if (_messages.empty()) return "";
    std::string msg = _messages.front();
    _messages.pop();
    return msg;
}

void gui::Server::listenForMessages()
{
    char buffer[4096];
    while (!_stopThread) {
        std::memset(buffer, 0, sizeof(buffer));
        int len = recv(_serverSocket, buffer, sizeof(buffer) - 1, 0);
        if (len > 0) {
            std::lock_guard<std::mutex> lock(_mutex);
            _messages.push(std::string(buffer, len));
        } else if (len == 0) {
            std::cerr << "Déconnexion du serveur\n";
            break;
        } else {
            std::cerr << "Erreur recv()\n";
            break;
        }
    }
}

bool gui::Server::sendMessage(const std::string& msg)
{
    if (!_connected) {
        std::cerr << "Non connecté, envoi impossible.\n";
        return false;
    }
    ssize_t sent = send(_serverSocket, msg.c_str(), msg.size(), 0);
    if (sent < 0) {
        std::cerr << "Erreur lors de l'envoi du message.\n";
        return false;
    }

    return true;
}

std::vector<std::string> gui::Server::popAllMessages()
{
    std::lock_guard<std::mutex> lock(_mutex);
    std::vector<std::string> all;
    while (!_messages.empty()) {
        all.push_back(_messages.front());
        _messages.pop();
    }
    return all;
}
