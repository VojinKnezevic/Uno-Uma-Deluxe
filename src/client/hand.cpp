#include <hand.h>
#include <QDebug>

Hand::Hand(QObject *parent)
    : QGraphicsScene(parent)
    , m_viewWidth(550)
    , m_viewHeight(150)
    , m_hoveredCardIndex(-1)
{}

void Hand::updateCardPlacement() {
    if (m_renderedCards.isEmpty()) return;

    int margins = 20;
    int numCards = m_renderedCards.size();
    int maxCardHeight = m_viewHeight - margins;
    int cardHeight = maxCardHeight;
    int cardWidth = cardHeight * 128/196;
    float hoveroffset = 0.7;

//  m_viewWidth = cardWidth*(numCards-1)*offset+cardWidth
//  m_viewWidth - cardWidth = cardWidth*(numCards - 1) * offset
//  (m_viewWidth - cardWidth) / (cardWidth*(numCards - 1) = offset

    float offset = 2;
    if (numCards - 1 != 0){
        offset = (m_viewWidth - 2*margins - cardWidth) / (float)(cardWidth*(numCards - 1));
    }
    if (offset > 1.1) offset = 1.1;
    if (offset < 0.3) offset = 0.3;
    float offsetdiff = (offset < hoveroffset) ? hoveroffset-offset : 0;

    for (int i = 0; i < numCards; i++) {
        CardRenderer* card = m_renderedCards[i];
        card->updateGeometry();
        card->setCardWidth(cardWidth);
        card->setCardHeight(cardHeight);
        int x = i * card->getCardWidth() * offset+margins;
        if (m_hoveredCardIndex != -1 && i > m_hoveredCardIndex && offset < hoveroffset)
            x += card->getCardWidth()*offsetdiff;
        int y = -5;
        card->setPos(x, y);
    }
    setSceneRect(0, 0, cardWidth*(numCards-1)*offset+cardWidth+offsetdiff*cardWidth+2*margins, cardHeight);
}

QVector<CardRenderer*> Hand::getCards() { return m_renderedCards; }

void Hand::setPlayerIndex(quint8 index) { m_selectedPlayerIndex = index; }

quint8 Hand::getPlayerIndex() { return m_selectedPlayerIndex; }

Card Hand::selectedCard() { return m_selectedCard->getCard(); }

void Hand::setHoveredCardIndex(int index)
{
    m_hoveredCardIndex = index;
    updateCardPlacement();
}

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
    //qDebug() << "Card click coordinates: " << event->scenePos();

    if (event->isAccepted()) { return; }

    QGraphicsItem *cardGraphicsItem = itemAt(event->scenePos(), QTransform());
    CardRenderer *card = dynamic_cast<CardRenderer*>(cardGraphicsItem);

    if (card != nullptr && card->getVisibility() == true) {
        //qDebug() << "emit";
        event->accept();
        emit selectCard(card);
    }
    else
        event->ignore();
}

void Hand::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
    QGraphicsItem *cardGraphicsItem = itemAt(event->scenePos(), QTransform());
    CardRenderer *card = dynamic_cast<CardRenderer*>(cardGraphicsItem);

    if (card != nullptr && card->getVisibility() == true) {
        int i;
        for (i = 0; i < m_renderedCards.size(); i++){
            if (card == m_renderedCards[i]) break;
        }
        setHoveredCardIndex(i);
        event->accept();
    }
    else {
        setHoveredCardIndex(-1);
        event->ignore();
    }
}

void Hand::setViewWidth(int width) {
    m_viewWidth = width;
    updateCardPlacement();
}

void Hand::setViewHeight(int height) {
    m_viewHeight = height;
    updateCardPlacement();
}
