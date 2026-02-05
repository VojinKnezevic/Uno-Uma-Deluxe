#ifndef USERLIST_H
#define USERLIST_H

#include <QObject>
#include <QVBoxLayout>
#include <gameclient.h>


class Userlist : public QObject
{
    Q_OBJECT
public:
    explicit Userlist(QVBoxLayout* ulayout, GameClient* client, QObject *parent = nullptr);

private:
    GameClient* client;
    QVBoxLayout* ulayout;

    void clearUsers();
    void addUser(int avatar, QString username, bool ready, bool host);

public slots:
    void update();

signals:
};

#endif // USERLIST_H
