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
    m_pile.setTopColor(topCard.colorEnumToString());

    if (!m_players.isEmpty()) {
        m_currentPlayerId = m_players[0].getPlayerId();
    }

    broadcastGameState();
}

void Game::deal() {
    for (int i = 0; i < 7; i++) {
        for (auto& player : m_players) {
            drawCard(player.getPlayerId(), 1);
        }
    }
    broadcastGameState();
}

void Game::addPlayer(const LobbyState& lobbyState) {
    m_players.clear();
    for (const PlayerInfo& playerInfo : lobbyState.players) {
        Player player(playerInfo.id, playerInfo.username, playerInfo.ready);
        m_players.append(player);
    }
}

bool Game::removePlayer(quint8 playerId) {
    for (int i = 0; i < m_players.size(); ++i) {
        if (m_players[i].getPlayerId() == playerId) {
            if (m_currentPlayerId == playerId) {
                m_currentPlayerId = getNextPlayerId();
            }
            m_players.removeAt(i);

            if (m_players.size() == 1) {
                m_gameDone = true;
                if (m_server)
                    m_server->broadcastGameEnded(m_players[0].getPlayerId());
                return true;
            }
            broadcastGameState();
            return false;
        }
    }
    return false;
}

void Game::broadcastGameState() {
    if (!m_server) {
        return;
    }

    if (m_pile.isEmpty()) {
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

const Player &Game::getPlayer(quint8 playerId)
{
    for (const Player& player : m_players) {
        if (playerId == player.getPlayerId())
            return player;
    }
    throw std::invalid_argument("getPlayer::No player with id");
}

void Game::specialCardEffects(Card &card) {
    if (card.type() == Card::SPECIAL_CARD::reverse) {
        if (m_players.size() == 2) {
            skipPlayer();
        } else {
            reversePlayerTurnOrder();
        }
    }
    if (card.type() == Card::SPECIAL_CARD::draw_two) {
        quint8 nextId = getNextPlayerId();
        drawCard(nextId, 2);
    }
    if (card.type() == Card::SPECIAL_CARD::wild_draw_four) {
        quint8 nextId = getNextPlayerId();
        drawCard(nextId, 4);
    }
    // FIXME PRETTY SURE THIS DOES NOT WORK AS INTENDED:
    if (card.type() == Card::SPECIAL_CARD::skip) { skipPlayer(); }
}

void Game::endTurn() {
    nextPlayer();
    broadcastGameState();
}

quint8 Game::getCurrentPlayerId() { return m_currentPlayerId; }

quint8 Game::getNextPlayerId() {
    int currentIndex = -1;
    for (int i = 0; i < m_players.size(); ++i) {
        if (m_players[i].getPlayerId() == m_currentPlayerId) {
            currentIndex = i;
            break;
        }
    }
    if (currentIndex == -1)
        return m_players.isEmpty() ? 0 : m_players[0].getPlayerId();

    int step = m_playerTurnOrderClockwise ? 1 : -1;
    int nextIndex = (currentIndex + step + m_players.size()) % m_players.size();
    return m_players[nextIndex].getPlayerId();
}

void Game::reversePlayerTurnOrder() {
    m_playerTurnOrderClockwise = !m_playerTurnOrderClockwise;
    broadcastGameState();
}

void Game::nextPlayer() {
    m_waitingOnColor = false;
    m_currentPlayerId = getNextPlayerId();
}

void Game::skipPlayer() {
    nextPlayer();
    broadcastGameState();
}

bool Game::checkPlayerId(quint8 playerId) {
    bool playerIdExists = false;
    for (auto& player: m_players) {
        if (player.getPlayerId() == playerId) { playerIdExists = true; }
    }

    return playerIdExists;
}

void Game::playerUno() {
    for (auto& player : m_players) {
        if (player.getNumOfCards() == 1
            && !player.unoPressed()
            && player.oneCardTimer().isValid()
            && player.oneCardTimer().elapsed() <= UNO_TIMEOUT_MS) {
            if (m_server) {
                m_server->broadcastSystemChat(player.getUsername() + " nije rekao UNO! +2 karte");
            }
            drawCard(player.getPlayerId(), 2);
        }
    }
}

void Game::callUno(quint8 playerId) {
    for (auto& player : m_players) {
        if (player.getPlayerId() == playerId && player.getNumOfCards() == 1) {
            if (player.unoPressed()) {
                if (m_server) m_server->sendSystemChatTo(playerId, "Već si kliknuo UNO!");
                return;
            }
            if (!player.oneCardTimer().isValid() || player.oneCardTimer().elapsed() > UNO_TIMEOUT_MS) {
                if (m_server) m_server->sendSystemChatTo(playerId, "Vreme je isteklo!");
                return;
            }
            player.setUnoPressed(true);
            if (m_server) {
                m_server->broadcastSystemChat(player.getUsername() + " je rekao UNO!");
            }
            playerUno();
            return;
        }
    }

    for (const auto& player : m_players) {
        if (player.getNumOfCards() == 1) {
            if (player.unoPressed()) {
                if (m_server) m_server->sendSystemChatTo(playerId, player.getUsername() + " je već rekao UNO!");
            }
            playerUno();
            return;
        }
    }
    if (m_server) m_server->sendSystemChatTo(playerId, "Niko nema jednu kartu.");
    playerUno();
}

void Game::playCard(quint8 playerId, unsigned cardIndex) {
    if (m_gameDone) return;
    if (playerId != m_currentPlayerId) return;
    if (!checkPlayerId(playerId)) { return; }

    if (m_waitingOnColor) return;

    Player* player = nullptr;
    for (auto& p : m_players) {
        if (p.getPlayerId() == playerId) {
            player = &p;
            break;
        }
    }
    if (!player) return;

    if (cardIndex >= player->getNumOfCards()) { return; }

    Card potentialPlayCard = player->getCard(cardIndex);
    Card topPileCard = m_pile.topCard();

    // After wild card, only allow matching chosen color or another wild
    bool isPlayable;
    if (topPileCard.color() == Card::COLOR::black && !m_pile.topColor().isEmpty()) {
        QString effectiveColor = m_pile.topColor();
        Card::COLOR chosenColorEnum = Card::colorStringToEnum(effectiveColor);
        isPlayable = potentialPlayCard.type() == Card::SPECIAL_CARD::wild
                  || potentialPlayCard.type() == Card::SPECIAL_CARD::wild_draw_four
                  || potentialPlayCard.color() == chosenColorEnum;
    } else {
        isPlayable = potentialPlayCard.canBePlayed(topPileCard);
    }

    if (isPlayable) {
        Card playedCard = player->throwCard(cardIndex);
        m_pile.addCard(playedCard);
        QString topColor = playedCard.colorEnumToString();
        m_pile.setTopColor(topColor);

        if (player->getNumOfCards() == 0) {
            m_gameDone = true;
            if (m_server) {
                m_server->broadcastGameEnded(playerId);
            }
            return;
        }

        specialCardEffects(playedCard);
        if (topColor != "Black")
            endTurn();
        else {
            m_waitingOnColor = true;
            broadcastGameState();
        }
    }
}

void Game::selectColor(quint8 playerId, const QString &color)
{
    if (m_gameDone) return;
    if (playerId != m_currentPlayerId) return;
    if (!checkPlayerId(playerId)) { return; }

    Player* player = nullptr;
    for (auto& p : m_players) {
        if (p.getPlayerId() == playerId) {
            player = &p;
            break;
        }
    }
    if (!player) return;

    if (m_pile.topCard().colorEnumToString() != "Black") return;

    m_pile.setTopColor(color);
    endTurn();
}

void Game::drawCard(quint8 playerId, unsigned numOfCards) {
    if (!checkPlayerId(playerId)) { return; }

    Player* player = nullptr;
    for (auto& p : m_players) {
        if (p.getPlayerId() == playerId) {
            player = &p;
            break;
        }
    }
    if (!player) return;

    for (; numOfCards > 0; numOfCards--) {
        if (m_deck.isEmpty()) { refillDeck(); }
        if (m_deck.isEmpty()) { break; }
        Card topCard = m_deck.takeTopCard();
        player->takeCard(topCard);
    }

    broadcastGameState();
}

void Game::refillDeck() {
    Card topCard = m_pile.takeTopCard();
    while (!m_pile.isEmpty()) {
        Card pileCard = m_pile.takeTopCard();
        m_deck.addCard(pileCard);
    }
    m_pile.addCard(topCard);
    m_deck.shuffle();
    m_server->broadcastSystemChat("Špil je promešan.");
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
