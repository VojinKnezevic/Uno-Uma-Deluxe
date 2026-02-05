#include "lobbystate.h"

#include <QIODevice>

PlayerInfo::PlayerInfo()
    : id(0)
    , ready(false)
    , avatar(0)
{
}

PlayerInfo::PlayerInfo(quint8 id, const QString& username, bool ready, int avatar)
    : id(id)
    , username(username)
    , ready(ready)
    , avatar(avatar)
{
}

QDataStream& operator<<(QDataStream& stream, const PlayerInfo& player)
{
    stream << player.id << player.username << player.ready << player.avatar;
    return stream;
}

QDataStream& operator>>(QDataStream& stream, PlayerInfo& player)
{
    stream >> player.id >> player.username >> player.ready >> player.avatar;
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
