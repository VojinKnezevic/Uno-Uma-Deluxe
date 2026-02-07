#include <gameserver.h>
#include <message.h>
#include <messagetype.h>
#include <game.h>

GameServer::GameServer(QObject* parent)
    : QObject(parent)
    , m_server(new QTcpServer(this))
    , m_nextPlayerId(1)
    , m_game(nullptr)
    , m_hostSocket(nullptr)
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
    m_hostSocket = nullptr;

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

        PlayerInfo playerInfo(m_nextPlayerId++, QString("Player%1").arg(m_nextPlayerId - 1), false, 0);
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
    if (!socket || !m_clients.contains(socket)) return;

    PlayerInfo playerInfo = m_clients.value(socket);
    bool isHost = (socket == m_hostSocket);

    emit playerLeft(playerInfo.username);
    m_clients.remove(socket);
    m_buffers.remove(socket);
    socket->deleteLater();

    if (m_game) {
        if (isHost) {
            broadcastGameEnded(0);
            delete m_game;
            m_game = nullptr;
        } else {
            ChatMessage sysMsg("", playerInfo.username + " je napustio/napustila igru");
            Message sysMsgMessage(MessageType::ChatMessage, sysMsg.serialize());
            broadcast(sysMsgMessage);

            bool gameEnded = m_game->removePlayer(playerInfo.id);
            if (gameEnded) {
                delete m_game;
                m_game = nullptr;
            }
        }
    } else {
        broadcastLobbyState();
        ChatMessage sysMsg("", playerInfo.username + " je napustio/napustila igru");
        Message sysMsgMessage(MessageType::ChatMessage, sysMsg.serialize());
        broadcast(sysMsgMessage);
    }

    if (isHost) m_hostSocket = nullptr;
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
            int avatar = 0;
            stream >> username >> password >> avatar;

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
                if (!m_hostSocket)
                    m_hostSocket = socket;
                m_clients[socket].username = username;
                m_clients[socket].avatar = avatar;
                broadcastLobbyState();

                ChatMessage sysMsg("", username + " je u lobiju sada");
                Message sysMsgMessage(MessageType::ChatMessage, sysMsg.serialize());
                broadcast(sysMsgMessage);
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
        else if (message.type() == MessageType::ReadyToggle) {
            QDataStream stream(message.payload());
            stream.setVersion(QDataStream::Qt_DefaultCompiledVersion);
            bool ready;
            stream >> ready;

            m_clients[socket].ready = ready;
            broadcastLobbyState();

            QString username = m_clients[socket].username;
            if (ready) {
                broadcastSystemChat(username + " je spreman");
            } else {
                broadcastSystemChat(username + " nije spreman");
            }
        }
        else if (message.type() == MessageType::StartGame) {
            if (!m_game) {
                m_game = new Game(this, this);
                m_game->addPlayer(m_lobbyState);
                m_game->start();
            }
        }
        else if (message.type() == MessageType::PlayCard) {
            if (m_game) {
                QDataStream stream(message.payload());
                stream.setVersion(QDataStream::Qt_DefaultCompiledVersion);
                quint32 cardIndex;
                stream >> cardIndex;

                quint8 playerId = m_clients[socket].id;
                m_game->playCard(playerId, cardIndex);
            }
        }
        else if (message.type() == MessageType::SelectColor) {
            if (m_game) {
                QDataStream stream(message.payload());
                stream.setVersion(QDataStream::Qt_DefaultCompiledVersion);
                QString color;
                stream >> color;

                quint8 playerId = m_clients[socket].id;
                m_game->selectColor(playerId, color);

                const Player& p = m_game->getPlayer(playerId);

                Card::COLOR colorEnum = Card::colorStringToEnum(color);
                QString colorTranslated = Card::colorEnumToStringTranslated(colorEnum);

                ChatMessage sysMsg("", p.getUsername() + " je promenio/promenila boju u " + colorTranslated);
                Message sysMsgMessage(MessageType::ChatMessage, sysMsg.serialize());
                broadcast(sysMsgMessage);
            }
        }
        else if (message.type() == MessageType::DrawCard) {
            if (m_game) {
                quint8 playerId = m_clients[socket].id;
                m_game->drawCard(playerId, 1);
                m_game->endTurn();
            }
        }
        else if (message.type() == MessageType::CallUno) {
            if (m_game) {
                quint8 playerId = m_clients[socket].id;
                m_game->callUno(playerId);
            }
        }
        else if (message.type() == MessageType::LeaveGame) {
            socket->disconnectFromHost();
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

void GameServer::setGame(Game* game)
{
    m_game = game;
}

void GameServer::broadcastGameState(const GameState& state)
{
    QByteArray payload = state.serialize();
    Message message(MessageType::GameStateUpdate, payload);
    broadcast(message);
}

void GameServer::broadcastPersonalizedGameState(const GameState& fullState)
{
    for (QTcpSocket* socket : m_clients.keys()) {
        quint8 recipientId = m_clients[socket].id;

        GameState personalState;
        personalState.topCard = fullState.topCard;
        personalState.topColor = fullState.topColor;
        personalState.currentPlayerId = fullState.currentPlayerId;
        personalState.gameOver = fullState.gameOver;
        personalState.winnerId = fullState.winnerId;

        for (const PlayerGameInfo& player : fullState.players) {
            PlayerGameInfo personalPlayer;
            personalPlayer.id = player.id;
            personalPlayer.username = player.username;
            personalPlayer.numCards = player.numCards;

            if (player.id == recipientId) {
                personalPlayer.hand = player.hand;
            }

            personalState.players.append(personalPlayer);
        }

        QByteArray payload = personalState.serialize();
        Message message(MessageType::GameStateUpdate, payload);
        sendTo(socket, message);
    }
}

void GameServer::broadcastGameStarted()
{
    Message message(MessageType::GameStarted);
    broadcast(message);
}

void GameServer::broadcastSystemChat(const QString& text)
{
    ChatMessage sysMsg("", text);
    Message sysMsgMessage(MessageType::ChatMessage, sysMsg.serialize());
    broadcast(sysMsgMessage);
}

void GameServer::sendSystemChatTo(quint8 playerId, const QString& text)
{
    ChatMessage sysMsg("", text);
    Message msg(MessageType::ChatMessage, sysMsg.serialize());
    for (auto it = m_clients.begin(); it != m_clients.end(); ++it) {
        if (it.value().id == playerId) {
            sendTo(it.key(), msg);
            return;
        }
    }
}

void GameServer::broadcastGameEnded(quint8 winnerId)
{
    QByteArray payload;
    QDataStream stream(&payload, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_DefaultCompiledVersion);
    stream << winnerId;

    Message message(MessageType::GameEnded, payload);
    broadcast(message);
}
