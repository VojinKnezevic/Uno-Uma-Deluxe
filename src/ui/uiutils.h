#ifndef UIUTILS_H
#define UIUTILS_H

#include <QLayout>
#include <QLabel>

namespace UIUtils
{
    const QString avatarPath = "../../resources/avatars/avatar%0.png";

    void clearLayout(QLayout* layout);
    void setAvatar(QLabel* label, int avatar, int width);
};

#endif // UIUTILS_H
