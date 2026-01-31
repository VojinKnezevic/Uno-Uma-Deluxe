#ifndef PLAYER_H
#define PLAYER_H

#include <hand.h>

class Player
{
public:
    Player(QString &username);

    unsigned getNumOfCards();
    Card throwCard(unsigned index);
    void takeCard(CardRenderer *card);
    QString getUsername();

private:
    QString m_username;
    QVector<CardRenderer*> m_hand;
};

#endif // PLAYER_H
