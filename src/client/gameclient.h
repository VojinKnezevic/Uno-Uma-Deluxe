#ifndef GAMECLIENT_H
#define GAMECLIENT_H

#include <QObject>
#include <QTcpSocket>
#include <QHostAddress>
#include "../common/chatmessage.h"
#include "../common/message.h"
#include "../common/lobbystate.h"
#include "../common/messagetype.h"
#include "../common/gamestate.h"

class GameClient : public QObject {
    Q_OBJECT

public:
    explicit GameClient(QObject* parent = nullptr);
    ~GameClient();

    void connectToServer(const QString& host, quint16 port);
    void disconnectFromServer();
    bool isConnected() const;

    QString host() const;
    quint16 port() const;

    void sendMessage(const Message& message);

    void joinLobby(const QString& username, const QString& password = QString());
    void leaveLobby();
    void setReady(bool ready);
    void sendChatMessage(const QString& text);

    void playCard(unsigned cardIndex);
    void selectColor(const QString& color);
    void drawCard();
    void callUno();
    void leaveGame();

    const LobbyState& lobbyState() const;

signals:
    void connected();
    void disconnected();
    void errorOccurred(const QString& error);
    void messageReceived(const Message& message);
    void lobbyStateChanged(const LobbyState& state);
    void chatMessageReceived(const QString& sender, const QString& text);
    void joinResult(JoinResult result);
    void gameStateChanged(const GameState& state);
    void gameStarted();
    void gameEnded(quint8 winnerId);

private slots:
    void onConnected();
    void onDisconnected();
    void onErrorOccurred(QAbstractSocket::SocketError error);
    void onReadyRead();

private:
    QTcpSocket* m_socket;
    QString m_host;
    quint16 m_port;
    QByteArray m_buffer;
    LobbyState m_lobbyState;
};

#endif
