#ifndef USERLIST_H
#define USERLIST_H

#include <QObject>
#include <QVBoxLayout>
#include "../common/lobbystate.h"

class Userlist : public QObject
{
    Q_OBJECT
public:
    explicit Userlist(QVBoxLayout* ulayout, QObject *parent = nullptr);
    void updateFromLobbyState(const LobbyState& state);

private:
    QVBoxLayout* ulayout;

    void clearUsers();
    void addUser(int avatar, QString username, bool host, bool ready);
signals:
};

#endif // USERLIST_H
