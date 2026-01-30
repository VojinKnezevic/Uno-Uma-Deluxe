#ifndef CARDRENDERER_H
#define CARDRENDERER_H

#include "../common/card.h"
#include <QPainter>
#include <QRect>
#include <QSize>
#include <QColor>

class CardRenderer
{
public:
    CardRenderer();
    void render(QPainter &painter, Card card, QRect rectangle);
    void setCardSize(QSize size);
    QSize getCardSize();

private:
    QSize m_cardSize;
};

#endif // CARDRENDERER_H
