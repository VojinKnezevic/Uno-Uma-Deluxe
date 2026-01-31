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

bool Card::operator==(const Card &card) const {
    return color() == card.color() && type() == card.type() && numberValue() == card.numberValue();
}

bool Card::operator!=(const Card &card) const { return !(*this == card); }

bool Card::canBePlayed(const Card &card, const Card &currentTopCard) const {
    if (card.type() == wild || card.type() == wild_draw_four) { return true; }
    if (card.color() == currentTopCard.color()) { return true; }
    if (card.numberValue() != -1) {
        if (card.numberValue() == currentTopCard.numberValue()) { return true; }
    }
    return card.type() == currentTopCard.type();
}

QString Card::colorEnumToString() {
    switch(m_color) {
        case COLOR::blue:
            return "Blue";
        case COLOR::red:
            return "Red";
        case COLOR::green:
            return "Green";
        case COLOR::yellow:
            return "Yellow";
        case COLOR::black:
            return "Black";
        default:
            // TO-DO: Add way to debug this more precisely
            return "Unknown color";
    }
}

Card::COLOR colorStringToEnum(QString &colorName) {
    if (colorName == "Blue") { return Card::COLOR::blue; }
    if (colorName == "Red") { return Card::COLOR::red; }
    if (colorName == "Green") { return Card::COLOR::green; }
    if (colorName == "Yellow") { return Card::COLOR::yellow; }
    if (colorName == "Black") { return Card::COLOR::black; }
    // TO-DO: Add way to debug this and return something else for an unknown value
    return Card::COLOR::black;
}
