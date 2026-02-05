#include "userlist.h"
#include "uiutils.h"
#include <Paths.h>

#include <QPixmap>
#include <QLabel>

Userlist::Userlist(QVBoxLayout* ulayout, GameClient* client, QObject *parent)
    : ulayout(ulayout)
    , client(client)
    , QObject{parent}
{
    connect(client, &GameClient::lobbyStateChanged, this, &Userlist::update);
}

void Userlist::clearUsers()
{
    UIUtils::clearLayout(ulayout);
    ulayout->addStretch();
}

void Userlist::addUser(int avatar, QString username, bool ready, bool host)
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

    if (ready){
        QPixmap readyPixmap(Paths::readyimg);
        auto readyLabel = new QLabel();
        readyLabel->setPixmap(readyPixmap.scaledToWidth(32));
        userLayout->addWidget(readyLabel);
    }

    if (host){
        QPixmap crownPixmap(Paths::crownimg);
        auto crownLabel = new QLabel();
        crownLabel->setPixmap(crownPixmap.scaledToWidth(32));
        userLayout->addWidget(crownLabel);
    }

    ulayout->insertLayout(ulayout->count() - 1, userLayout);
}

void Userlist::update()
{
    clearUsers();
    for (const PlayerInfo& player : client->lobbyState().players) {
        addUser(player.avatar, player.username, player.ready, player.username == client->lobbyState().hostName);
    }
}
