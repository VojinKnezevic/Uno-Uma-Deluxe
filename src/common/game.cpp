#include <game.h>
#include <gamestate.h>

Game::Game(QObject* parent, GameServer* server)
    : QObject(parent),  m_server(server), m_currentPlayerId(0), m_deck(Deck()),
      m_pile(Pile()), m_playerTurnOrderClockwise(false), m_gameDone(false)
{
    initializeDeck();
    // TO-DO? Maybe need to broadcast to server deck initialization here?
}

Game::~Game() {}


void Game::start() {
    if (m_server) {
        m_server->broadcastGameStarted();
    }

    deal();
    Card topCard = m_deck.takeTopCard();
    while (topCard.type() != Card::SPECIAL_CARD::not_special) {
        m_deck.addCard(topCard);
        m_deck.shuffle();
        topCard = m_deck.takeTopCard();
    }
    m_pile.addCard(topCard);
    broadcastGameState();
}

// TO-DO: Broadcast all cards have been dealt to players
void Game::deal() {
    for (int i = 0; i < 7; i++) {
        for (quint8 index = 0; index < m_players.size(); index++) {
            drawCard(index, 1);
        }
    }
}

void Game::addPlayer(const LobbyState& lobbyState) {
    m_players.clear();
    for (const PlayerInfo& playerInfo : lobbyState.players) {
        Player player(playerInfo.id, playerInfo.username, playerInfo.ready);
        m_players.append(player);
    }
}

void Game::broadcastGameState() {
    if (!m_server) {
        return;
    }

    GameState state;
    state.topCard = m_pile.topCard();
    state.topColor = m_pile.topColor();
    state.currentPlayerId = m_currentPlayerId;
    state.gameOver = m_gameDone;
    state.winnerId = 0;

    for (const Player& player : m_players) {
        PlayerGameInfo playerInfo;
        playerInfo.id = player.getPlayerId();
        playerInfo.username = player.getUsername();
        playerInfo.numCards = player.getNumOfCards();
        playerInfo.hand = player.getPlayerHand();
        state.players.append(playerInfo);
    }

    m_server->broadcastPersonalizedGameState(state);
}

void Game::specialCardEffects(Card &card) {
    if (card.type() == Card::SPECIAL_CARD::reverse) { reversePlayerTurnOrder(); }
    if (card.type() == Card::SPECIAL_CARD::draw_two) {
        quint8 nextId = getNextPlayerId();
        drawCard(nextId, 2);
    }
    if (card.type() == Card::SPECIAL_CARD::wild_draw_four) {
        quint8 nextId = getNextPlayerId();
        // TO-DO: Ask player what color does the card represent now
        drawCard(nextId, 4);
    }
    if (card.type() == Card::SPECIAL_CARD::skip) { skipPlayer(); }
    // TO-DO: Wild card effect - ask player which color does the card represent now
}

// TO-DO: Broadcast end of turn
void Game::endTurn() { nextPlayer(); }

quint8 Game::getCurrentPlayerId() { return m_currentPlayerId; }

quint8 Game::getNextPlayerId() {
    quint8 nextPlayerId = m_currentPlayerId;
    quint8 turnLeftRight = m_playerTurnOrderClockwise ? 1 : -1;
    quint8 playerCount = m_players.size();
    return (nextPlayerId + turnLeftRight + playerCount) % playerCount;
}

// TO-DO: Broadcast reversed player order to server
void Game::reversePlayerTurnOrder() { m_playerTurnOrderClockwise = !m_playerTurnOrderClockwise; }

void Game::nextPlayer() { m_currentPlayerId = getNextPlayerId(); }

// TO-DO: Broadcast player skipping next turn
void Game::skipPlayer() { nextPlayer(); }

bool Game::checkPlayerId(quint8 playerId) {
    bool playerIdExists = false;
    for (auto& player: m_players) {
        if (player.getPlayerId() == playerId) { playerIdExists = true; }
    }

    return playerIdExists;
}

void Game::playerUno() {
    for (auto& player: m_players) {
        if (!player.unoPressed() && player.getNumOfCards() == 1) { drawCard(player.getPlayerId(), 2); }
    }
}

void Game::callUno(quint8 playerId) {
    for (auto& player : m_players) {
        if (player.getPlayerId() == playerId) {
            player.setUnoPressed(true);
            break;
        }
    }
}

// TO-DO: Broadcast card has been played and deal with errors that may occur
void Game::playCard(quint8 playerId, unsigned cardIndex, const QString& chosenColor) {
    if (!checkPlayerId(playerId)) { return; }

    Player player = m_players[playerId];
    if (cardIndex < 0 || cardIndex > player.getNumOfCards()) { return; }

    Card potentialPlayCard = player.getCard(cardIndex);
    Card topPileCard = m_pile.topCard();
    if (potentialPlayCard.canBePlayed(topPileCard)) {
        Card playedCard = player.throwCard(cardIndex);
        // TO-DO: Update visual of hand (maybe not here)
        m_pile.addCard(playedCard);
        QString topColor = chosenColor.isEmpty() ? playedCard.colorEnumToString() : chosenColor;
        m_pile.setTopColor(topColor);

        if (player.getNumOfCards() == 0) {
            m_gameDone = true;
            if (m_server) {
                m_server->broadcastGameEnded(playerId);
            }
            return;
        }

        specialCardEffects(playedCard);
        endTurn();
    }
}

// TO-DO: Broadcast player drew card(s)
void Game::drawCard(quint8 playerId, unsigned numOfCards) {
    if (!checkPlayerId(playerId)) { return; }

    if (m_deck.isEmpty()) { refillDeck(); }

    Player player = m_players[playerId];

    for (; numOfCards > 0; numOfCards--) {
        Card topCard = m_deck.takeTopCard();
        player.takeCard(topCard);
        broadcastGameState();
    }
}

void Game::refillDeck() {
    Card topCard = m_pile.takeTopCard();
    while (!m_pile.isEmpty()) {
        Card pileCard = m_pile.takeTopCard();
        m_deck.addCard(pileCard);
    }
    m_pile.addCard(topCard);
    m_deck.shuffle();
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
