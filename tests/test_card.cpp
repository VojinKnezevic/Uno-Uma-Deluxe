#define CATCH_CONFIG_MAIN
#include <catch2/catch_all.hpp>

#include <card.h>

TEST_CASE("Two objects of type Card are compared", "[card][operator ==]") {
    SECTION("Cards are equal if and only if they have the same number, type and color") {
        // Arrange
        Card card1(Card::COLOR::blue, Card::SPECIAL_CARD::not_special, 3);
        Card card2(Card::COLOR::blue, Card::SPECIAL_CARD::not_special, 3);

        // Act
        bool areCardsEqual = (card1 == card2);

        // Assert
        REQUIRE(areCardsEqual == true);
    }
    SECTION("If two card objects do not have the same color, type and number, they are not equal") {
        // Arrange
        Card card(Card::COLOR::blue, Card::SPECIAL_CARD::not_special, 3);
        Card cardDifferentNumber(Card::COLOR::blue, Card::SPECIAL_CARD::not_special, 7);
        Card cardDifferentType(Card::COLOR::blue, Card::SPECIAL_CARD::draw_two);
        Card cardWild(Card::COLOR::black, Card::SPECIAL_CARD::wild);

        // Act
        bool differentNumber = (card == cardDifferentNumber);
        bool differentType = (card == cardDifferentType);
        bool wild = (card == cardWild);
        bool specialCards = (cardWild == cardDifferentType);

        // Assert
        REQUIRE(differentNumber == false);
        REQUIRE(differentType == false);
        REQUIRE(wild == false);
        REQUIRE(specialCards == false);
    }
}
