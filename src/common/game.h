#ifndef GAME_H
#define GAME_H

#include <QObject>
#include <gameserver.h>
#include <player.h>
#include <deck.h>
#include <pile.h>
#include <lobbystate.h>

class Game: public QObject
{
    Q_OBJECT
public:
    Game(QObject* parent, GameServer* server);
    ~Game();

    void start();
    void deal();
    void endTurn();
    quint8 getNextPlayerId();
    void specialCardEffects(Card &card);
    void addPlayer(const LobbyState& lobbyState);
    void nextPlayer();
    void skipPlayer();
    void reversePlayerTurnOrder();
    quint8 getCurrentPlayerId();
    bool checkPlayerId(quint8 playerId);
    void playerUno();
    void callUno(quint8 playerId);
    void playCard(quint8 playerId, unsigned cardIndex);
    void selectColor(quint8 playerId, const QString& color);
    void drawCard(quint8 playerId, unsigned numOfCards);
    bool removePlayer(quint8 playerId);
    void broadcastGameState();
    const Player& getPlayer(quint8 playerId);

private:
    void initializeDeck();
    void refillDeck();

    static constexpr qint64 UNO_TIMEOUT_MS = 11000;

    GameServer* m_server;
    QVector<Player> m_players;
    quint8 m_currentPlayerId;
    Deck m_deck;
    Pile m_pile;
    bool m_playerTurnOrderClockwise;
    bool m_gameDone;
    bool m_waitingOnColor = false;
};

#endif // GAME_H
