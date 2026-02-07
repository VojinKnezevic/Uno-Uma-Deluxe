#ifndef CARD_H
#define CARD_H

#include <QString>

class Card
{
public:

    enum COLOR { blue, green, red, yellow, black };
    enum SPECIAL_CARD { reverse, skip, draw_two, wild, wild_draw_four, not_special };

    Card(COLOR color = black, SPECIAL_CARD type = not_special, int number = -1);
    Card(const Card &card);
    ~Card();

    COLOR color() const;
    SPECIAL_CARD type() const;
    int numberValue() const;

    bool operator ==(const Card &card) const;
    bool operator !=(const Card &card) const;
    Card& operator=(const Card &card);
    bool canBePlayed(const Card &currentTopCard) const;

    QString colorEnumToString();
    static COLOR colorStringToEnum(QString &colorName);
    static QString colorEnumToStringTranslated(COLOR color);

    QString typeEnumToString();
    static SPECIAL_CARD typeStringToEnum(QString &specialCardName);

private:
    COLOR m_color;
    SPECIAL_CARD m_type;
    int m_number;
};

#endif // CARD_H
