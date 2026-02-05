#include <player.h>

Player::Player(): m_playerInfo(PlayerInfo()), m_unoButtonPressed(false) {}

Player::Player(quint8 id, const QString &username, bool ready)
    : m_playerInfo(id, username, ready), m_unoButtonPressed(false) {}

unsigned Player::getNumOfCards() const { return m_hand.size(); }

Card Player::throwCard(unsigned index) {
    Card card = Card(m_hand[index]);
    m_hand.erase(m_hand.begin() + index);
    return card;
}

Card Player::getCard(unsigned index) const { return Card(m_hand[index]); }

void Player::takeCard(const Card &card) { m_hand.push_back(card); }

QString Player::getUsername() const { return m_playerInfo.username; }

quint8 Player::getPlayerId() const { return m_playerInfo.id; }

QVector<Card> Player::getPlayerHand() const { return m_hand; }

bool Player::unoPressed() const { return m_unoButtonPressed; }

void Player::setUnoPressed(bool uno) { m_unoButtonPressed = uno; }
