#ifndef CHATMESSAGE_H
#define CHATMESSAGE_H

#include <QString>
#include <QDataStream>

struct ChatMessage {
    QString sender;
    QString text;
    quint64 timestamp;

    ChatMessage();
    ChatMessage(const QString& sender, const QString& text, quint64 timestamp = 0);

    QByteArray serialize() const;
    static ChatMessage deserialize(const QByteArray& data);
};

#endif
