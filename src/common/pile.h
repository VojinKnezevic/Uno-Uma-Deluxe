#ifndef PILE_H
#define PILE_H

#include "card.h"
#include <QVector>

class Pile
{
public:
    Pile();
    void addCard(Card card);
    Card topCard();
    void setTopColor(QString &color);
    QString topColor();
    bool isEmpty();

private:
    QVector<Card> m_cards;
    QString m_topCardColor;
};

#endif // PILE_H
