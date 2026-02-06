#define CATCH_CONFIG_MAIN
#include <catch2/catch_all.hpp>

#include <QCoreApplication>
#include <QTcpSocket>
#include <QSignalSpy>
#include <QTest>
#include "../src/server/gameserver.h"
#include "../src/common/chatmessage.h"
#include "../src/common/message.h"
#include "../src/common/lobbystate.h"

TEST_CASE("GameServer starts on specified port", "[gameserver][start]") {
    // Arrange
    int argc = 0;
    char* argv[] = {nullptr};
    QCoreApplication app(argc, argv);
    GameServer server;
    QSignalSpy startedSpy(&server, &GameServer::serverStarted);
    quint16 testPort = 7778;

    // Act
    bool started = server.start(testPort);

    // Assert
    REQUIRE(started == true);
    REQUIRE(server.isRunning() == true);
    REQUIRE(server.port() == testPort);
    REQUIRE(startedSpy.count() == 1);
    REQUIRE(startedSpy.takeFirst().at(0).toUInt() == testPort);

    server.stop();
}

TEST_CASE("GameServer tracks connected clients", "[gameserver][clients]") {
    // Arrange
    int argc = 0;
    char* argv[] = {nullptr};
    QCoreApplication app(argc, argv);
    GameServer server;
    REQUIRE(server.start(0));
    quint16 port = server.port();

    QSignalSpy playerJoinedSpy(&server, &GameServer::playerJoined);
    QTcpSocket client;

    // Act
    client.connectToHost("127.0.0.1", port);
    REQUIRE(client.waitForConnected(1000));
    QTest::qWait(100);

    // Assert
    REQUIRE(playerJoinedSpy.count() == 1);
    QString joinedPlayer = playerJoinedSpy.takeFirst().at(0).toString();
    REQUIRE(!joinedPlayer.isEmpty());

    client.disconnectFromHost();
    server.stop();
}

TEST_CASE("GameServer broadcasts messages to all clients", "[gameserver][broadcast]") {
    // Arrange
    int argc = 0;
    char* argv[] = {nullptr};
    QCoreApplication app(argc, argv);
    GameServer server;
    REQUIRE(server.start(0));
    quint16 port = server.port();

    QTcpSocket client1;
    QTcpSocket client2;
    QTcpSocket client3;

    client1.connectToHost("127.0.0.1", port);
    client2.connectToHost("127.0.0.1", port);
    client3.connectToHost("127.0.0.1", port);

    REQUIRE(client1.waitForConnected(1000));
    REQUIRE(client2.waitForConnected(1000));
    REQUIRE(client3.waitForConnected(1000));
    QTest::qWait(200);

    // Act - server broadcasts LobbyStateUpdate when last client connects
    // Read all available data (may include multiple broadcasts)
    QByteArray data1 = client1.readAll();
    QByteArray data2 = client2.readAll();
    QByteArray data3 = client3.readAll();

    // Assert - all clients received broadcast data
    REQUIRE(!data1.isEmpty());
    REQUIRE(!data2.isEmpty());
    REQUIRE(!data3.isEmpty());

    // Verify data contains valid messages
    REQUIRE(Message::isComplete(data1));
    REQUIRE(Message::isComplete(data2));
    REQUIRE(Message::isComplete(data3));

    client1.disconnectFromHost();
    client2.disconnectFromHost();
    client3.disconnectFromHost();
    server.stop();
}

TEST_CASE("GameServer cleans up on client disconnect", "[gameserver][disconnect]") {
    // Arrange
    int argc = 0;
    char* argv[] = {nullptr};
    QCoreApplication app(argc, argv);
    GameServer server;
    REQUIRE(server.start(0));
    quint16 port = server.port();

    QSignalSpy playerJoinedSpy(&server, &GameServer::playerJoined);
    QSignalSpy playerLeftSpy(&server, &GameServer::playerLeft);

    QTcpSocket client;
    client.connectToHost("127.0.0.1", port);
    REQUIRE(client.waitForConnected(1000));
    QTest::qWait(100);

    REQUIRE(playerJoinedSpy.count() == 1);

    // Act
    client.disconnectFromHost();
    if (client.state() != QAbstractSocket::UnconnectedState) {
        client.waitForDisconnected(1000);
    }
    QTest::qWait(100);

    // Assert
    REQUIRE(playerLeftSpy.count() == 1);
    QString leftPlayer = playerLeftSpy.takeFirst().at(0).toString();
    REQUIRE(!leftPlayer.isEmpty());

    server.stop();
}

TEST_CASE("GameServer broadcasts lobby state updates", "[gameserver][lobbystate]") {
    // Arrange
    int argc = 0;
    char* argv[] = {nullptr};
    QCoreApplication app(argc, argv);
    GameServer server;
    REQUIRE(server.start(0));
    quint16 port = server.port();

    QSignalSpy playerJoinedSpy(&server, &GameServer::playerJoined);
    QTcpSocket client1;
    QTcpSocket client2;

    // Act - connect two clients
    client1.connectToHost("127.0.0.1", port);
    REQUIRE(client1.waitForConnected(1000));
    QTest::qWait(100);

    client2.connectToHost("127.0.0.1", port);
    REQUIRE(client2.waitForConnected(1000));
    QTest::qWait(200);

    // Assert - verify both clients joined
    REQUIRE(playerJoinedSpy.count() == 2);

    // Both clients should have received broadcasts
    QByteArray data1 = client1.readAll();
    QByteArray data2 = client2.readAll();

    REQUIRE(!data1.isEmpty());
    REQUIRE(!data2.isEmpty());

    // Verify at least one complete message
    REQUIRE(Message::isComplete(data1));
    REQUIRE(Message::isComplete(data2));

    client1.disconnectFromHost();
    client2.disconnectFromHost();
    server.stop();
}

TEST_CASE("ChatMessage serialization and deserialization", "[chatmessage]") {
    // Arrange
    QString sender = "Player1";
    QString text = "Hello World!";
    ChatMessage original(sender, text, 123456);

    // Act
    QByteArray serialized = original.serialize();
    ChatMessage deserialized = ChatMessage::deserialize(serialized);

    // Assert
    REQUIRE(deserialized.sender == sender);
    REQUIRE(deserialized.text == text);
    REQUIRE(deserialized.timestamp == 123456);
}
