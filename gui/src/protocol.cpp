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
    qDebug() << "Joueur non trouve pour mise à jour du niveau:" << id;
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
            qDebug() << "Nouveau joueur ajoute:" << id << "Position:" << x << y << "Orientation:" << O << "Niveau:" << level << "equipe:" << team->getName();
            return;
        }
    }
}

void worker::Worker::Bct(QStringList words)
{
    if (!_map) {
        qDebug() << "Map non initialisee avant bct.";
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
    qDebug() << "Joueur non trouve pour mise à jour de l'inventaire:" << id;
}

void worker::Worker::Pex(QStringList words)
{
    int id = words[1].mid(1).toInt();

    qDebug() << "Joueur expulse:" << id;
}

void worker::Worker::Pbc(QStringList words)
{
    int id = words[1].mid(1).toInt();
    QString message = words[2];
    int y = -1;
    int x = -1;

    qDebug() << "Joueur :" << id << " Broadcast :" << message;
    for (auto &player : _players) {
        if (player->getId() == id) {
            x = player->getX();
            y = player->getY();
        }
    }
    if (x == -1 || y == -1) {
        qDebug() << "Joueur non trouve pour le broadcast :" << id;
        return;
    }
    _board->addCircle(x, y);
}

void worker::Worker::Pic(QStringList words)
{
    qDebug() << "Incantation de la case :" << words[1] << words[2];
    _board->addSquares(words[1].toInt(), words[2].toInt());
}

void worker::Worker::Pie(QStringList words)
{
    qDebug() << "Incantation finie pour la case :" << words[1] << words[2];
    _board->eraseSquares(words[1].toInt(), words[2].toInt());
}

void worker::Worker::Pfk(QStringList words)
{
    qDebug() << "Oeuf lache par joueur :" << words[1].mid(1).toInt();
}

void worker::Worker::Pdr(QStringList words)
{
    int id = words[1].mid(1).toInt();
    int ressource = words[2].toInt();

    if (ressource == 0) {
        qDebug() << "Joueur : " << id << " a depose de Food.";
    } else if (ressource == 1) {
        qDebug() << "Joueur : " << id << " a depose de Linemate.";
    } else if (ressource == 2) {
        qDebug() << "Joueur : " << id << " a depose de Deraumere.";
    } else if (ressource == 3) {
        qDebug() << "Joueur : " << id << " a depose de Sibur.";
    } else if (ressource == 4) {
        qDebug() << "Joueur : " << id << " a depose de Mendiane.";
    } else if (ressource == 5) {
        qDebug() << "Joueur : " << id << " a depose de Phiras.";
    } else if (ressource == 6) {
        qDebug() << "Joueur : " << id << " a depose de Thystame.";
    } else {
        qDebug() << "Ressource inconnue deposee par le joueur :" << id;
    }
}

void worker::Worker::Pgt(QStringList words)
{
    int id = words[1].mid(1).toInt();
    int ressource = words[2].toInt();

    if (ressource == 0) {
        qDebug() << "Joueur : " << id << " a collecte de Food.";
    } else if (ressource == 1) {
        qDebug() << "Joueur : " << id << " a collecte de Linemate.";
    } else if (ressource == 2) {
        qDebug() << "Joueur : " << id << " a collecte de Deraumere.";
    } else if (ressource == 3) {
        qDebug() << "Joueur : " << id << " a collecte de Sibur.";
    } else if (ressource == 4) {
        qDebug() << "Joueur : " << id << " a collecte de Mendiane.";
    } else if (ressource == 5) {
        qDebug() << "Joueur : " << id << " a collecte de Phiras.";
    } else if (ressource == 6) {
        qDebug() << "Joueur : " << id << " a collecte de Thystame.";
    } else {
        qDebug() << "Ressource inconnue collectee par le joueur :" << id;
    }
}

void worker::Worker::Pdi(QStringList words)
{
    int id = words[1].mid(1).toInt();

    for (auto &player : _players) {
        if (player->getId() == id) {
            player->setAlive(false);
            qDebug() << "Joueur mort:" << id;
            return;
        }
    }
}

void worker::Worker::Ebo(QStringList words)
{
    for (auto &egg : _eggs) {
        if (egg->getId() == words[1].mid(1).toInt()) {
            egg->setHatched(true);
            qDebug() << "Oeuf vient d'eclore :" << words[1].mid(1).toInt();
            return;
        }
    }
}

void worker::Worker::Edi(QStringList words)
{
    for (auto &egg : _eggs) {
        if (egg->getId() == words[1].mid(1).toInt()) {
            egg->setHatched(true);
            qDebug() << "Oeuf vient d'etre detruit :" << words[1].mid(1).toInt();
            return;
        }
    }
}

void worker::Worker::Sst(QStringList words)
{
    _sgt = words[1].toInt();
}

void worker::Worker::Seg(QStringList words)
{
    qDebug() << "Fin de la partie :" << words[0];
    // implementation visualisation de la fin du jeu
}

void worker::Worker::Smg(QStringList words)
{
    qDebug() << "Message du Serveur :" << words[1];
}
