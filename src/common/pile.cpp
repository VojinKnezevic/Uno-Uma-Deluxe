#include "pile.h"

Pile::Pile()
    : m_cards(QVector<Card>()) {}

void Pile::addCard(Card card) { m_cards.push_back(card); }

Card Pile::topCard() { return m_cards.last(); }

void Pile::setTopColor(QString &color) { m_topCardColor = color; }

QString Pile::topColor() { return m_topCardColor; }

bool Pile::isEmpty() { return m_cards.empty(); }
