#ifndef PLAYER_H
#define PLAYER_H

#include <QElapsedTimer>
#include <hand.h>
#include <lobbystate.h>

class Player
{
public:
    Player();
    Player(quint8 id, const QString &username, bool ready);

    unsigned getNumOfCards() const;
    Card throwCard(unsigned index);
    Card getCard(unsigned index) const;
    void takeCard(const Card &card);
    QString getUsername() const;
    QVector<Card> getPlayerHand() const;
    quint8 getPlayerId() const;
    bool unoPressed() const;
    void setUnoPressed(bool uno);
    const QElapsedTimer& oneCardTimer() const;

private:
    PlayerInfo m_playerInfo;
    QVector<Card> m_hand;
    bool m_unoButtonPressed;
    QElapsedTimer m_oneCardTimer;
};

#endif // PLAYER_H
