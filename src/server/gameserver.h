#ifndef GAMESERVER_H
#define GAMESERVER_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>

class GameServer : public QObject {
    Q_OBJECT

public:
    explicit GameServer(QObject* parent = nullptr);
    ~GameServer();

    bool start(quint16 port);
    void stop();
    bool isRunning() const;
    quint16 port() const;

signals:
    void playerJoined(const QString& username);
    void playerLeft(const QString& username);
    void serverStarted(quint16 port);
    void serverStopped();

private slots:
    void onNewConnection();

private:
    QTcpServer* m_server;
};

#endif
