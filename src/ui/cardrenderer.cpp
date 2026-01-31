#include "cardrenderer.h"

CardRenderer::CardRenderer(): m_cardSize(QSize()) {}

void CardRenderer::render(QPainter &painter, Card card, QRect rectangle) {
    QString colorName = card.colorEnumToString();
    if (colorName == "Blue") { painter.setBrush(QColor(0, 0, 205)); }
    if (colorName == "Red") { painter.setBrush(QColor(255, 0, 0)); }
    if (colorName == "Green") { painter.setBrush(QColor(50, 205, 50)); }
    if (colorName == "Yellow") { painter.setBrush(QColor(255, 255, 51)); }
    if (colorName == "Black") { painter.setBrush(QColor(0, 0, 0)); }

    painter.drawRoundedRect(rectangle, 5, 5);
}

void CardRenderer::setCardSize(QSize size) { m_cardSize = size; }

QSize CardRenderer::getCardSize() { return m_cardSize; }
