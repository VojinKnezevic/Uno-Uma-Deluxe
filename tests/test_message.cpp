#define CATCH_CONFIG_MAIN
#include <catch2/catch_all.hpp>

#include "../src/common/message.h"
#include "../src/common/messagetype.h"

TEST_CASE("Message serialize/deserialize round-trip", "[message][serialization]") {
    // Arrange
    Message original(MessageType::ChatMessage, "Hello");

    // Act
    QByteArray serialized = original.serialize();
    // deserialize() expects data WITHOUT the size header (first sizeof(quint32) bytes)
    QByteArray withoutHeader = serialized.mid(sizeof(quint32));
    Message deserialized = Message::deserialize(withoutHeader);

    // Assert
    REQUIRE(deserialized.type() == MessageType::ChatMessage);
    REQUIRE(deserialized.payload() == QByteArray("Hello"));
}

TEST_CASE("Message isComplete with complete/incomplete buffer", "[message][isComplete]") {
    Message msg(MessageType::Join, "test");
    QByteArray serialized = msg.serialize();

    SECTION("Complete buffer returns true") {
        REQUIRE(Message::isComplete(serialized) == true);
    }

    SECTION("Truncated buffer returns false") {
        QByteArray truncated = serialized.left(serialized.size() - 1);
        REQUIRE(Message::isComplete(truncated) == false);
    }

    SECTION("Empty buffer returns false") {
        REQUIRE(Message::isComplete(QByteArray()) == false);
    }
}

TEST_CASE("Message messageSize returns correct size", "[message][messageSize]") {
    // Arrange
    QByteArray payload = "Hello";
    Message msg(MessageType::ChatMessage, payload);
    QByteArray serialized = msg.serialize();

    // Act
    quint32 size = Message::messageSize(serialized);

    // Assert - messageSize should be sizeof(quint8) for type + payload length
    REQUIRE(size == sizeof(quint8) + payload.size());
}
