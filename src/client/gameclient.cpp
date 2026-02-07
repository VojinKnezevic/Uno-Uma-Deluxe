#include <gameclient.h>
#include <config.h>
#include <QDataStream>
#include <QIODevice>

GameClient::GameClient(QObject* parent)
    : QObject(parent)
    , m_socket(new QTcpSocket(this))
    , m_port(0)
{
    connect(m_socket, &QTcpSocket::connected, this, &GameClient::onConnected);
    connect(m_socket, &QTcpSocket::disconnected, this, &GameClient::onDisconnected);
    connect(m_socket, &QAbstractSocket::errorOccurred, this, &GameClient::onErrorOccurred);
    connect(m_socket, &QTcpSocket::readyRead, this, &GameClient::onReadyRead);
}

GameClient::~GameClient()
{
    disconnectFromServer();
}

void GameClient::connectToServer(const QString& host, quint16 port)
{
    if (m_socket->state() != QAbstractSocket::UnconnectedState) {
        m_socket->abort();
    }

    m_host = host;
    m_port = port;
    m_socket->connectToHost(host, port);
}

void GameClient::disconnectFromServer()
{
    if (!isConnected()) {
        return;
    }

    m_socket->disconnectFromHost();
}

bool GameClient::isConnected() const
{
    return m_socket->state() == QAbstractSocket::ConnectedState;
}

QString GameClient::host() const
{
    return m_host;
}

quint16 GameClient::port() const
{
    return m_port;
}

void GameClient::onConnected()
{
    emit connected();
}

void GameClient::onDisconnected()
{
    emit disconnected();
}

void GameClient::onErrorOccurred(QAbstractSocket::SocketError error)
{
    Q_UNUSED(error)
    emit errorOccurred(m_socket->errorString());
}

void GameClient::sendMessage(const Message& message)
{
    if (!isConnected()) {
        return;
    }

    QByteArray data = message.serialize();
    m_socket->write(data);
    m_socket->flush();
}

void GameClient::onReadyRead()
{
    m_buffer.append(m_socket->readAll());

    while (Message::isComplete(m_buffer)) {
        quint32 messageSize = Message::messageSize(m_buffer);
        QByteArray messageData = m_buffer.mid(sizeof(quint32), messageSize);
        m_buffer.remove(0, sizeof(quint32) + messageSize);

        Message message = Message::deserialize(messageData);

        if (message.type() == MessageType::LobbyStateUpdate) {
            m_lobbyState = LobbyState::deserialize(message.payload());
            emit lobbyStateChanged(m_lobbyState);
        }

        if (message.type() == MessageType::ChatMessage) {
            ChatMessage chatMsg = ChatMessage::deserialize(message.payload());
            emit chatMessageReceived(chatMsg.sender, chatMsg.text);
        }

        if (message.type() == MessageType::JoinResponse) {
            QDataStream stream(message.payload());
            stream.setVersion(QDataStream::Qt_DefaultCompiledVersion);
            quint8 resultValue;
            stream >> resultValue;

            JoinResult result = static_cast<JoinResult>(resultValue);
            emit joinResult(result);
        }

        if (message.type() == MessageType::GameStateUpdate) {
            GameState state = GameState::deserialize(message.payload());
            emit gameStateChanged(state);
        }

        if (message.type() == MessageType::GameStarted) {
            emit gameStarted();
        }

        if (message.type() == MessageType::GameEnded) {
            QDataStream stream(message.payload());
            stream.setVersion(QDataStream::Qt_DefaultCompiledVersion);
            quint8 winnerId;
            stream >> winnerId;
            emit gameEnded(winnerId);
        }

        emit messageReceived(message);
    }
}

void GameClient::joinLobby(const QString& username, const QString& password)
{
    Config& config = Config::getConfig();
    int avatar = config.mAvatar;

    QByteArray payload;
    QDataStream stream(&payload, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_DefaultCompiledVersion);
    stream << username << password << avatar;

    Message message(MessageType::Join, payload);
    sendMessage(message);
}

void GameClient::leaveLobby()
{
    Message message(MessageType::Leave);
    sendMessage(message);
}

void GameClient::setReady(bool ready)
{
    QByteArray payload;
    QDataStream stream(&payload, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_DefaultCompiledVersion);
    stream << ready;

    Message message(MessageType::ReadyToggle, payload);
    sendMessage(message);
}

const LobbyState& GameClient::lobbyState() const
{
    return m_lobbyState;
}

void GameClient::sendChatMessage(const QString& text)
{
    ChatMessage chatMsg("", text);
    QByteArray payload = chatMsg.serialize();
    Message message(MessageType::ChatMessage, payload);
    sendMessage(message);
}

void GameClient::playCard(unsigned cardIndex)
{
    QByteArray payload;
    QDataStream stream(&payload, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_DefaultCompiledVersion);
    stream << static_cast<quint32>(cardIndex);

    Message message(MessageType::PlayCard, payload);
    sendMessage(message);
}

void GameClient::selectColor(const QString &color)
{
    QByteArray payload;
    QDataStream stream(&payload, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_DefaultCompiledVersion);
    stream << color;

    Message message(MessageType::SelectColor, payload);
    sendMessage(message);
}

void GameClient::drawCard()
{
    Message message(MessageType::DrawCard);
    sendMessage(message);
}

void GameClient::callUno()
{
    Message message(MessageType::CallUno);
    sendMessage(message);
}

void GameClient::leaveGame()
{
    Message message(MessageType::LeaveGame);
    sendMessage(message);
}
