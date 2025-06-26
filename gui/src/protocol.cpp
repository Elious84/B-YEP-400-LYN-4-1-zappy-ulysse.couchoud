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

void worker::Worker::Pin(QStringList words)
{
    int id = words[1].mid(1).toInt();
    int food = words[4].toInt();
    int linemate = words[5].toInt();
    int deraumere = words[6].toInt();
    int sibur = words[7].toInt();
    int mendiane = words[8].toInt();
    int phiras = words[9].toInt();
    int thystame = words[10].toInt();

    for (auto &player : _players) {
        if (player->getId() == id) {
            player->addItem("food", food);
            player->addItem("linemate", linemate);
            player->addItem("deraumere", deraumere);
            player->addItem("sibur", sibur);
            player->addItem("mendiane", mendiane);
            player->addItem("phiras", phiras);
            player->addItem("thystame", thystame);
            qDebug() << "Inventaire du joueur mis à jour:" << id;
            return;
        }
    }
    qDebug() << "Joueur non trouvé pour mise à jour de l'inventaire:" << id;
}

void worker::Worker::Pex(QStringList words)
{
    int id = words[1].mid(1).toInt();

    qDebug << "Joueur expulse:" << id;
}

void worker::Worker::Pbc(QStringList words)
{
    int id = words[1].mid(1).toInt();
    QString message = words[2];

    qDebug() << "Joueur :" << id << " Broadcast :" << message;
    //implementation visualisation broadcast
}

void worker::Worker::Pie(QStringList words)
{

}

void worker::Worker::Pic(QStringList words)
{

}

void worker::Worker::Pfk(QStringList words)
{

}

void worker::Worker::Pdr(QStringList words)
{

}

void worker::Worker::Pgt(QStringList words)
{

}

void worker::Worker::Pdi(QStringList words)
{

}

void worker::Worker::Ebo(QStringList words)
{

}

void worker::Worker::Edi(QStringList words)
{

}

void worker::Worker::Sst(QStringList words)
{

}

void worker::Worker::Seg(QStringList words)
{

}

