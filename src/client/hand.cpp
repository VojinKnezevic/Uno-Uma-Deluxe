#include "hand.h"

Hand::Hand(): m_cards(QVector<Card>()) {}

Card Hand::getSelectedCard() { return m_selectedCard; }

void Hand::render(QPainter *painter) {

}
