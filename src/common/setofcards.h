#ifndef SETOFCARDS_H
#define SETOFCARDS_H

#include <card.h>
#include <QVector>

class SetOfCards
{
public:
    SetOfCards();
    void addCard(const Card &card);
    bool isEmpty();
    Card takeTopCard();

protected:
    QVector<Card> m_cards;
};

#endif // SETOFCARDS_H
