#include "uiutils.h"
#include <Paths.h>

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
    QPixmap avatarPixmap(Paths::avatars().arg(avatar));
    if (avatarPixmap.isNull()){
        avatarPixmap.load(Paths::avatars().arg(0));
    }
    label->setPixmap(avatarPixmap.scaledToWidth(width));
}
