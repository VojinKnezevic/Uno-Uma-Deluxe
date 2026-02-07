#define CATCH_CONFIG_MAIN
#include <catch2/catch_all.hpp>

#include <setofcards.h>
#include <card.h>

TEST_CASE("SetOfCards adding and removing", "[setofcards][add-remove]") {
    // Arrange
    SetOfCards set;

    for (int i = 0; i < 5; i++)
        set.addCard(Card(Card::COLOR::blue, Card::SPECIAL_CARD::not_special, i));

    // Act
    bool wasNotEmpty = !set.isEmpty();

    QVector<Card> cards;
    for (int i = 0; i < 5; i++)
        cards.append(set.takeTopCard());

    // Assert
    SECTION("Set was not empty after adding cards") {
        REQUIRE(wasNotEmpty);
    }

    SECTION("Cards were removed in reverse order") {
        for (int i = 0; i < 5; i++)
            REQUIRE(cards[i].numberValue() == 4 - i);
    }

    SECTION("Set is empty after removing all cards") {
        REQUIRE(set.isEmpty());
    }
}
