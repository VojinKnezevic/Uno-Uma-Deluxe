#ifndef PLAYER_H
#define PLAYER_H

#include "../client/hand.h"

class Player
{
public:
    Player(QString &username);

    unsigned getNumOfCards();
    Card throwCard(unsigned index);
    void takeCard(Card *card);
    QString getUsername();

private:
    QString m_username;
    Hand m_hand;
    unsigned m_numOfCards;
};

#endif // PLAYER_H
