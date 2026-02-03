#include <player.h>

Player::Player(QString &username): m_username(username) {}

unsigned Player::getNumOfCards() { return m_hand.size(); }

Card Player::throwCard(unsigned index) {
    Card card = Card(m_hand[index]);
    m_hand.erase(m_hand.begin() + index);
    return card;
}

Card Player::getCard(unsigned index) { return m_hand[index]; }

void Player::takeCard(Card &card) { m_hand.push_back(card); }

QString Player::getUsername() { return m_username; }

QVector<Card> Player::getPlayerHand() { return m_hand; }
