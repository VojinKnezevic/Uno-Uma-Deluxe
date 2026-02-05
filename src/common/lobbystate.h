#ifndef LOBBYSTATE_H
#define LOBBYSTATE_H

#include <QString>
#include <QVector>
#include <QDataStream>

struct PlayerInfo {
    quint8 id;
    QString username;
    quint8 avatar;
    bool ready;

    PlayerInfo();
    PlayerInfo(quint8 id, const QString& username, quint8 avatar, bool ready = false);
};

QDataStream& operator<<(QDataStream& stream, const PlayerInfo& player);
QDataStream& operator>>(QDataStream& stream, PlayerInfo& player);

struct LobbyState {
    QString hostName;
    QVector<PlayerInfo> players;
    bool gameInProgress;

    LobbyState();

    QByteArray serialize() const;
    static LobbyState deserialize(const QByteArray& data);
};

#endif
