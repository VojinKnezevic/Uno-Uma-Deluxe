#ifndef GAMECLIENT_H
#define GAMECLIENT_H

#include <QObject>
#include <QTcpSocket>
#include <QHostAddress>

class GameClient : public QObject {
    Q_OBJECT

public:
    explicit GameClient(QObject* parent = nullptr);
    ~GameClient();

    void connectToServer(const QString& host, quint16 port);
    void disconnectFromServer();
    bool isConnected() const;

    QString host() const;
    quint16 port() const;

signals:
    void connected();
    void disconnected();
    void errorOccurred(const QString& error);

private slots:
    void onConnected();
    void onDisconnected();
    void onErrorOccurred(QAbstractSocket::SocketError error);

private:
    QTcpSocket* m_socket;
    QString m_host;
    quint16 m_port;
};

#endif
