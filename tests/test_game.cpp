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

    // Assert

    SECTION("Game finds existing player IDs") {
        game.addPlayer(lobbystate);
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
        REQUIRE(ids[0] == 1);
        REQUIRE(ids[1] == 4);
        REQUIRE(ids[2] == 3);
        REQUIRE(ids[3] == 2);
    }

    SECTION("Game cycles clockwise through players") {
        REQUIRE(ids_reverse[0] == 3);
        REQUIRE(ids_reverse[1] == 4);
        REQUIRE(ids_reverse[2] == 1);
        REQUIRE(ids_reverse[3] == 2);
    }
}
