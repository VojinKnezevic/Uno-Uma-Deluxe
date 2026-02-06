#define CATCH_CONFIG_MAIN
#include <catch2/catch_all.hpp>

#include "../src/common/lobbystate.h"

TEST_CASE("LobbyState serialize/deserialize with players", "[lobbystate][serialization]") {
    // Arrange
    LobbyState original;
    original.hostName = "Host";
    original.gameInProgress = true;
    original.players.append(PlayerInfo(1, "Alice", true, 2));
    original.players.append(PlayerInfo(2, "Bob", false, 5));

    // Act
    QByteArray serialized = original.serialize();
    LobbyState deserialized = LobbyState::deserialize(serialized);

    // Assert
    REQUIRE(deserialized.hostName == "Host");
    REQUIRE(deserialized.gameInProgress == true);
    REQUIRE(deserialized.players.size() == 2);

    REQUIRE(deserialized.players[0].id == 1);
    REQUIRE(deserialized.players[0].username == "Alice");
    REQUIRE(deserialized.players[0].ready == true);
    REQUIRE(deserialized.players[0].avatar == 2);

    REQUIRE(deserialized.players[1].id == 2);
    REQUIRE(deserialized.players[1].username == "Bob");
    REQUIRE(deserialized.players[1].ready == false);
    REQUIRE(deserialized.players[1].avatar == 5);
}

TEST_CASE("LobbyState serialize/deserialize empty lobby", "[lobbystate][serialization]") {
    // Arrange
    LobbyState original;
    original.hostName = "";
    original.gameInProgress = false;

    // Act
    QByteArray serialized = original.serialize();
    LobbyState deserialized = LobbyState::deserialize(serialized);

    // Assert
    REQUIRE(deserialized.hostName == "");
    REQUIRE(deserialized.gameInProgress == false);
    REQUIRE(deserialized.players.isEmpty());
}
