#ifndef GAMESTATE_H
#define GAMESTATE_H

#include <QVector>
#include <QString>
#include <QByteArray>
#include <card.h>

struct PlayerGameInfo {
    quint8 id;
    QString username;
    quint8 numCards;
    QVector<Card> hand;
};

struct GameState {
    Card topCard;
    QString topColor;
    quint8 currentPlayerId;
    QVector<PlayerGameInfo> players;
    bool gameOver;
    quint8 winnerId;

    QByteArray serialize() const;
    static GameState deserialize(const QByteArray& data);
};

#endif
