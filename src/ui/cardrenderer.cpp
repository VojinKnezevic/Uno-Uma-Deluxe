#include "cardrenderer.h"

CardRenderer::CardRenderer(Card *card)
    : QGraphicsObject(), m_card(card) {}

CardRenderer::~CardRenderer() { delete m_card; }

QRect CardRenderer::getBoundRectangle() { return QRect(0, 0, CardRenderer::getCardWidth(), CardRenderer::getCardHeight()); }

void CardRenderer::render(QPainter *painter, QRect rectangle) {
    setCardHeight(rectangle.height());
    setCardWidth(rectangle.width());

    QPixmap cardImage;
    QString imagePath;

    if (m_isCardVisibleForPlayer) {
        imagePath = getImage(m_card);
    }
    else {
        imagePath = QString("../../resources/cards/CardBack.png");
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

Card CardRenderer::getCard() { return *m_card; }

QString CardRenderer::getImage(Card *card) {
    std::string path = "../../resources/cards/";
    std::string colorName = card->colorEnumToString().toStdString();
    std::string specialTypeName = card->typeEnumToString().toStdString();

    if (colorName == "Black") {
        if (specialTypeName == "Wild") { path += "wild.png"; }
        else { path += "wild_draw_four.png"; }
    }
    else {
        path += colorName;

        if (card->typeEnumToString() == "Regular") {
            path += std::to_string(card->numberValue()) + ".png";
        } else if (specialTypeName == "Reverse") {
            path += "reverse.png";
        } else if (specialTypeName == "Skip") {
            path += "skip.png";
        } else if (specialTypeName == "Draw_Two") {
            path += "draw_two.png";
        }
    }

    return QString::fromStdString(path);
}
