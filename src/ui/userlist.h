#ifndef USERLIST_H
#define USERLIST_H

#include <QObject>
#include <QVBoxLayout>

class Userlist : public QObject
{
    Q_OBJECT
public:
    explicit Userlist(QVBoxLayout* ulayout, QObject *parent = nullptr);

private:
    // qvector of playerinfo or pointer to lobbystate or smth like that
    QVBoxLayout* ulayout;
    static const QString avatarPath;
    static const QString crownPath;

    void clearUsers();
    void addUser(int avatar, QString username, bool host);
signals:
};

#endif // USERLIST_H
