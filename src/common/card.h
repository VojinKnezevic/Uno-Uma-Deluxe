#ifndef CARD_H
#define CARD_H

class Card
{
public:

    enum COLOR { blue, green, red, yellow, black };
    enum SPECIAL_CARD { reverse, skip, draw_two, wild, wild_draw_four };

    Card();

    Card(COLOR color, int number);

    Card(COLOR color, SPECIAL_CARD type);

    Card(SPECIAL_CARD type);

    ~Card();

    COLOR color() const;

    SPECIAL_CARD type() const;

    int numberValue() const;

    bool operator ==(const Card &card) const;

    bool operator !=(const Card &card) const;

    bool canBePlayed(const Card &card, const Card &currentTopCard) const;

private:
    COLOR m_color = black;
    SPECIAL_CARD m_type;
    int m_number = -1;
};

#endif // CARD_H
