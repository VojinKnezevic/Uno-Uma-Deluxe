#include <card.h>

Card::Card(Card::COLOR color, Card::SPECIAL_CARD type, int number)
    : m_color(color), m_type(type), m_number(number) {}

Card::Card(const Card &card)
    : m_color(card.color()), m_type(card.type()), m_number(card.numberValue()) {}

Card::~Card() {}

Card::COLOR Card::color() const { return m_color; }

Card::SPECIAL_CARD Card::type() const { return m_type; }

int Card::numberValue() const { return m_number; }

bool Card::operator==(const Card &card) const {
    return color() == card.color() && type() == card.type() && numberValue() == card.numberValue();
}

bool Card::operator!=(const Card &card) const { return !(*this == card); }

Card& Card::operator=(const Card &card) {
    m_color = card.color();
    m_type = card.type();
    m_number = card.numberValue();
    return *this;
}

bool Card::canBePlayed(const Card &currentTopCard) const {
    if (this->type() == wild || this->type() == wild_draw_four) { return true; }
    if (this->color() == currentTopCard.color()) { return true; }
    if (this->numberValue() != -1) {
        if (this->numberValue() == currentTopCard.numberValue()) { return true; }
    }
    else return this->type() == currentTopCard.type();
    return false;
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
            throw std::invalid_argument("Unknown color");
    }
}

QString Card::colorEnumToStringTranslated(COLOR color) {
    switch(color) {
    case COLOR::blue:
        return "plavu";
    case COLOR::red:
        return "crvenu";
    case COLOR::green:
        return "zelenu";
    case COLOR::yellow:
        return "žutu";
    case COLOR::black:
        return "crnu";
    default:
        throw std::invalid_argument("Unknown color");
    }
}

Card::COLOR Card::colorStringToEnum(QString &colorName) {
    if (colorName == "Blue") { return Card::COLOR::blue; }
    if (colorName == "Red") { return Card::COLOR::red; }
    if (colorName == "Green") { return Card::COLOR::green; }
    if (colorName == "Yellow") { return Card::COLOR::yellow; }
    if (colorName == "Black") { return Card::COLOR::black; }
    throw std::invalid_argument("Unknown color");
}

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
        throw std::invalid_argument("Unknown special type");
    }
}

Card::SPECIAL_CARD Card::typeStringToEnum(QString &specialCardName) {
    if (specialCardName == "Regular") { return SPECIAL_CARD::not_special; }
    if (specialCardName == "Wild_Draw_Four") { return SPECIAL_CARD::wild_draw_four; }
    if (specialCardName == "Wild") { return SPECIAL_CARD::wild; }
    if (specialCardName == "Draw_Two") { return SPECIAL_CARD::draw_two; }
    if (specialCardName == "Skip") { return SPECIAL_CARD::skip; }
    if (specialCardName == "Reverse") { return SPECIAL_CARD::reverse; }
    throw std::invalid_argument("Unknown special type");
}
