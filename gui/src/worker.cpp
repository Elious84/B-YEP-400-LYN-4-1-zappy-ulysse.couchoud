/*
** EPITECH PROJECT, 2024
** test
** File description:
** worker.cpp
*/

#include "../inc/worker.hpp"
#include <QDebug>
#include <QTimer>

worker::Worker::Worker(QObject *parent) : QObject(parent)
{
    _timer = new QTimer(this);
    connect(_timer, &QTimer::timeout, this, &Worker::processMessages);
    _timer->start(100);
    _board = std::make_shared<BoardWidget>(10);
}

void worker::Worker::enqueueMessage(const QString &msg)
{
    QMutexLocker lock(&_mutex);
    _queue.enqueue(msg);
}

void worker::Worker::processMessages()
{
    QMutexLocker lock(&_mutex);
    if (!_queue.isEmpty()) {
        QString msg = _queue.dequeue();
        _messages.push_back(msg);
        QStringList words = msg.split(" ");

        if (words.isEmpty()) {
            qDebug() << "Message vide reçu.";
            return;
        } else if (words[0] == "msz") {
            _map = std::make_shared<Game::Map>(words[1].toInt(), words[2].toInt());
        } else if (words[0] == "bct") {
            if (!_map) {
                qDebug() << "Map non initialisée avant bct.";
                return;
            }
            int x = words[1].toInt();
            int y = words[2].toInt();
            int items[7];
            for (int i = 0; i < 7; ++i) {
                items[i] = words[i + 3].toInt();
            }
            _map->setTile(x, y, items);
        } else if (words[0] == "tna") {
            NewTeam(words[1]);
        } else if (words[0] == "enw") {
            NewEgg(words[1].mid(1).toInt(), words[2].mid(1).toInt(), words[3].toInt(), words[4].toInt());
        } else if (words[0] == "sgt") {
            _sgt = words[1].toInt();
        } else if (words[0] == "pnw") {
            int id = words[1].mid(1).toInt();
            int x = words[2].toInt();
            int y = words[3].toInt();
            int O = words[4].toInt();
            int level = words[5].toInt();
            for (auto &team : _teams) {
                if (team->getName() == words[6]) {
                    NewPlayer(id, x, y, O, level, team->getId());
                    return;
                }
            }
        } else if (words[0] == "ppo") {
            int id = words[1].mid(1).toInt();
            int x = words[2].toInt();
            int y = words[3].toInt();
            int O = words[4].toInt();
            movePlayer(id, x, y, O);
        } else if (words[0] == "plv") {
            int id = words[1].mid(1).toInt();
            int level = words[2].toInt();
            for (auto &player : _players) {
                if (player->getId() == id) {
                    player->setLevel(level);
                    qDebug() << "Niveau du joueur mis à jour:" << id << "Niveau:" << level;
                    return;
                }
            }
            qDebug() << "Joueur non trouvé pour mise à jour du niveau:" << id;
        } else if (words[0] == "pdi") {
            int id = words[1].mid(1).toInt();
        } else {
            qDebug() << "Message non traité:" << msg;
        }
    // } else {
    //     _map->drawMap();
    }
}

void worker::Worker::NewTeam(const QString &name)
{
    _nombreTeams++;
    auto team = std::make_shared<Game::Team>(name, _nombreTeams);
    _teams.push_back(team);
    qDebug() << "Nouvelle équipe ajoutée:" << name << "ID:" << _nombreTeams;
}

void worker::Worker::NewEgg(int id, int teamId, int x, int y)
{
    auto egg = std::make_shared<Game::Egg>(id, x, y, teamId);
    _nombreEggs++;
    _eggs.push_back(egg);
    qDebug() << "Nouvel œuf ajouté: ID:" << id << "Position:" << x << y << "Équipe ID:" << teamId;
}

void worker::Worker::NewPlayer(int id, int x, int y, int Orientation, int level, int teamId)
{
    _playerId++;
    auto player = std::make_shared<Game::Player>(id, level, x, y, teamId, static_cast<Game::Direction>(Orientation));
    _players.push_back(player);
    qDebug() << "Nouveau joueur ajouté:" << id << "ID:" << _playerId << "Position:" << x << y << "Équipe ID:" << teamId;
}

void worker::Worker::movePlayer(int id, int x, int y, int Orientation)
{
    for (auto &player : _players) {
        if (player->getId() == id) {
            player->setX(x);
            player->setY(y);
            player->setOrientation(static_cast<Game::Direction>(Orientation));
            qDebug() << "Joueur déplacé:" << id << "Nouvelle position:" << x << y;
            return;
        }
    }
    qDebug() << "Joueur non trouvé pour déplacement:" << id;
}
