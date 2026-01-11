#include "gameserver.h"

GameServer::GameServer(QObject* parent)
    : QObject(parent)
    , m_server(new QTcpServer(this))
{
    connect(m_server, &QTcpServer::newConnection, this, &GameServer::onNewConnection);
}

GameServer::~GameServer()
{
    stop();
}

bool GameServer::start(quint16 port)
{
    if (isRunning()) {
        return true;
    }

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
        Q_UNUSED(socket)
    }
}
