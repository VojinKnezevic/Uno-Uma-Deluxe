#include <hand.h>
#include <QDebug>

Hand::Hand(QObject *parent): QGraphicsScene(parent) {}

void Hand::setCardPosition(CardRenderer *card, int index) {
    int x = index * card->getCardWidth();
    int y = 0;
    card->setPos(x, y);
}

void Hand::updateCardPlacement() {
    int cardIndex = 0;

    for (auto card: m_renderedCards) {
        cardIndex = m_renderedCards.indexOf(card);
        setCardPosition(card, cardIndex);
    }
}

void Hand::updateHand() {
    if (!m_renderedCards.isEmpty()) {
        int handWidth = m_renderedCards.first()->getCardWidth() * m_renderedCards.size();
        int handHeight = m_renderedCards.first()->getCardHeight();
        this->setSceneRect(0, 0, handWidth, handHeight);
    }
}

QVector<CardRenderer*> Hand::getCards() { return m_renderedCards; }

void Hand::setPlayerIndex(quint8 index) { m_selectedPlayerIndex = index; }

quint8 Hand::getPlayerIndex() { return m_selectedPlayerIndex; }

Card Hand::selectedCard() { return m_selectedCard->getCard(); }

void Hand::newCardPlacement(CardRenderer *card) {
    int cardIndex;
    if (m_renderedCards.isEmpty()) { cardIndex = 0; }
    else cardIndex = m_renderedCards.size() - 1;

    setCardPosition(card, cardIndex);
}

void Hand::addCard(CardRenderer *card, quint8 index) {
    if (m_selectedPlayerIndex == index) {
        m_renderedCards.append(card);
        newCardPlacement(card);
        updateHand();
    }
}

void Hand::removeCard(CardRenderer *card) {
    if (m_renderedCards.contains(card)) {
        this->removeItem(card);
        m_renderedCards.removeOne(card);
        delete card;

        updateHand();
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
