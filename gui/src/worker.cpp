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
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &Worker::processMessages);
    timer->start(100);
    _board = std::make_shared<BoardWidget>(10);
}

void worker::Worker::enqueueMessage(const QString &msg)
{
    QMutexLocker lock(&mutex);
    queue.enqueue(msg);
}

void worker::Worker::processMessages()
{
    QMutexLocker lock(&mutex);
    if (!queue.isEmpty()) {
        QString msg = queue.dequeue();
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
};
