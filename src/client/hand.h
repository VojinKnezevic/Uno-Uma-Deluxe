#ifndef HAND_H
#define HAND_H

#include "../ui/cardrenderer.h"

class Hand
{
public:
    Hand();
    void selectCard(Card card);
    Card getSelectedCard();
    void render(QPainter *painter);

private:
    QVector<Card> m_cards;
    int m_selectedIndex = -1;
    Card m_selectedCard;
};

#endif // HAND_H
