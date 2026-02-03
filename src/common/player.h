#ifndef PLAYER_H
#define PLAYER_H

#include <hand.h>

class Player
{
public:
    Player(QString &username);

    unsigned getNumOfCards();
    Card throwCard(unsigned index);
    Card getCard(unsigned index);
    void takeCard(Card &card);
    QString getUsername();
    QVector<Card> getPlayerHand();

private:
    QString m_username;
    QVector<Card> m_hand;
};

#endif // PLAYER_H
