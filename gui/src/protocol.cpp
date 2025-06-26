/*
** EPITECH PROJECT, 2024
** B-YEP-400-LYN-4-1-zappy-ulysse.couchoud
** File description:
** protocol.cpp
*/

#include "../inc/worker.hpp"

void worker::Worker::Plv(QStringList words)
{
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
}

void worker::Worker::Ppo(QStringList words)
{
    int id = words[1].mid(1).toInt();
    int x = words[2].toInt();
    int y = words[3].toInt();
    int O = words[4].toInt();

    movePlayer(id, x, y, O);
    qDebug() << "Position du joueur mise à jour:" << id << "Position:" << x << y << "Orientation:" << O;
}

void worker::Worker::Pnw(QStringList words)
{
    int id = words[1].mid(1).toInt();
    int x = words[2].toInt();
    int y = words[3].toInt();
    int O = words[4].toInt();
    int level = words[5].toInt();

    for (auto &team : _teams) {
        if (team->getName() == words[6]) {
            NewPlayer(id, x, y, O, level, team->getId());
            qDebug() << "Nouveau joueur ajouté:" << id << "Position:" << x << y << "Orientation:" << O << "Niveau:" << level << "Équipe:" << team->getName();
            return;
        }
    }
}

void worker::Worker::Bct(QStringList words)
{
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
}
