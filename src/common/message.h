#ifndef MESSAGE_H
#define MESSAGE_H

#include <QByteArray>
#include <QDataStream>
#include <QMetaType>

#include "messagetype.h"

class Message {
public:
    Message();
    Message(MessageType type, const QByteArray& payload = QByteArray());

    MessageType type() const;
    QByteArray payload() const;

    void setType(MessageType type);
    void setPayload(const QByteArray& payload);

    QByteArray serialize() const;
    static Message deserialize(const QByteArray& data);
    static bool isComplete(const QByteArray& buffer);
    static quint32 messageSize(const QByteArray& buffer);

private:
    MessageType m_type;
    QByteArray m_payload;
};

Q_DECLARE_METATYPE(Message)

#endif
