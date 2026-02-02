#include <game.h>

Game::Game(QObject* parent, GameServer* server)
    : QObject(parent),  m_server(server), m_currentPlayerId(0), m_deck(Deck()),
      m_pile(Pile()), m_playerTurnOrder(false), m_gameDone(false)
{
    initializeDeck();
}

Game::~Game() {}

void Game::start() {
    deal();
    Card topCard = m_deck.takeTopCard();
    m_pile.addCard(topCard);
    broadcastGameState();
}

void Game::deal() {
    for (int i = 0; i < 7; i++) {
        for (quint8 index = 0; index < m_players.size(); index++) {
            drawCard(index, 1);
        }
    }
}
