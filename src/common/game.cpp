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

void Game::drawCard(quint8 playerId, unsigned numOfCards) {
    if (!m_players.contains(playerId)) { return; }

    if (m_deck.isEmpty()) { refillDeck(); }

    Player player = m_players[playerId];
    Card topCard = m_deck.takeTopCard();
    player.takeCard(topCard);
    broadcastGameState();
}

void Game::initializeDeck() {
    for (int i = 0; i < 4; i++) {
        Card wildCard(Card::COLOR::black, Card::SPECIAL_CARD::wild);
        Card wildDrawFourCard(Card::COLOR::black, Card::SPECIAL_CARD::wild_draw_four);
        m_deck.addCard(wildCard);
        m_deck.addCard(wildDrawFourCard);
    }

    for (int i = 0; i < 10; i++) {
        Card blueCard(Card::COLOR::blue, Card::SPECIAL_CARD::not_special, i);
        m_deck.addCard(blueCard);
        if (i != 0) { m_deck.addCard(blueCard); }
    }

    for (int i = 0; i < 10; i++) {
        Card greenCard(Card::COLOR::green, Card::SPECIAL_CARD::not_special, i);
        m_deck.addCard(greenCard);
        if (i != 0) { m_deck.addCard(greenCard); }
    }

    for (int i = 0; i < 10; i++) {
        Card redCard(Card::COLOR::red, Card::SPECIAL_CARD::not_special, i);
        m_deck.addCard(redCard);
        if (i != 0) { m_deck.addCard(redCard); }
    }

    for (int i = 0; i < 10; i++) {
        Card yellowCard(Card::COLOR::yellow, Card::SPECIAL_CARD::not_special, i);
        m_deck.addCard(yellowCard);
        if (i != 0) { m_deck.addCard(yellowCard); }
    }

    for (int i = 0; i < 4; i++) {
        Card reverseCard(static_cast<Card::COLOR>(i), Card::SPECIAL_CARD::reverse);
        Card skipCard(static_cast<Card::COLOR>(i), Card::SPECIAL_CARD::skip);
        Card drawTwoCard(static_cast<Card::COLOR>(i), Card::SPECIAL_CARD::draw_two);

        for (int j = 0; j < 2; j++) {
            m_deck.addCard(reverseCard);
            m_deck.addCard(skipCard);
            m_deck.addCard(drawTwoCard);
        }
    }

    m_deck.shuffle();
}
