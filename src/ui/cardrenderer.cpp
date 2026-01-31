#include <cardrenderer.h>
#include <Paths.h>

CardRenderer::CardRenderer(Card *card)
    : QGraphicsObject(), m_card(card), m_isCardVisibleForPlayer(true) {}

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
        imagePath = Paths::cardBack;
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
    std::string path = Paths::cards.toStdString();
    std::string colorName = card->colorEnumToString().toLower().toStdString();
    std::string specialTypeName = card->typeEnumToString().toLower().toStdString();

    if (card->color() == Card::COLOR::black) {
        if (card->type() == Card::SPECIAL_CARD::wild) { path += specialTypeName + ".png"; }
        else { path += specialTypeName + ".png"; }
    }
    else {
        path += colorName;

        if (card->type() == Card::SPECIAL_CARD::not_special) {
            path += std::to_string(card->numberValue()) + ".png";
        } else if (card->type() == Card::SPECIAL_CARD::reverse) {
            path += specialTypeName + ".png";
        } else if (card->type() == Card::SPECIAL_CARD::skip) {
            path += specialTypeName + ".png";
        } else if (card->type() == Card::SPECIAL_CARD::draw_two) {
            path += specialTypeName + ".png";
        }
    }

    return QString::fromStdString(path);
}
