#include "userlist.h"
#include "uiutils.h"
#include "../client/config.h"
#include <Paths.h>

#include <QPixmap>
#include <QLabel>

Userlist::Userlist(QVBoxLayout* ulayout, QObject *parent)
    : ulayout(ulayout)
    , QObject{parent}
{
    clearUsers();
    addUser(2, "Kul lik", true);
    addUser(3, "Guy #2", false);

    Config &cf = Config::getConfig();
    addUser(cf.mAvatar, cf.mUsername, false);
}

void Userlist::clearUsers()
{
    UIUtils::clearLayout(ulayout);
    ulayout->addStretch();
}

void Userlist::addUser(int avatar, QString username, bool host)
{
    auto userLayout = new QHBoxLayout();

    auto avatarLabel = new QLabel();
    UIUtils::setAvatar(avatarLabel, avatar, 64);

    auto usernameLabel = new QLabel(username);
    usernameLabel->setWordWrap(true);
    usernameLabel->setTextFormat(Qt::PlainText);

    userLayout->addWidget(avatarLabel);
    userLayout->addWidget(usernameLabel);
    userLayout->addStretch();

    if (host){
        QPixmap crownPixmap(Paths::crown);
        auto crownLabel = new QLabel();
        crownLabel->setPixmap(crownPixmap.scaledToWidth(32));
        userLayout->addWidget(crownLabel);
    }

    ulayout->insertLayout(ulayout->count() - 1, userLayout);
}
