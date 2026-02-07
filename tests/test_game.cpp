#define CATCH_CONFIG_MAIN
#include <catch2/catch_all.hpp>

#include <game.h>

TEST_CASE("Game checks for existing player IDs", "[game][checkPlayerId]") {
    // Arrange
    GameServer server;
    Game game(&server, &server);

    // Act

    LobbyState lobbystate;
    lobbystate.players.append(PlayerInfo(1, "Pera"));
    lobbystate.players.append(PlayerInfo(2, "Dusan"));
    lobbystate.players.append(PlayerInfo(3, "Zarko"));
    lobbystate.players.append(PlayerInfo(4, "Veljko"));
    game.addPlayer(lobbystate);
    game.start();

    // Assert

    SECTION("Game finds existing player IDs") {
        for (int i = 1; i <= 4; i++)
            REQUIRE(game.checkPlayerId(i));
    }

    SECTION("Game does not find player ID who is not in the lobby") {
        REQUIRE(!game.checkPlayerId(0));
        REQUIRE(!game.checkPlayerId(5));
    }
}

TEST_CASE("Game cycles through players in correct order", "[game][getNextPlayerId]") {
    // Arrange
    GameServer server;
    Game game(&server, &server);

    LobbyState lobbystate;
    lobbystate.players.append(PlayerInfo(1, "Pera"));
    lobbystate.players.append(PlayerInfo(2, "Dusan"));
    lobbystate.players.append(PlayerInfo(3, "Zarko"));
    lobbystate.players.append(PlayerInfo(4, "Veljko"));
    game.addPlayer(lobbystate);
    game.start();

    // Act
    QVector<quint8> ids;

    for (int i = 0; i < 4; i++){
        ids.append(game.getNextPlayerId());
        game.nextPlayer();
    }

    game.reversePlayerTurnOrder();
    QVector<quint8> ids_reverse;

    for (int i = 0; i < 4; i++){
        ids_reverse.append(game.getNextPlayerId());
        game.nextPlayer();
    }

    // Assert
    SECTION("Game cycles counter clockwise through players") {
        REQUIRE(ids[0] == 4);
        REQUIRE(ids[1] == 3);
        REQUIRE(ids[2] == 2);
        REQUIRE(ids[3] == 1);
    }

    SECTION("Game cycles clockwise through players") {
        REQUIRE(ids_reverse[0] == 2);
        REQUIRE(ids_reverse[1] == 3);
        REQUIRE(ids_reverse[2] == 4);
        REQUIRE(ids_reverse[3] == 1);
    }
}

TEST_CASE("Game special card effects work", "[game][specialCardEffects]") {
    // Arrange
    GameServer server;
    Game game(&server, &server);

    LobbyState lobbystate;
    lobbystate.players.append(PlayerInfo(1, "Pera"));
    lobbystate.players.append(PlayerInfo(2, "Dusan"));
    lobbystate.players.append(PlayerInfo(3, "Zarko"));
    lobbystate.players.append(PlayerInfo(4, "Veljko"));
    game.addPlayer(lobbystate);
    game.start();

    Card not_special(Card::COLOR::black, Card::SPECIAL_CARD::not_special);
    Card reverse(Card::COLOR::black, Card::SPECIAL_CARD::reverse);
    Card skip(Card::COLOR::black, Card::SPECIAL_CARD::skip);


    // Act
    quint8 next_normal = game.getNextPlayerId();

    game.specialCardEffects(not_special);
    quint8 next_not_special = game.getNextPlayerId();

    game.specialCardEffects(reverse);
    quint8 next_reverse = game.getNextPlayerId();

    game.specialCardEffects(skip);
    quint8 next_skip = game.getNextPlayerId();

    // Assert
    SECTION("Next player before any cards are played") {
        REQUIRE(next_normal == 4);
    }
    SECTION("Next player after a regular card is played") {
        REQUIRE(next_not_special == 4);
    }
    SECTION("Next player after a reverse card is played") {
        REQUIRE(next_reverse == 2);
    }
    SECTION("Next player after a skip card is played") {
        REQUIRE(next_skip == 3);
    }
}

TEST_CASE("Game removePlayer removes player", "[game][removePlayer]") {
    // Arrange
    GameServer server;
    Game game(&server, &server);

    LobbyState lobbystate;
    lobbystate.players.append(PlayerInfo(1, "Pera"));
    lobbystate.players.append(PlayerInfo(2, "Dusan"));
    lobbystate.players.append(PlayerInfo(3, "Zarko"));
    lobbystate.players.append(PlayerInfo(4, "Veljko"));
    game.addPlayer(lobbystate);
    game.start();

    // Act
    bool existedBefore = game.checkPlayerId(2);
    game.removePlayer(2);

    // Assert
    REQUIRE(existedBefore);
    REQUIRE(!game.checkPlayerId(2));
}

TEST_CASE("Game removePlayer return value is correct", "[game][removePlayer-return]") {
    // Arrange
    GameServer server;
    Game game(&server, &server);

    LobbyState lobbystate;
    lobbystate.players.append(PlayerInfo(1, "Pera"));
    lobbystate.players.append(PlayerInfo(2, "Dusan"));
    lobbystate.players.append(PlayerInfo(3, "Zarko"));
    game.addPlayer(lobbystate);
    game.start();

    // Act
    bool returnWhen2Left = game.removePlayer(3);
    bool returnWhen1Left = game.removePlayer(2);

    // Assert
    REQUIRE(!returnWhen2Left);
    REQUIRE(returnWhen1Left);
}
