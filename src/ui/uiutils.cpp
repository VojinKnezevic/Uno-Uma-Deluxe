#include "uiutils.h"
#include <QWidget>

void UIUtils::clearLayout(QLayout *layout)
{
    if (layout == nullptr) return;
    QLayoutItem *qli;
    while ((qli = layout->takeAt(0)) != nullptr) {
        QLayout *newLayout = dynamic_cast<QLayout*>(qli);
        if (newLayout != nullptr) clearLayout(newLayout);
        delete qli->widget();
        delete qli;
    }
}

void UIUtils::setAvatar(QLabel *label, int avatar, int width)
{
    QPixmap avatarPixmap(avatarPath.arg(avatar));
    if (avatarPixmap.isNull()){
        avatarPixmap.load(avatarPath.arg(0));
    }
    label->setPixmap(avatarPixmap.scaledToWidth(64));
}
