#ifndef DECK_H
#define DECK_H

#include <algorithm>
#include <random>
#include <setofcards.h>

class Deck: public SetOfCards
{
public:
    Deck();
    unsigned getNumberOfCards();
    void shuffle();
};

#endif // DECK_H
