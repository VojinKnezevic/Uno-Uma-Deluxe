#include "deck.h"

Deck::Deck() {}

unsigned Deck::getNumberOfCards() { return m_cards.size(); }

void Deck::shuffle() {
    auto seed = std::random_device {};
    auto rng = std::default_random_engine {seed()};
    std::shuffle(std::begin(m_cards), std::end(m_cards), rng);
}
