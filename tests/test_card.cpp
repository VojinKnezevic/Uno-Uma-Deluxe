#define CATCH_CONFIG_MAIN
#include <catch2/catch_all.hpp>

#include <card.h>

TEST_CASE("Two objects of type Card are compared if they are equal", "[card][operator ==]") {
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

TEST_CASE("Two objects of type Card are compared if they are not equal", "[card][operator !=]") {
    SECTION("Cards are equal if and only if they have the same number, type and color") {
        // Arrange
        Card card1(Card::COLOR::blue, Card::SPECIAL_CARD::not_special, 3);
        Card card2(Card::COLOR::blue, Card::SPECIAL_CARD::not_special, 3);

        // Act
        bool areCardsNotEqual = (card1 != card2);

        // Assert
        REQUIRE(areCardsNotEqual == false);
    }
    SECTION("If two card objects do not have the same color, type and number, they are not equal") {
        // Arrange
        Card card(Card::COLOR::blue, Card::SPECIAL_CARD::not_special, 3);
        Card cardDifferentNumber(Card::COLOR::blue, Card::SPECIAL_CARD::not_special, 7);
        Card cardDifferentType(Card::COLOR::blue, Card::SPECIAL_CARD::draw_two);
        Card cardWild(Card::COLOR::black, Card::SPECIAL_CARD::wild);

        // Act
        bool differentNumber = (card != cardDifferentNumber);
        bool differentType = (card != cardDifferentType);
        bool wild = (card != cardWild);
        bool specialCards = (cardWild != cardDifferentType);

        // Assert
        REQUIRE(differentNumber == true);
        REQUIRE(differentType == true);
        REQUIRE(wild == true);
        REQUIRE(specialCards == true);
    }
}

TEST_CASE("New Card object is made by assigning another Card object so they are equal", "[card][operator =]") {
    // Arrange
    Card cardRedReverse(Card::COLOR::red, Card::SPECIAL_CARD::reverse);
    Card cardBlue5(Card::COLOR::blue, Card::SPECIAL_CARD::not_special, 5);
    Card wildCard(Card::COLOR::black, Card::SPECIAL_CARD::wild);

    // Act
    Card cardRedReverseCopy = cardRedReverse;
    Card cardBlue5Copy = cardBlue5;
    Card wildCardCopy = wildCard;

    bool redReverse = (cardRedReverse == cardRedReverseCopy);
    bool blue5 = (cardBlue5 == cardBlue5Copy);
    bool wild = (wildCard == wildCardCopy);

    // Assert
    REQUIRE(redReverse == true);
    REQUIRE(blue5 == true);
    REQUIRE(wild == true);
}

TEST_CASE("Check if a card can be played on top of another card", "[card][canBePlayed]") {
    SECTION("If the number of the card is matching with the top card return true") {
        // Arrange
        Card card1(Card::COLOR::blue, Card::SPECIAL_CARD::not_special, 5);
        Card card2(Card::COLOR::red, Card::SPECIAL_CARD::not_special, 5);

        // Act
        bool playCard = card1.canBePlayed(card2);

        // Assert
        REQUIRE(playCard == true);
    }
    SECTION("If the color of the card is matching with the top card return true") {
        // Arrange
        Card card1(Card::COLOR::red, Card::SPECIAL_CARD::not_special, 5);
        Card card2(Card::COLOR::red, Card::SPECIAL_CARD::not_special, 7);

        // Act
        bool playCard = card1.canBePlayed(card2);

        // Assert
        REQUIRE(playCard == true);
    }
    SECTION("If the type of the card is matching with the top card return true") {
        // Arrange
        Card card1(Card::COLOR::red, Card::SPECIAL_CARD::skip);
        Card card2(Card::COLOR::green, Card::SPECIAL_CARD::skip);

        // Act
        bool playCard = card1.canBePlayed(card2);

        // Assert
        REQUIRE(playCard == true);
    }
    SECTION("Wild and wild draw four card can be played on any card meaning the method returns true") {
        // Arrange
        Card wildCard(Card::COLOR::black, Card::SPECIAL_CARD::wild);
        Card wildCard2(Card::COLOR::black, Card::SPECIAL_CARD::wild);
        Card wildCardDrawFour(Card::COLOR::black, Card::SPECIAL_CARD::wild_draw_four);
        Card wildCardDrawFour2(Card::COLOR::black, Card::SPECIAL_CARD::wild_draw_four);
        Card cardBlueDrawTwo(Card::COLOR::blue, Card::SPECIAL_CARD::draw_two);
        Card cardYellowReverse(Card::COLOR::yellow, Card::SPECIAL_CARD::reverse);
        Card cardGreenSkip(Card::COLOR::green, Card::SPECIAL_CARD::skip);
        Card cardRed7(Card::COLOR::red, Card::SPECIAL_CARD::not_special, 7);

        // Act
        bool twoWilds = wildCard.canBePlayed(wildCard2);
        bool twoWildDrawFours = wildCardDrawFour.canBePlayed(wildCardDrawFour2);
        bool wildAndWildDrawFour = wildCard.canBePlayed(wildCardDrawFour);
        bool wildAndDrawTwo = wildCard.canBePlayed(cardBlueDrawTwo);
        bool wildDrawFourAndDrawTwo = wildCardDrawFour.canBePlayed(cardBlueDrawTwo);
        bool wildAndReverse = wildCard.canBePlayed(cardYellowReverse);
        bool wildDrawFourAndReverse = wildCardDrawFour.canBePlayed(cardYellowReverse);
        bool wildAndSkip = wildCard.canBePlayed(cardGreenSkip);
        bool wildDrawFourAndSkip = wildCardDrawFour.canBePlayed(cardGreenSkip);
        bool wildAndRed = wildCard.canBePlayed(cardRed7);
        bool wildDrawFourAndRed = wildCardDrawFour.canBePlayed(cardRed7);

        // Assert
        REQUIRE(twoWilds == true);
        REQUIRE(twoWildDrawFours == true);
        REQUIRE(wildAndWildDrawFour == true);
        REQUIRE(wildAndDrawTwo == true);
        REQUIRE(wildAndRed == true);
        REQUIRE(wildAndReverse == true);
        REQUIRE(wildAndSkip == true);
        REQUIRE(wildDrawFourAndDrawTwo == true);
        REQUIRE(wildDrawFourAndRed == true);
        REQUIRE(wildDrawFourAndReverse == true);
        REQUIRE(wildDrawFourAndSkip == true);
    }
    SECTION("Cannot play cards with different colors and numbers") {
        // Arrange
        Card card1(Card::COLOR::yellow, Card::SPECIAL_CARD::not_special, 3);
        Card card2(Card::COLOR::blue, Card::SPECIAL_CARD::not_special, 7);

        // Act
        bool playCard = card1.canBePlayed(card2);

        // Assert
        REQUIRE(playCard == false);
    }
    SECTION("Cannot play action cards other than wild card if they don't match color and type") {
        // Arrange
        Card skip(Card::COLOR::green, Card::SPECIAL_CARD::skip);
        Card reverse(Card::COLOR::yellow, Card::SPECIAL_CARD::reverse);

        // Act
        bool playCard = skip.canBePlayed(reverse);

        // Assert
        REQUIRE(playCard == false);
    }
}
