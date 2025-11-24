// #ifndef CHATSERVER_H
// #define CHATSERVER_H

// #endif // CHATSERVER_H



#pragma once
#include <QTcpServer>
#include <QTcpSocket>
#include <QSet>
#include <QtEndian>

class ChatServer : public QTcpServer {
    Q_OBJECT
public:
    explicit ChatServer(QObject* parent = nullptr);
    bool start(quint16 port);
protected:
    void incomingConnection(qintptr socketDescriptor) override;
private:
    QSet<QTcpSocket*> clients;
    void removeClient(QTcpSocket* s);
    void broadcast(const QByteArray& payload);
};
