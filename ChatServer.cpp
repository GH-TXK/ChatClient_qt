#include "ChatServer.h"
#include <QDataStream>

ChatServer::ChatServer(QObject* parent) : QTcpServer(parent) {}

bool ChatServer::start(quint16 port) {
    return listen(QHostAddress::Any, port);
}

void ChatServer::incomingConnection(qintptr sd) {
    auto* s = new QTcpSocket(this);
    if (!s->setSocketDescriptor(sd)) { s->deleteLater(); return; }
    clients.insert(s);

    connect(s, &QTcpSocket::readyRead, this, [this, s] {
        static thread_local QByteArray buffer;
        buffer += s->readAll();
        // parse length-prefixed frames
        while (buffer.size() >= 4) {
            quint32 len = qFromBigEndian<quint32>(reinterpret_cast<const uchar*>(buffer.constData()));
            if (buffer.size() - 4 < static_cast<int>(len)) break;
            QByteArray payload = buffer.mid(4, len);
            buffer.remove(0, 4 + len);
            broadcast(payload);
        }
    });
    connect(s, &QTcpSocket::disconnected, this, [this, s] { removeClient(s); });
}

void ChatServer::removeClient(QTcpSocket* s) {
    clients.remove(s);
    s->deleteLater();
}

void ChatServer::broadcast(const QByteArray& payload) {
    QByteArray frame;
    frame.resize(4 + payload.size());
    qToBigEndian<quint32>(payload.size(), reinterpret_cast<uchar*>(frame.data()));
    memcpy(frame.data() + 4, payload.constData(), payload.size());
    for (auto* c : clients) {
        if (c->state() == QAbstractSocket::ConnectedState)
            c->write(frame);
    }
}
