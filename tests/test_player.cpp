#define CATCH_CONFIG_MAIN
#include <catch2/catch_all.hpp>

#include<player.h>

TEST_CASE("Player::getNumOfCards()", "[method] [getter]")
{
    SECTION("Number of cards getter should return the size of the hand")
    {
        // Arrange
        QString username = "testUser";
        Player player(1,username,true);
        Card card(Card::COLOR::red, Card::SPECIAL_CARD::not_special, 5);
        player.takeCard(card);

               // Act
        qsizetype result = player.getNumOfCards();

               // Assert
        REQUIRE(result == 1);
    }
}
TEST_CASE("Player::takeCard()", "[method]")
{
    SECTION("If card is added to player's hand, number of cards in hand should be increased by one")
    {
        // Arrange
        QString username = "testUser";
        Player player(1,username,true);
        Card card(Card::COLOR::red, Card::SPECIAL_CARD::not_special, 5);
        qsizetype initialSize = player.getNumOfCards();

               // Act
        player.takeCard(card);
        qsizetype finalSize = player.getNumOfCards();

               // Assert
        REQUIRE(finalSize == initialSize + 1);
    }
}
TEST_CASE("Player::throwCard()","[method]")
{
    SECTION("If card is thrown from a players hand, number of cards in hand should be decreased by one")
    {
        // Arrange
        QString username = "testUser";
        Player player(1,username,true);
        Card card(Card::COLOR::red, Card::SPECIAL_CARD::not_special, 5);
        Card card2(Card::COLOR::blue, Card::SPECIAL_CARD::not_special, 7);
        player.takeCard(card);
        player.takeCard(card2);
        qsizetype initialSize = player.getNumOfCards();

               // Act
        player.throwCard(1);
        qsizetype finalSize = player.getNumOfCards();

               // Assert
        REQUIRE(finalSize == initialSize - 1);

    }
}
