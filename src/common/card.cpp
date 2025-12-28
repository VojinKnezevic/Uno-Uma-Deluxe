#include "card.h"

Card::Card() {}

Card::~Card() {}

Card::Card(Card::COLOR color, int number)
    : m_color(color), m_number(number) {}

Card::Card(Card::COLOR color, Card::SPECIAL_CARD type)
    : m_color(color), m_type(type) {}

Card::Card(Card::SPECIAL_CARD type)
    : m_type(type) {}

Card::COLOR Card::color() const { return m_color; }

Card::SPECIAL_CARD Card::type() const { return m_type; }

int Card::numberValue() const { return m_number; }
