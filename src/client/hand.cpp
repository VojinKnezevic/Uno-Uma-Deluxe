#include <hand.h>
#include <QDebug>

Hand::Hand(QObject *parent): QGraphicsScene(parent), m_viewWidth(550), m_viewHeight(150) {}

void Hand::updateCardPlacement() {
    if (m_renderedCards.isEmpty()) return;

    int numCards = m_renderedCards.size();
    int maxCardHeight = m_viewHeight - 20;
    int cardHeight = maxCardHeight;
    int cardWidth = cardHeight * 128/196;

    float offset;
    float rate = 0.1;
    float baseoffset = 1.1;
    int mincards = 5;
    float minoffset = 0.3;
    if (numCards <= mincards){
        offset = baseoffset;
    }
    else {
        offset = -(rate*(numCards-mincards)-baseoffset);
    }
    if (offset < minoffset) offset = minoffset;

    for (int i = 0; i < numCards; i++) {
        CardRenderer* card = m_renderedCards[i];
        card->updateGeometry();
        card->setCardWidth(cardWidth);
        card->setCardHeight(cardHeight);
        int x = i * card->getCardWidth() * offset;
        int y = -10;
        card->setPos(x, y);
    }
    setSceneRect(0, 0, cardWidth*(numCards-1)*offset+cardWidth, cardHeight);
}

QVector<CardRenderer*> Hand::getCards() { return m_renderedCards; }

void Hand::setPlayerIndex(quint8 index) { m_selectedPlayerIndex = index; }

quint8 Hand::getPlayerIndex() { return m_selectedPlayerIndex; }

Card Hand::selectedCard() { return m_selectedCard->getCard(); }

void Hand::addCard(CardRenderer *card, quint8 index) {
    if (m_selectedPlayerIndex == index) {
        m_renderedCards.append(card);
        updateCardPlacement();
    }
}

void Hand::removeCard(CardRenderer *card) {
    if (m_renderedCards.contains(card)) {
        this->removeItem(card);
        m_renderedCards.removeOne(card);
        delete card;

        updateCardPlacement();
    }
}

void Hand::clearCards() {
    QVector<CardRenderer*> cardsCopy = m_renderedCards;
    for (CardRenderer* card : cardsCopy) {
        removeCard(card);
    }
}

void Hand::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    qDebug() << "Card click coordinates: " << event->scenePos();

    if (event->isAccepted()) { return; }

    QGraphicsItem *cardGraphicsItem = itemAt(event->scenePos(), QTransform());
    CardRenderer *card = dynamic_cast<CardRenderer*>(cardGraphicsItem);

    if (card != nullptr && card->getVisibility() == true) {
        qDebug() << "emit";
        event->accept();
        emit selectCard(card);
    }
    else
        event->ignore();
}

void Hand::setViewWidth(int width) {
    m_viewWidth = width;
    updateCardPlacement();
}

void Hand::setViewHeight(int height) {
    m_viewHeight = height;
    updateCardPlacement();
}
