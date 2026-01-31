#ifndef CARDRENDERER_H
#define CARDRENDERER_H

#include "../common/card.h"
#include <QPainter>
#include <QRect>
#include <QGraphicsItem>
#include <QPixmap>
#include <QGraphicsObject>

class CardRenderer: public QGraphicsObject
{
    Q_OBJECT
public:
    CardRenderer(Card *card);
    ~CardRenderer();

    QRect getBoundRectangle();
    void render(QPainter *painter, QRect rectangle);

    void setVisibility(bool visibility);
    bool getVisibility();

    void setCardHeight(int height);
    void setCardWidth(int width);
    int getCardHeight();
    int getCardWidth();
    Card getCard();

    QString getImage(Card* card);

signals:
    void selectCard(CardRenderer *card);

private:
    Card *m_card;
    int m_cardHeight = 65;
    int m_cardWidth = 100;
    bool m_isCardVisibleForPlayer = true;
};

#endif // CARDRENDERER_H
