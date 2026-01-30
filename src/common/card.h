#ifndef CARD_H
#define CARD_H

#include <QString>

class Card
{
public:

    enum COLOR { blue, green, red, yellow, black };
    enum SPECIAL_CARD { reverse, skip, draw_two, wild, wild_draw_four, not_special };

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

    QString colorEnumToString();
    COLOR colorStringToEnum(QString &colorName);

    QString typeEnumToString();
    SPECIAL_CARD typeStringToEnum(QString &specialCardName);

private:
    COLOR m_color = black;
    SPECIAL_CARD m_type = not_special;
    int m_number = -1;
};

#endif // CARD_H
