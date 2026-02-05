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
}

void Userlist::clearUsers()
{
    UIUtils::clearLayout(ulayout);
    ulayout->addStretch();
}

void Userlist::addUser(int avatar, QString username, bool host, bool ready)
{
    auto userLayout = new QHBoxLayout();

    auto avatarLabel = new QLabel();
    UIUtils::setAvatar(avatarLabel, avatar, 64);

    auto usernameLabel = new QLabel(username);
    usernameLabel->setWordWrap(true);
    usernameLabel->setTextFormat(Qt::PlainText);

    userLayout->addWidget(avatarLabel);
    userLayout->addWidget(usernameLabel);

    if (ready) {
        auto readyLabel = new QLabel(" [Ready]");
        readyLabel->setStyleSheet("QLabel { color: green; font-weight: bold; }");
        userLayout->addWidget(readyLabel);
    }

    userLayout->addStretch();

    if (host){
        QPixmap crownPixmap(Paths::crown());
        auto crownLabel = new QLabel();
        crownLabel->setPixmap(crownPixmap.scaledToWidth(32));
        userLayout->addWidget(crownLabel);
    }

    ulayout->insertLayout(ulayout->count() - 1, userLayout);
}

void Userlist::updateFromLobbyState(const LobbyState& state)
{
    clearUsers();

    for (const PlayerInfo& player : state.players) {
        bool isHost = (player.username == state.hostName);
        int avatar = player.avatar > 0 ? player.avatar : (player.id % 8);
        addUser(avatar, player.username, isHost, player.ready);
    }
}
