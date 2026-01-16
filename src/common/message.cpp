#include "message.h"

#include <QIODevice>

Message::Message()
    : m_type(MessageType::Join)
{
}

Message::Message(MessageType type, const QByteArray& payload)
    : m_type(type)
    , m_payload(payload)
{
}

MessageType Message::type() const
{
    return m_type;
}

QByteArray Message::payload() const
{
    return m_payload;
}

void Message::setType(MessageType type)
{
    m_type = type;
}

void Message::setPayload(const QByteArray& payload)
{
    m_payload = payload;
}

QByteArray Message::serialize() const
{
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_DefaultCompiledVersion);

    quint32 size = sizeof(quint8) + m_payload.size();
    stream << size;
    stream << static_cast<quint8>(m_type);
    stream.writeRawData(m_payload.constData(), m_payload.size());

    return data;
}

Message Message::deserialize(const QByteArray& data)
{
    Message msg;
    QDataStream stream(data);
    stream.setVersion(QDataStream::Qt_DefaultCompiledVersion);

    quint32 size;
    quint8 type;

    stream >> size >> type;
    msg.m_type = static_cast<MessageType>(type);

    int payloadSize = size - sizeof(quint8);
    if (payloadSize > 0) {
        msg.m_payload.resize(payloadSize);
        stream.readRawData(msg.m_payload.data(), payloadSize);
    }

    return msg;
}

bool Message::isComplete(const QByteArray& buffer)
{
    if (buffer.size() < static_cast<int>(sizeof(quint32))) {
        return false;
    }
    return buffer.size() >= static_cast<int>(sizeof(quint32) + messageSize(buffer));
}

quint32 Message::messageSize(const QByteArray& buffer)
{
    if (buffer.size() < static_cast<int>(sizeof(quint32))) {
        return 0;
    }

    QDataStream stream(buffer);
    stream.setVersion(QDataStream::Qt_DefaultCompiledVersion);

    quint32 size;
    stream >> size;
    return size;
}
