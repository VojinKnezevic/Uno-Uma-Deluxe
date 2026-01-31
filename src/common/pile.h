#ifndef PILE_H
#define PILE_H

#include <setofcards.h>

class Pile: public SetOfCards
{
public:
    Pile();
    Card topCard();
    void setTopColor(QString &color);
    QString topColor();

private:
    QString m_topCardColor;
};

#endif // PILE_H
