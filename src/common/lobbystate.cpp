#include "lobbystate.h"

#include <QIODevice>

PlayerInfo::PlayerInfo()
    : id(0)
    , ready(false)
{
}

PlayerInfo::PlayerInfo(quint8 id, const QString& username, quint8 avatar, bool ready)
    : id(id)
    , username(username)
    , avatar(avatar)
    , ready(ready)
{
}

QDataStream& operator<<(QDataStream& stream, const PlayerInfo& player)
{
    stream << player.id << player.username << player.avatar << player.ready;
    return stream;
}

QDataStream& operator>>(QDataStream& stream, PlayerInfo& player)
{
    stream >> player.id >> player.username >> player.avatar >> player.ready;
    return stream;
}

LobbyState::LobbyState()
    : gameInProgress(false)
{
}

QByteArray LobbyState::serialize() const
{
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_DefaultCompiledVersion);

    stream << hostName << gameInProgress << players;

    return data;
}

LobbyState LobbyState::deserialize(const QByteArray& data)
{
    LobbyState state;
    QDataStream stream(data);
    stream.setVersion(QDataStream::Qt_DefaultCompiledVersion);

    stream >> state.hostName >> state.gameInProgress >> state.players;

    return state;
}
