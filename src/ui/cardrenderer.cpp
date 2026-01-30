#include "cardrenderer.h"

CardRenderer::CardRenderer(Card *card)
    : QGraphicsObject(), m_card(card) {}

CardRenderer::~CardRenderer() { delete m_card; }

QRect CardRenderer::getBoundRectangle() { return QRect(0, 0, CardRenderer::getCardWidth(), CardRenderer::getCardHeight()); }

void CardRenderer::render(QPainter *painter) {
    QPixmap cardImage;
    QString imagePath;

    if (m_isCardVisibleForPlayer) {
        imagePath = getImage(m_card);
    }
    else {
        // TO-DO: Add actual path after images are created
        imagePath = QString("placeholder path");
    }

    cardImage.load(imagePath);
    painter->drawPixmap(0, 0, m_cardWidth, m_cardHeight, cardImage);
}

void CardRenderer::setVisibility(bool visibility) { m_isCardVisibleForPlayer = visibility; }

bool CardRenderer::getVisibility() { return m_isCardVisibleForPlayer; }

void CardRenderer::setCardWidth(int width) { m_cardWidth = width; }

void CardRenderer::setCardHeight(int height) { m_cardHeight = height; }

int CardRenderer::getCardWidth() { return m_cardWidth; }

int CardRenderer::getCardHeight() { return m_cardHeight; }

// TO-DO: Add actual path after images are created
QString CardRenderer::getImage(Card *card) {
    std::string path = "placeholder";
    return QString::fromStdString(path);
}
