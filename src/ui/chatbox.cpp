#include "chatbox.h"
#include "uiutils.h"
#include <config.h>

#include <QLabel>

Chatbox::Chatbox(QVBoxLayout *ulayout, QObject *parent)
    : ulayout(ulayout)
    , QObject{parent}
{
    clearChatbox();

    // FIXME: hard coded
    addSysMsg(Config::getConfig().mUsername + " has joined the lobby");
    addMsg("Kul lik", "Whats up");
}

void Chatbox::clearChatbox()
{
    UIUtils::clearLayout(ulayout);
    ulayout->addStretch();
}

void Chatbox::addMsg(QString username, QString msg)
{
    auto msgLabel = new QLabel(username + ": " + msg);
    msgLabel->setWordWrap(true);
    msgLabel->setTextFormat(Qt::PlainText);
    ulayout->addWidget(msgLabel);
}

void Chatbox::addSysMsg(QString msg)
{
    auto msgLabel = new QLabel("<b>" + msg + "</b>");
    msgLabel->setWordWrap(true);
    ulayout->addWidget(msgLabel);
}
