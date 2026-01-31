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
    QVector<CardRenderer*> currentHand();

private:
    QString username;
    Hand hand;
    unsigned numOfCards;
};

#endif // PLAYER_H
