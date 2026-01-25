#ifndef GAMESERVER_H
#define GAMESERVER_H

#include <QObject>
#include <QTcpServer>

class GameServer : public QObject {
    Q_OBJECT

public:
    explicit GameServer(QObject* parent = nullptr);
    ~GameServer();

    bool start(quint16 port);
    void stop();
    bool isRunning() const;

signals:
    void playerJoined(const QString& username);
    void playerLeft(const QString& username);

private:
    QTcpServer* m_server;
};

#endif
