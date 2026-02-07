#define CATCH_CONFIG_MAIN
#include <catch2/catch_all.hpp>

#include<pile.h>

TEST_CASE("Pile::topCard()", "[method]")
{
    SECTION("Test that topCard() returns card on top of pile (Last card we discarded)") {
        //Arrange
        Pile* pile = new Pile();
        Card card(Card::COLOR::red, Card::SPECIAL_CARD::not_special, 2);

        //Act
        pile->addCard(card);

        //Assert
        REQUIRE(pile->topCard() == card);
    }
}
TEST_CASE("Pile::setTopColor()", "[method]")
{
    SECTION("Test that setTopColor() sets the correct color"){
        //Arrange
        Pile* pile = new Pile();
        Card card(Card::COLOR::black, Card::SPECIAL_CARD::wild);

        //Act
        pile->setTopColor("Blue");

        //Assert
        REQUIRE(pile->topColor()=="Blue");
    }
}

