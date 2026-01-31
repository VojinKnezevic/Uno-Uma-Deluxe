#include <player.h>

Player::Player(QString &username): m_username(username) {}

unsigned Player::getNumOfCards() { return m_numOfCards; }

Card Player::throwCard(unsigned index) {
    QVector<CardRenderer*> renderedCards = m_hand.getCards();
    CardRenderer *renderedCard = renderedCards.at(index);
    Card card = renderedCard->getCard();
    m_hand.removeCard(renderedCard);
    return card;
}

void Player::takeCard(Card *card) {

}

QString Player::getUsername() { return m_username; }


