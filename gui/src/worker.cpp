/*
** EPITECH PROJECT, 2024
** test
** File description:
** worker.cpp
*/

#include "../inc/worker.hpp"

worker::Worker::Worker(QObject *parent) : QObject(parent)
{
    _timer = new QTimer(this);
    connect(_timer, &QTimer::timeout, this, &Worker::processMessages);
    _timer->start(100);
    _board = nullptr;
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
        if (_board != nullptr)
            _board->addMessage(msg);

        if (words.isEmpty()) {
            qDebug() << "Message vide reçu.";
            return;
        } else if (words[0] == "msz") {
            _map = std::make_shared<Game::Map>(words[1].toInt(), words[2].toInt());
            _board = std::make_shared<BoardWidget>(_map->getWidth(), _map->getHeight(), _map, _teams, _players, _messages);
            _board->update();
        } else if (words[0] == "bct") {
            Bct(words);
        } else if (words[0] == "tna") {
            NewTeam(words[1]);
            _board->setTeams(_teams);
            _board->update();
        } else if (words[0] == "enw") {
            NewEgg(words[1].mid(1).toInt(), words[2].mid(1).toInt(), words[3].toInt(), words[4].toInt());
        } else if (words[0] == "sgt") {
            _sgt = words[1].toInt();
        } else if (words[0] == "pnw") {
            Pnw(words);
        } else if (words[0] == "ppo") {
            Ppo(words);
        } else if (words[0] == "plv") {
            Plv(words);
        } else if (words[0] == "pin") {
            Pin(words);
        } else if (words[0] == "pex") {
            Pex(words);
        } else if (words[0] == "pbc") {
            Pbc(words);
        } else if (words[0] == "pie") {
            Pie(words);
        } else if (words[0] == "pic") {
            Pic(words);
        } else if (words[0] == "pfk") {
            Pfk(words);
        } else if (words[0] == "pdr") {
            Pdr(words);
        } else if (words[0] == "pgt") {
            Pgt(words);
        } else if (words[0] == "pdi") {
            Pdi(words);
        } else if (words[0] == "ebo") {
            Ebo(words);
        } else if (words[0] == "edi") {
            Edi(words);
        } else if (words[0] == "sst") {
            Sst(words);
        } else if (words[0] == "seg") {
            Seg(words);
        } else if (words[0] == "smg") {
            Smg(words);
        } else {
            qDebug() << "Message non traité:" << msg;
        }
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
