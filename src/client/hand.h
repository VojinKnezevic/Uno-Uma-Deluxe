#ifndef HAND_H
#define HAND_H

#include <cardrenderer.h>
#include <QGraphicsScene>
#include <QGraphicsSceneMouseEvent>

class Hand: public QGraphicsScene
{
    Q_OBJECT

public:
    Hand(QObject *parent = nullptr);

    QVector<CardRenderer*> getCards();
    void clearCards();
    void setPlayerIndex(quint8 index);
    quint8 getPlayerIndex();
    void setViewWidth(int width);
    void setViewHeight(int height);

private:
    void updateCardPlacement();
    Card selectedCard();
    void setHoveredCardIndex(int index);

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent *event) override;

signals:
    void selectCard(CardRenderer *card);

public slots:
    void addCard(CardRenderer *card, quint8 index);
    void removeCard(CardRenderer *card);

private:
    QVector<CardRenderer*> m_renderedCards;
    quint8 m_selectedPlayerIndex;
    CardRenderer *m_selectedCard;
    int m_viewWidth;
    int m_viewHeight;
    int m_hoveredCardIndex;
};

#endif // HAND_H
