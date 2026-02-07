#include <chatmessage.h>
#include <QIODevice>
#include <QDateTime>

ChatMessage::ChatMessage()
    : timestamp(0)
{
}

ChatMessage::ChatMessage(const QString& sender, const QString& text, quint64 timestamp)
    : sender(sender)
    , text(text)
    , timestamp(timestamp == 0 ? QDateTime::currentSecsSinceEpoch() : timestamp)
{
}

QByteArray ChatMessage::serialize() const
{
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_DefaultCompiledVersion);

    stream << sender << text << timestamp;

    return data;
}

ChatMessage ChatMessage::deserialize(const QByteArray& data)
{
    ChatMessage msg;
    QDataStream stream(data);
    stream.setVersion(QDataStream::Qt_DefaultCompiledVersion);

    stream >> msg.sender >> msg.text >> msg.timestamp;

    return msg;
}
