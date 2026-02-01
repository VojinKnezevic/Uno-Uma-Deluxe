#include <player.h>

Player::Player(QString &username): m_username(username) {}

unsigned Player::getNumOfCards() { return m_hand.size(); }

Card Player::throwCard(unsigned index) {
    CardRenderer *renderedCard = m_hand.at(index);
    Card card = renderedCard->getCard();
    m_hand.erase(m_hand.begin() + index);
    return card;
}

void Player::takeCard(CardRenderer *card) { m_hand.push_back(card); }

QString Player::getUsername() { return m_username; }
