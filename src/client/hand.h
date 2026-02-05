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

    void setCardPosition(CardRenderer *card, int index);
    void newCardPlacement(CardRenderer *card);
    void updateCardPlacement();
    void updateHand();
    QVector<CardRenderer*> getCards();
    void setPlayerIndex(quint8 index);
    quint8 getPlayerIndex();
    Card selectedCard();
    void clearCards();
    void setViewWidth(int width);
    void setViewHeight(int height);

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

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
};

#endif // HAND_H
