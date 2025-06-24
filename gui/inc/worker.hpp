/*
** EPITECH PROJECT, 2024
** test
** File description:
** worker.hpp
*/

#ifndef WORKER_H
#define WORKER_H

#include <QObject>
#include <QQueue>
#include <QMutex>
#include "parser.hpp"
#include "Includes.hpp"

class Worker : public QObject
{
    Q_OBJECT
    public:
        explicit Worker(QObject *parent = nullptr);
        void enqueueMessage(const QString &msg);
        void NewTeam(const QString &name);
        void NewEgg(int id, int teamId, int x, int y);

    public slots:
        void processMessages();

    private:
        QQueue<QString> queue;
        QMutex mutex;
        std::shared_ptr<Game::Map> _map;
        std::vector<std::shared_ptr<Game::Team>> _teams;
        int _nombreTeams = 0;
        int _nombreEggs = 0;
        std::vector<std::shared_ptr<Game::Egg>> _eggs;
        int _sgt = 0;
};

#endif // WORKER_H
