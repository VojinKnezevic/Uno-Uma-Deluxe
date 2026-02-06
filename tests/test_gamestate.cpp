#define CATCH_CONFIG_MAIN
#include <catch2/catch_all.hpp>

#include "../src/common/gamestate.h"
#include "../src/common/card.h"

TEST_CASE("GameState serialize/deserialize with players and cards", "[gamestate][serialization]") {
    // Arrange
    GameState original;
    original.topCard = Card(Card::red, Card::not_special, 7);
    original.topColor = "red";
    original.currentPlayerId = 1;
    original.gameOver = false;
    original.winnerId = 0;

    PlayerGameInfo player1;
    player1.id = 1;
    player1.username = "Alice";
    player1.numCards = 3;
    player1.hand.append(Card(Card::blue, Card::not_special, 5));
    player1.hand.append(Card(Card::red, Card::skip, -1));
    player1.hand.append(Card(Card::black, Card::wild, -1));

    PlayerGameInfo player2;
    player2.id = 2;
    player2.username = "Bob";
    player2.numCards = 2;
    player2.hand.append(Card(Card::green, Card::not_special, 3));
    player2.hand.append(Card(Card::yellow, Card::draw_two, -1));

    original.players.append(player1);
    original.players.append(player2);

    // Act
    QByteArray serialized = original.serialize();
    GameState deserialized = GameState::deserialize(serialized);

    // Assert
    REQUIRE(deserialized.topCard == Card(Card::red, Card::not_special, 7));
    REQUIRE(deserialized.topColor == "red");
    REQUIRE(deserialized.currentPlayerId == 1);
    REQUIRE(deserialized.gameOver == false);
    REQUIRE(deserialized.winnerId == 0);

    REQUIRE(deserialized.players.size() == 2);

    REQUIRE(deserialized.players[0].id == 1);
    REQUIRE(deserialized.players[0].username == "Alice");
    REQUIRE(deserialized.players[0].numCards == 3);
    REQUIRE(deserialized.players[0].hand.size() == 3);
    REQUIRE(deserialized.players[0].hand[0] == Card(Card::blue, Card::not_special, 5));
    REQUIRE(deserialized.players[0].hand[1] == Card(Card::red, Card::skip, -1));
    REQUIRE(deserialized.players[0].hand[2] == Card(Card::black, Card::wild, -1));

    REQUIRE(deserialized.players[1].id == 2);
    REQUIRE(deserialized.players[1].username == "Bob");
    REQUIRE(deserialized.players[1].numCards == 2);
    REQUIRE(deserialized.players[1].hand.size() == 2);
    REQUIRE(deserialized.players[1].hand[0] == Card(Card::green, Card::not_special, 3));
    REQUIRE(deserialized.players[1].hand[1] == Card(Card::yellow, Card::draw_two, -1));
}

TEST_CASE("GameState serialize/deserialize game over state", "[gamestate][serialization]") {
    // Arrange
    GameState original;
    original.topCard = Card(Card::yellow, Card::not_special, 2);
    original.topColor = "yellow";
    original.currentPlayerId = 0;
    original.gameOver = true;
    original.winnerId = 2;

    PlayerGameInfo player1;
    player1.id = 1;
    player1.username = "Alice";
    player1.numCards = 0;

    PlayerGameInfo player2;
    player2.id = 2;
    player2.username = "Bob";
    player2.numCards = 0;

    original.players.append(player1);
    original.players.append(player2);

    // Act
    QByteArray serialized = original.serialize();
    GameState deserialized = GameState::deserialize(serialized);

    // Assert
    REQUIRE(deserialized.gameOver == true);
    REQUIRE(deserialized.winnerId == 2);
    REQUIRE(deserialized.players.size() == 2);
    REQUIRE(deserialized.players[0].hand.isEmpty());
    REQUIRE(deserialized.players[1].hand.isEmpty());
}
