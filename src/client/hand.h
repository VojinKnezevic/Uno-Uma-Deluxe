#ifndef HAND_H
#define HAND_H

#include "../ui/cardrenderer.h"
#include <QGraphicsScene>

class Hand: public QGraphicsScene
{
    Q_OBJECT

public:
    Hand();

    void cardPlacement();
    void updateHand();

    void selectIndex(int index);
    int getIndex();
    CardRenderer selectedCard();
    void render(QPainter *painter);

signals:
    void selectCard(CardRenderer *card);

public slots:
    void addCard(CardRenderer *card, int index);
    void removeCard(CardRenderer *card);

private:
    QVector<CardRenderer*> m_renderedCards;
    int m_selectedIndex;
    CardRenderer *m_selectedCard;
};

#endif // HAND_H
