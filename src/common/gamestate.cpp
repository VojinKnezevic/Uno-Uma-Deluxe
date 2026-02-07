#include <gamestate.h>
#include <QDataStream>
#include <QIODevice>

QByteArray GameState::serialize() const {
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_DefaultCompiledVersion);

    stream << static_cast<quint8>(topCard.color());
    stream << static_cast<quint8>(topCard.type());
    stream << static_cast<qint32>(topCard.numberValue());
    stream << topColor;
    stream << currentPlayerId;
    stream << gameOver;
    stream << winnerId;

    stream << static_cast<quint32>(players.size());
    for (const PlayerGameInfo& player : players) {
        stream << player.id;
        stream << player.username;
        stream << player.numCards;

        stream << static_cast<quint32>(player.hand.size());
        for (const Card& card : player.hand) {
            stream << static_cast<quint8>(card.color());
            stream << static_cast<quint8>(card.type());
            stream << static_cast<qint32>(card.numberValue());
        }
    }

    return data;
}

GameState GameState::deserialize(const QByteArray& data) {
    GameState state;
    QDataStream stream(data);
    stream.setVersion(QDataStream::Qt_DefaultCompiledVersion);

    quint8 color, type;
    qint32 number;

    stream >> color >> type >> number;
    state.topCard = Card(static_cast<Card::COLOR>(color),
                         static_cast<Card::SPECIAL_CARD>(type),
                         number);

    stream >> state.topColor;
    stream >> state.currentPlayerId;
    stream >> state.gameOver;
    stream >> state.winnerId;

    quint32 playerCount;
    stream >> playerCount;

    for (quint32 i = 0; i < playerCount; i++) {
        PlayerGameInfo player;
        stream >> player.id;
        stream >> player.username;
        stream >> player.numCards;

        quint32 handSize;
        stream >> handSize;

        for (quint32 j = 0; j < handSize; j++) {
            quint8 cardColor, cardType;
            qint32 cardNumber;
            stream >> cardColor >> cardType >> cardNumber;
            player.hand.append(Card(static_cast<Card::COLOR>(cardColor),
                                   static_cast<Card::SPECIAL_CARD>(cardType),
                                   cardNumber));
        }

        state.players.append(player);
    }

    return state;
}
