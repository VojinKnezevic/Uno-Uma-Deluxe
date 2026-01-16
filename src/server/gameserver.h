#ifndef GAMESERVER_H
#define GAMESERVER_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QMap>
#include "../common/lobbystate.h"

class GameServer : public QObject {
    Q_OBJECT

public:
    explicit GameServer(QObject* parent = nullptr);
    ~GameServer();

    bool start(quint16 port);
    void stop();
    bool isRunning() const;
    quint16 port() const;

signals:
    void playerJoined(const QString& username);
    void playerLeft(const QString& username);
    void serverStarted(quint16 port);
    void serverStopped();

private slots:
    void onNewConnection();
    void onClientDisconnected();
    void onDataReceived();

private:
    QTcpServer* m_server;
    QMap<QTcpSocket*, PlayerInfo> m_clients;
    QMap<QTcpSocket*, QByteArray> m_buffers;
    quint8 m_nextPlayerId;
};

#endif
