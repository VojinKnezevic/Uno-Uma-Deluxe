#ifndef HAND_H
#define HAND_H

#include "../ui/cardrenderer.h"
#include <QGraphicsScene>

class Hand: public QGraphicsScene
{
    Q_OBJECT

public:
    Hand();

    void setCardPosition(CardRenderer *card, int index);
    void newCardPlacement(CardRenderer *card);
    void updateCardPlacement();
    void updateHand();
    QVector<CardRenderer*> getCards();
    void selectIndex(int index);
    int getIndex();
    Card selectedCard();

signals:
    void selectCard(CardRenderer *card);

public slots:
    void addCard(CardRenderer *card);
    void removeCard(CardRenderer *card);

private:
    QVector<CardRenderer*> m_renderedCards;
    int m_selectedIndex;
    CardRenderer *m_selectedCard;
};

#endif // HAND_H
