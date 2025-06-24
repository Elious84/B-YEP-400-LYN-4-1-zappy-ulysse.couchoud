#ifndef TCPCLIENT_H
#define TCPCLIENT_H

#include <QObject>
#include <QTcpSocket>
#include <QHostAddress>
#include <QDebug>
#include <QCoreApplication>
#include <QQueue>
#include <QTimer>
#include <QThread>
#include "Includes.hpp"

class TcpClient : public QObject
{
    Q_OBJECT
    public:
        explicit TcpClient(QObject *parent = nullptr);
        void connectToServer(const QString &ip, quint16 port);
        void sendMessage(const QString &message);
        QString nextMessage();
        bool hasPendingMessages() const;

    signals:
        void newMessage(const QString &message);

    private slots:
        void onConnected();
        void onReadyRead();
        void onDisconnected();
        void onErrorOccurred(QAbstractSocket::SocketError socketError);

    private:
        QTcpSocket *socket;
        QQueue<QString> messageQueue;
        QTimer *processTimer;
};

#endif // TCPCLIENT_H