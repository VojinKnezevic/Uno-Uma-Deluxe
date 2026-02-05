#include <setofcards.h>

SetOfCards::SetOfCards()
    : m_cards(QVector<Card>()) {}

void SetOfCards::addCard(const Card &card) { m_cards.push_back(card); }

bool SetOfCards::isEmpty() { return m_cards.empty(); }

Card SetOfCards::takeTopCard() {
    Card topCard = m_cards.last();
    m_cards.pop_back();
    return topCard;
}
