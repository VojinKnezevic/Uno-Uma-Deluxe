#define CATCH_CONFIG_MAIN
#include <catch2/catch_all.hpp>

#include <QCoreApplication>
#include <QTcpServer>
#include <QSignalSpy>
#include <QTest>
#include "../src/client/gameclient.h"
#include "../src/common/chatmessage.h"
#include "../src/common/message.h"

TEST_CASE("GameClient connection to server", "[gameclient][connection]") {
    // Arrange
    int argc = 0;
    char* argv[] = {nullptr};
    QCoreApplication app(argc, argv);

    QTcpServer server;
    REQUIRE(server.listen(QHostAddress::LocalHost, 0));
    quint16 port = server.serverPort();

    GameClient client;
    QSignalSpy connectedSpy(&client, &GameClient::connected);

    // Act
    client.connectToServer("127.0.0.1", port);
    QTest::qWait(100);

    // Assert
    REQUIRE(connectedSpy.count() >= 1);
    REQUIRE(client.isConnected() == true);
    REQUIRE(client.host() == "127.0.0.1");
    REQUIRE(client.port() == port);
}

TEST_CASE("GameClient disconnect clears connection state", "[gameclient][disconnect]") {
    // Arrange
    int argc = 0;
    char* argv[] = {nullptr};
    QCoreApplication app(argc, argv);

    QTcpServer server;
    REQUIRE(server.listen(QHostAddress::LocalHost, 0));
    quint16 port = server.serverPort();

    GameClient client;
    client.connectToServer("127.0.0.1", port);
    QTest::qWait(100);
    REQUIRE(client.isConnected() == true);

    QSignalSpy disconnectedSpy(&client, &GameClient::disconnected);

    // Act
    client.disconnectFromServer();
    QTest::qWait(100);

    // Assert
    REQUIRE(disconnectedSpy.count() >= 1);
    REQUIRE(client.isConnected() == false);
}

TEST_CASE("GameClient send message when not connected", "[gameclient][send]") {
    // Arrange
    int argc = 0;
    char* argv[] = {nullptr};
    QCoreApplication app(argc, argv);

    GameClient client;
    REQUIRE(client.isConnected() == false);

    Message message(MessageType::Join, QByteArray("test"));

    // Act - should not crash
    client.sendMessage(message);

    // Assert - no crash means success
    REQUIRE(client.isConnected() == false);
}

TEST_CASE("GameClient receives complete message", "[gameclient][receive]") {
    // Arrange
    int argc = 0;
    char* argv[] = {nullptr};
    QCoreApplication app(argc, argv);

    QTcpServer server;
    REQUIRE(server.listen(QHostAddress::LocalHost, 0));
    quint16 port = server.serverPort();

    GameClient client;
    QSignalSpy messageSpy(&client, &GameClient::messageReceived);

    client.connectToServer("127.0.0.1", port);
    QTest::qWait(100);

    QTcpSocket* serverSocket = server.nextPendingConnection();
    REQUIRE(serverSocket != nullptr);

    Message testMessage(MessageType::ChatMessage, QByteArray("Hello"));
    QByteArray data = testMessage.serialize();

    // Act
    serverSocket->write(data);
    serverSocket->flush();
    QTest::qWait(100);

    // Assert
    REQUIRE(messageSpy.count() == 1);
    QList<QVariant> arguments = messageSpy.takeFirst();
    Message received = qvariant_cast<Message>(arguments.at(0));
    REQUIRE(received.type() == MessageType::ChatMessage);
    REQUIRE(received.payload() == QByteArray("Hello"));
}

TEST_CASE("GameClient buffers partial messages", "[gameclient][buffering]") {
    // Arrange
    int argc = 0;
    char* argv[] = {nullptr};
    QCoreApplication app(argc, argv);

    QTcpServer server;
    REQUIRE(server.listen(QHostAddress::LocalHost, 0));
    quint16 port = server.serverPort();

    GameClient client;
    QSignalSpy messageSpy(&client, &GameClient::messageReceived);

    client.connectToServer("127.0.0.1", port);
    QTest::qWait(100);

    QTcpSocket* serverSocket = server.nextPendingConnection();
    REQUIRE(serverSocket != nullptr);

    Message testMessage(MessageType::Join, QByteArray("TestUser"));
    QByteArray data = testMessage.serialize();

    int halfSize = data.size() / 2;
    QByteArray firstPart = data.left(halfSize);
    QByteArray secondPart = data.mid(halfSize);

    // Act - send in two parts
    serverSocket->write(firstPart);
    serverSocket->flush();
    QTest::qWait(50);
    REQUIRE(messageSpy.count() == 0);

    serverSocket->write(secondPart);
    serverSocket->flush();
    QTest::qWait(100);

    // Assert
    REQUIRE(messageSpy.count() == 1);
    QList<QVariant> arguments = messageSpy.takeFirst();
    Message received = qvariant_cast<Message>(arguments.at(0));
    REQUIRE(received.type() == MessageType::Join);
    REQUIRE(received.payload() == QByteArray("TestUser"));
}

TEST_CASE("GameClient receives chat messages", "[gameclient][chat]") {
    // Arrange
    int argc = 0;
    char* argv[] = {nullptr};
    QCoreApplication app(argc, argv);

    QTcpServer server;
    REQUIRE(server.listen(QHostAddress::LocalHost, 0));
    quint16 port = server.serverPort();

    GameClient client;
    client.connectToServer("127.0.0.1", port);
    QTest::qWait(100);

    REQUIRE(server.hasPendingConnections());
    QTcpSocket* serverSocket = server.nextPendingConnection();
    REQUIRE(serverSocket != nullptr);

    QSignalSpy chatSpy(&client, &GameClient::chatMessageReceived);

    // Act - server sends chat message
    ChatMessage chatMsg("TestUser", "Hello World");
    QByteArray payload = chatMsg.serialize();
    Message message(MessageType::ChatMessage, payload);
    QByteArray data = message.serialize();

    serverSocket->write(data);
    serverSocket->flush();
    QTest::qWait(200);

    // Assert
    REQUIRE(chatSpy.count() == 1);
    QList<QVariant> args = chatSpy.takeFirst();
    REQUIRE(args.at(0).toString() == "TestUser");
    REQUIRE(args.at(1).toString() == "Hello World");
}
