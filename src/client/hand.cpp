#include "hand.h"

Hand::Hand() {}

void Hand::cardPlacement() {
    int x = 0;
    int y = 0;
    int cardIndex = 0;

    for (auto card: m_renderedCards) {
        cardIndex = m_renderedCards.indexOf(card);
        x = cardIndex * card->getCardWidth();
        card->setPos(x, y);
    }
}

void Hand::updateHand() {
    if (!m_renderedCards.isEmpty()) {
        int handWidth = m_renderedCards.first()->getCardWidth() * m_renderedCards.size();
        int handHeight = m_renderedCards.first()->getCardHeight();
        this->setSceneRect(0, 0, handWidth, handHeight);
    }
}
