#ifndef CARDRENDERER_H
#define CARDRENDERER_H

#include <card.h>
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
    int m_cardHeight;
    int m_cardWidth;
    bool m_isCardVisibleForPlayer;
};

#endif // CARDRENDERER_H
