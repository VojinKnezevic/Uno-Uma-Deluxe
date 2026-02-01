#ifndef CHATBOX_H
#define CHATBOX_H

#include <QObject>
#include <QVBoxLayout>

class Chatbox : public QObject
{
    Q_OBJECT
public:
    explicit Chatbox(QVBoxLayout* ulayout, QObject *parent = nullptr);

    void addMsg(QString username, QString msg);
    void addSysMsg(QString msg);
private:
    QVBoxLayout* ulayout;

    void clearChatbox();

signals:
};

#endif // CHATBOX_H
