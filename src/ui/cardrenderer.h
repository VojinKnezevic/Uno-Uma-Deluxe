#ifndef CARDRENDERER_H
#define CARDRENDERER_H

#include <card.h>
#include <QPainter>
#include <QGraphicsItem>
#include <QPixmap>
#include <QGraphicsObject>

class CardRenderer: public QGraphicsObject
{
    Q_OBJECT
public:
    CardRenderer(Card *card);
    ~CardRenderer();

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = nullptr) override;

    void setVisibility(bool visibility);
    bool getVisibility() const;

    void setCardHeight(int height);
    void setCardWidth(int width);
    int getCardHeight()const;
    int getCardWidth()const;
    Card getCard() const;
    void updateGeometry();

    static QString getImage(Card* card);

signals:
    void selectCard(CardRenderer *card);

private:
    Card *m_card;
    int m_cardHeight;
    int m_cardWidth;
    bool m_isCardVisibleForPlayer;
};

#endif // CARDRENDERER_H
