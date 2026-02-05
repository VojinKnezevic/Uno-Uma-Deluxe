#include "gameserver.h"
#include "../common/message.h"
#include "../common/messagetype.h"

GameServer::GameServer(QObject* parent)
    : QObject(parent)
    , m_server(new QTcpServer(this))
    , m_nextPlayerId(1)
{
    connect(m_server, &QTcpServer::newConnection, this, &GameServer::onNewConnection);
}

GameServer::~GameServer()
{
    stop();
}

bool GameServer::start(quint16 port, const QString& password)
{
    if (isRunning()) {
        return true;
    }

    m_password = password;

    if (!m_server->listen(QHostAddress::Any, port)) {
        return false;
    }

    emit serverStarted(port);
    return true;
}

void GameServer::stop()
{
    if (!isRunning()) {
        return;
    }

    for (QTcpSocket* socket : m_clients.keys()) {
        socket->disconnectFromHost();
        socket->deleteLater();
    }

    m_clients.clear();
    m_buffers.clear();
    m_nextPlayerId = 1;

    m_server->close();
    emit serverStopped();
}

bool GameServer::isRunning() const
{
    return m_server->isListening();
}

quint16 GameServer::port() const
{
    return m_server->serverPort();
}

void GameServer::onNewConnection()
{
    while (m_server->hasPendingConnections()) {
        QTcpSocket* socket = m_server->nextPendingConnection();

        // FIXME hard-coded avatar
        PlayerInfo playerInfo(m_nextPlayerId++, QString("Player%1").arg(m_nextPlayerId - 1), 0);
        m_clients.insert(socket, playerInfo);
        m_buffers.insert(socket, QByteArray());

        connect(socket, &QTcpSocket::disconnected, this, &GameServer::onClientDisconnected);
        connect(socket, &QTcpSocket::readyRead, this, &GameServer::onDataReceived);

        emit playerJoined(playerInfo.username);
        broadcastLobbyState();
    }
}

void GameServer::onClientDisconnected()
{
    QTcpSocket* socket = qobject_cast<QTcpSocket*>(sender());
    if (!socket || !m_clients.contains(socket)) {
        return;
    }

    PlayerInfo playerInfo = m_clients.value(socket);
    emit playerLeft(playerInfo.username);

    m_clients.remove(socket);
    m_buffers.remove(socket);

    socket->deleteLater();

    broadcastLobbyState();
}

void GameServer::onDataReceived()
{
    QTcpSocket* socket = qobject_cast<QTcpSocket*>(sender());
    if (!socket || !m_clients.contains(socket)) {
        return;
    }

    QByteArray& buffer = m_buffers[socket];
    buffer.append(socket->readAll());

    while (Message::isComplete(buffer)) {
        quint32 messageSize = Message::messageSize(buffer);
        QByteArray messageData = buffer.mid(sizeof(quint32), messageSize);
        buffer.remove(0, sizeof(quint32) + messageSize);

        Message message = Message::deserialize(messageData);

        if (message.type() == MessageType::Join) {
            QDataStream stream(message.payload());
            stream.setVersion(QDataStream::Qt_DefaultCompiledVersion);
            QString username, password;
            quint8 avatar;
            stream >> username >> avatar >> password;

            JoinResult result = JoinResult::Success;
            if(!m_password.isEmpty() && password != m_password){
                result = JoinResult::WrongPassword;
            }

            QByteArray responsePayload;
            QDataStream responseStream(&responsePayload, QIODevice::WriteOnly);
            responseStream.setVersion(QDataStream::Qt_DefaultCompiledVersion);
            responseStream << static_cast<quint8>(result);

            Message response(MessageType::JoinResponse, responsePayload);
            sendTo(socket, response);

            if(result == JoinResult::Success){
                m_clients[socket].username = username;
                m_clients[socket].avatar = avatar;
                broadcastLobbyState();
            }
        }
        else if (message.type() == MessageType::ChatMessage) {
            ChatMessage chatMsg = ChatMessage::deserialize(message.payload());

            QString sender = m_clients[socket].username;
            ChatMessage newChatMessage(sender, chatMsg.text, chatMsg.timestamp);

            QByteArray payload = newChatMessage.serialize();
            Message newMessage(MessageType::ChatMessage, payload);
            broadcast(newMessage);

            emit chatMessageReceived(sender, chatMsg.text);
        }
    }
}

void GameServer::setPassword(const QString& password)
{
    m_password = password;
}

QString GameServer::password() const
{
    return m_password;
}

void GameServer::broadcast(const Message& message)
{
    QByteArray data = message.serialize();
    for (QTcpSocket* socket : m_clients.keys()) {
        socket->write(data);
        socket->flush();
    }
}

void GameServer::sendTo(QTcpSocket* socket, const Message& message)
{
    if (!socket || !m_clients.contains(socket)) {
        return;
    }

    QByteArray data = message.serialize();
    socket->write(data);
    socket->flush();
}

void GameServer::broadcastLobbyState()
{
    m_lobbyState.players.clear();
    for (const PlayerInfo& player : m_clients.values()) {
        m_lobbyState.players.append(player);
    }

    QByteArray payload = m_lobbyState.serialize();
    Message message(MessageType::LobbyStateUpdate, payload);
    broadcast(message);
}
