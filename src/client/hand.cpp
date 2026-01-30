#include "hand.h"

Hand::Hand(): m_cards(QVector<Card>()) {}

Card Hand::getSelectedCard() { return m_selectedCard; }

void Hand::render(QPainter painter) {
    QRect cardRectangle(0, 0, 50, 100);
    CardRenderer *renderer = new CardRenderer();
    renderer->render(painter, m_selectedCard, cardRectangle);
}
