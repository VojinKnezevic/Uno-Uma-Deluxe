#include "deck.h"

Deck::Deck()
    : m_cards(QVector<Card>()) {}

unsigned Deck::getNumberOfCards() { return m_numOfCards; }

void Deck::shuffle() {
    auto seed = std::random_device {};
    auto rng = std::default_random_engine {seed()};
    std::shuffle(std::begin(m_cards), std::end(m_cards), rng);
}

Card Deck::drawTopCard() {
    Card topCard = m_cards.last();
    m_cards.pop_back();
    return topCard;
}

void Deck::addCard(Card card) { m_cards.push_back(card); }

bool Deck::isEmpty() { return m_cards.empty(); }
