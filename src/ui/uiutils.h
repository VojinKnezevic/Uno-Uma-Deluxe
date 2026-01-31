#ifndef UIUTILS_H
#define UIUTILS_H

#include <QLayout>
#include <QLabel>

namespace UIUtils
{
    void clearLayout(QLayout* layout);
    void setAvatar(QLabel* label, int avatar, int width);
};

#endif // UIUTILS_H
