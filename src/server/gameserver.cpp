#include "gameserver.h"

GameServer::GameServer(QObject* parent)
    : QObject(parent)
    , m_server(new QTcpServer(this))
{
}

GameServer::~GameServer()
{
    stop();
}

bool GameServer::start(quint16 port)
{
    Q_UNUSED(port)
    return false;
}

void GameServer::stop()
{
}

bool GameServer::isRunning() const
{
    return false;
}
