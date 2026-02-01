#include <pile.h>

Pile::Pile() {}

Card Pile::topCard() { return  *m_cards.last(); }

void Pile::setTopColor(QString &color) { m_topCardColor = color; }

QString Pile::topColor() { return m_topCardColor; }
