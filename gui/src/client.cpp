/*
** EPITECH PROJECT, 2024
** test
** File description:
** tcpclient.cpp
*/

#include "../inc/client.hpp"

TcpClient::TcpClient(QObject *parent) : QObject(parent)
{
    socket = new QTcpSocket(this);

    connect(socket, &QTcpSocket::connected, this, &TcpClient::onConnected);
    connect(socket, &QTcpSocket::readyRead, this, &TcpClient::onReadyRead);
    connect(socket, &QTcpSocket::disconnected, this, &TcpClient::onDisconnected);
    connect(socket, &QAbstractSocket::errorOccurred, this, &TcpClient::onErrorOccurred);
    processTimer = new QTimer(this);
    connect(processTimer, &QTimer::timeout, [this]() {
        if (hasPendingMessages()) {
            QString msg = nextMessage();
            qDebug() << "Traitement du message :" << msg;
            // Tu peux appeler ici une fonction de traitement
        }
    });
    processTimer->start(100);  // toutes les 100 ms
}

void TcpClient::connectToServer(const QString &ip, quint16 port)
{
    qDebug() << "Tentative de connexion à" << ip << ":" << port;
    socket->connectToHost(QHostAddress(ip), port);
}

void TcpClient::sendMessage(const QString &message)
{
    if (socket->state() == QAbstractSocket::ConnectedState) {
        socket->write(message.toUtf8());
    }
}

void TcpClient::onConnected()
{
    qDebug() << "Connecté au serveur !";
    sendMessage("GRAPHIC\n");
}

void TcpClient::onReadyRead()
{
    QByteArray data = socket->readAll();
    const QStringList parts = QString::fromUtf8(data).split("\n", Qt::SkipEmptyParts);
    for (const QString &part : parts) {
        emit newMessage(part.trimmed());
    }
}

void TcpClient::onDisconnected()
{
    qDebug() << "Déconnecté du serveur.";
}

void TcpClient::onErrorOccurred(QAbstractSocket::SocketError socketError)
{
    qWarning() << "Erreur:" << socketError << socket->errorString();
}

bool TcpClient::hasPendingMessages() const
{
    return !messageQueue.isEmpty();
}

QString TcpClient::nextMessage()
{
    if (messageQueue.isEmpty())
        return QString();
    return messageQueue.dequeue();
}
