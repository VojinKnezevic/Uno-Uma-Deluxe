#ifndef GAMESERVER_H
#define GAMESERVER_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QMap>
#include <chatmessage.h>
#include <lobbystate.h>
#include <message.h>
#include <gamestate.h>

class Game;

class GameServer : public QObject {
    Q_OBJECT

public:
    explicit GameServer(QObject* parent = nullptr);
    ~GameServer();

    bool start(quint16 port, const QString& password = QString());
    void stop();
    bool isRunning() const;
    quint16 port() const;

    void setPassword(const QString& password);
    QString password() const;

    void setGame(Game* game);

    void broadcastGameState(const GameState& state);
    void broadcastPersonalizedGameState(const GameState& state);
    void broadcastGameStarted();
    void broadcastGameEnded(quint8 winnerId);
    void broadcastSystemChat(const QString& text);
    void sendSystemChatTo(quint8 playerId, const QString& text);

signals:
    void playerJoined(const QString& username);
    void playerLeft(const QString& username);
    void serverStarted(quint16 port);
    void serverStopped();
    void chatMessageReceived(const QString& sender, const QString& text);

private slots:
    void onNewConnection();
    void onClientDisconnected();
    void onDataReceived();

private:
    void broadcast(const Message& message);
    void sendTo(QTcpSocket* socket, const Message& message);
    void broadcastLobbyState();

    QTcpServer* m_server;
    QMap<QTcpSocket*, PlayerInfo> m_clients;
    QMap<QTcpSocket*, QByteArray> m_buffers;
    quint8 m_nextPlayerId;
    QString m_password;
    LobbyState m_lobbyState;
    Game* m_game;
    QTcpSocket* m_hostSocket = nullptr;
};

#endif
