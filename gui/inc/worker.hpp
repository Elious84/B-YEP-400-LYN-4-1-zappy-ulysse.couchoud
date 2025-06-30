/*
** EPITECH PROJECT, 2024
** test
** File description:
** worker.hpp
*/

#ifndef WORKER_H
#define WORKER_H

#include <QObject>
#include <QStringList>
#include <QQueue>
#include <QMutex>
#include <QDebug>
#include <QTimer>
#include "parser.hpp"
#include "Includes.hpp"

class QPaintEvent;

namespace worker {

    struct circle {
        int x;
        int y;
        int radius;
    };

    struct square {
        int x;
        int y;
        int X;
        int Y;
        int size;
    };

    class BoardWidget : public QWidget {
        Q_OBJECT

    public:
        explicit BoardWidget(int xsize, int ysize, std::shared_ptr<Game::Map> map, std::vector<std::shared_ptr<Game::Team>> teams, std::vector<std::shared_ptr<Game::Player>> players, QStringList messages, QWidget *parent = nullptr);
        ~BoardWidget() = default;
        void drawBoard(QPaintEvent *event, QPainter &painter);
        void drawSelectedTeam(QPaintEvent *event, QPainter &painter);
        void drawTeams(QPaintEvent *event, QPainter &painter);
        void drawPlayers(QPaintEvent *event, QPainter &painter);
        void drawMessages(QPaintEvent *event, QPainter &painter);
        void drawRessources(QPaintEvent *event, QPainter &painter);
        void setTeams(std::vector<std::shared_ptr<Game::Team>> teams);
        void addMessage(QString message);
        void addPlayer(std::shared_ptr<Game::Player> player);
        void printPlayer(std::shared_ptr<Game::Player> player, int x, int y, QPainter &painter);
        void printDeadPlayer(std::shared_ptr<Game::Player> player, int x, int y, QPainter &painter);
        void addCircle(int x, int y);
        void drawCircles(QPaintEvent *event, QPainter &painter);
        void addSquares(int x, int y);
        void drawSquares(QPaintEvent *event, QPainter &painter);
        void eraseSquares(int x, int y);

    protected:
        void paintEvent(QPaintEvent *event) override;
        // void mousePressEvent(QMouseEvent *event) override;

    private:
        int _xSize;
        int _ySize;
        int _boardWidth;
        std::shared_ptr<Game::Map> _map;
        std::vector<std::shared_ptr<Game::Team>> _teams;
        std::shared_ptr<Game::Team> _selectedTeam;
        std::vector<QPushButton*> _clickTeamsList;
        std::vector<std::shared_ptr<Game::Player>> _players;
        std::vector<circle> _circles;
        std::vector<square> _squares;
        QStringList _messages;
    };

    class Worker : public QObject
    {
        Q_OBJECT
        public:
            explicit Worker(QObject *parent = nullptr);
            ~Worker() override {
                _map.reset();
                _board.reset();
                _players.clear();
                _eggs.clear();
                _teams.clear();
            };
            void enqueueMessage(const QString &msg);
            void NewTeam(const QString &name);
            void NewEgg(int id, int teamId, int x, int y);
            void NewPlayer(int id, int x, int y, int Orientation, int level, int teamId);
            void movePlayer(int id, int x, int y, int Orientation);
            void Bct(QStringList words);
            void Plv(QStringList words);
            void Ppo(QStringList words);
            void Pnw(QStringList words);
            void Pin(QStringList words);
            void Pex(QStringList words);
            void Pbc(QStringList words);
            void Pie(QStringList words);
            void Pic(QStringList words);
            void Pfk(QStringList words);
            void Pdr(QStringList words);
            void Pgt(QStringList words);
            void Pdi(QStringList words);
            void Ebo(QStringList words);
            void Edi(QStringList words);
            void Sst(QStringList words);
            void Seg(QStringList words);
            void Smg(QStringList words);

        public slots:
            void processMessages();

        private:
            QQueue<QString> _queue; // à faire
            QTimer *_timer;
            QMutex _mutex;
            std::shared_ptr<Game::Map> _map;
            std::vector<std::shared_ptr<Game::Team>> _teams;
            int _nombreTeams = 0;
            int _nombreEggs = 0;
            std::vector<std::shared_ptr<Game::Egg>> _eggs; // peut-être à faire
            int _sgt = 0;
            std::shared_ptr<BoardWidget> _board;
            int _playerId = 0;
            std::vector<std::shared_ptr<Game::Player>> _players;
            QStringList _messages; // à faire
    };
};

#endif // WORKER_H
