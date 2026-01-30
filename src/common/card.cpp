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

Card::COLOR Card::colorStringToEnum(QString &colorName) {
    if (colorName == "Blue") { return Card::COLOR::blue; }
    if (colorName == "Red") { return Card::COLOR::red; }
    if (colorName == "Green") { return Card::COLOR::green; }
    if (colorName == "Yellow") { return Card::COLOR::yellow; }
    if (colorName == "Black") { return Card::COLOR::black; }
    // TO-DO: Add way to debug this and return something else for an unknown value
    return Card::COLOR::black;
}

// TO-DO: Add way to handle unknown special card types
QString Card::typeEnumToString() {
    switch (m_type) {
    case SPECIAL_CARD::reverse:
        return "Reverse";
    case SPECIAL_CARD::skip:
        return "Skip";
    case SPECIAL_CARD::draw_two:
        return "Draw_Two";
    case SPECIAL_CARD::wild:
        return "Wild";
    case SPECIAL_CARD::wild_draw_four:
        return "Wild_Draw_Four";
    case SPECIAL_CARD::not_special:
        return "Regular";
    default:
        return "Regular";
    }
}

// TO-DO: Add way to handle unknown special card types
Card::SPECIAL_CARD Card::typeStringToEnum(QString &specialCardName) {
    if (specialCardName == "Regular") { return SPECIAL_CARD::not_special; }
    if (specialCardName == "Wild_Draw_Four") { return SPECIAL_CARD::wild_draw_four; }
    if (specialCardName == "Wild") { return SPECIAL_CARD::wild; }
    if (specialCardName == "Draw_Two") { return SPECIAL_CARD::draw_two; }
    if (specialCardName == "Skip") { return SPECIAL_CARD::skip; }
    if (specialCardName == "Reverse") { return SPECIAL_CARD::reverse; }
    return SPECIAL_CARD::not_special;
}
