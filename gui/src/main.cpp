/*
** EPITECH PROJECT, 2024
** test
** File description:
** test.cpp
*/

#include "../inc/client.hpp"
#include "../inc/worker.hpp"

int main(int argc, char *argv[])
{
    if (argc != 5) {
        qDebug() << "Usage: ./client <team_name> <ip_address> <port>";
        return 1;
    }

    QString host = argv[2];
    if (host == "localhost")
        host = "127.0.0.1";

    QApplication a(argc, argv);

    TcpClient client;
    worker::Worker *worker = new worker::Worker;

    QThread *thread = new QThread;
    worker->moveToThread(thread);
    thread->start();

    QObject::connect(&client, &TcpClient::newMessage,
                     worker, &worker::Worker::enqueueMessage);
    client.connectToServer(host, static_cast<quint16>(std::atoi(argv[4])));
    return a.exec();
}
