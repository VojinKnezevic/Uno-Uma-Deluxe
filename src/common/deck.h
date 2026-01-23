#ifndef DECK_H
#define DECK_H

#include <QVector>
#include <algorithm>
#include <random>
#include "card.h"

class Deck
{
public:
    Deck();
    unsigned getNumberOfCards();
    void shuffle();
    Card drawTopCard();
    void addCard(Card card);
    bool isEmpty();

private:
    QVector<Card> m_cards;
    unsigned m_numOfCards = 108;
};

#endif // DECK_H
