#include <mainwindow.h>
#include <Paths.h>
#include <gameserver.h>
#include <ui_mainwindow.h>
#include <chatinput.h>
#include <config.h>
#include <messagetype.h>
#include <gamewindow.h>

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPixmap>
#include <QLabel>
#include <QMessageBox>
#include <QTimer>
#include <QNetworkInterface>
#include <QRandomGenerator>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    client = new GameClient(this);

    connect(client, &GameClient::connected, this, [this]() {
        qDebug() << "Connected to server!";
    });

    connect(client, &GameClient::disconnected, this, [this]() {
        qDebug() << "Disconnected from server!";
    });

    connect(client, &GameClient::chatMessageReceived, this, [this](const QString& sender, const QString& text) {
        if(chatbox){
            if (sender.isEmpty()) {
                chatbox->addSysMsg(text);
            } else {
                chatbox->addMsg(sender, text);
            }
        }
    });

    connect(client, &GameClient::lobbyStateChanged, this, [this](const LobbyState& state){
        qDebug() << "Lobby state updated. Player count: " << state.players.size();
        if (userlist) {
            userlist->updateFromLobbyState(state);
        }
    });

    connect(client, &GameClient::gameStarted, this, [this]() {
        qDebug() << "Game started signal received!";
        const LobbyState& lobbyState = client->lobbyState();

        QVector<QString> playerNames;
        QVector<int> playerAvatars;
        int mainPlayerIndex = 0;

        for (int i = 0; i < lobbyState.players.size(); ++i) {
            playerNames.append(lobbyState.players[i].username);
            int avatar = lobbyState.players[i].avatar > 0 ? lobbyState.players[i].avatar : (i % 8);
            playerAvatars.append(avatar);

            if (lobbyState.players[i].username == Config::getConfig().mUsername) {
                mainPlayerIndex = i;
            }
        }

        gw = new GameWindow(playerNames, playerAvatars, mainPlayerIndex, client, host);
        gw->setAttribute(Qt::WA_DeleteOnClose);
        connect(gw, &GameWindow::closed, this, &MainWindow::gameWindowClosed);
        gw->show();
        this->hide();
    });

    connect(client, &GameClient::joinResult, this, [this](JoinResult result) {
        qDebug() << "Join result:" << static_cast<int>(result);
        if (result == JoinResult::Success) {
            qDebug() << "Join successful!";
            switchToLobby();
        } else {
            // Disconnect on any failure
            client->disconnectFromServer();

            if (result == JoinResult::WrongPassword) {
                qDebug() << "Wrong password!";
                QMessageBox::warning(this, "Greška", "Pogrešni kod!");
            } else if (result == JoinResult::LobbyFull) {
                qDebug() << "Lobby is full!";
                QMessageBox::warning(this, "Greška", "Lobi je pun!");
            } else if (result == JoinResult::UsernameTaken) {
                qDebug() << "Username already taken!";
                QMessageBox::warning(this, "Greška", "Korisničko ime je već uzeto!");
            } else {
                qDebug() << "Join failed!";
                QMessageBox::warning(this, "Greška", "Greška pri ulaženju u lobi!");
            }
        }
    });

    this->setWindowTitle("Uno Uma Deluxe");

    ui->stackedWidget->setCurrentIndex(MainWindow::MainMenuIndex);

    // Main Menu
    ui->lbNaslov->setPixmap(QPixmap(Paths::title()));
    connect(ui->pbCreateLobby, &QPushButton::clicked, this, &MainWindow::createLobbyPressed);
    connect(ui->pbJoinLobby, &QPushButton::clicked, this, &MainWindow::joinLobbyPressed);
    connect(ui->pbSettings, &QPushButton::clicked, this, &MainWindow::settingsPressed);

    // Lobby Screen
    connect(ui->pbBack, &QPushButton::clicked, this, &MainWindow::backFromLobbyPressed);
    connect(ui->pbReady, &QPushButton::clicked, this, &MainWindow::readyTogglePressed);
    connect(ui->pbChatSend, &QPushButton::clicked, this, &MainWindow::chatSendPressed);
    connect(ui->leChatInput, &ChatInput::enterPressed, this, &MainWindow::chatSendPressed);
    connect(ui->pbStartGame, &QPushButton::clicked, this, &MainWindow::startGamePressed);
}

MainWindow::~MainWindow()
{
    delete ui;

    delete client;
    delete server;

    delete userlist;
    delete chatbox;
}

void MainWindow::switchToLobby()
{
    m_ready = false;
    ui->pbReady->setText("Spreman sam");

    // Ready / Start buttons
    if (host){
        ui->pbStartGame->show();
    }
    else {
        ui->pbStartGame->hide();
        ui->leCode->clear();
        ui->leIP->clear();
    }

    // Userlist setup
    delete userlist;
    userlist = new Userlist(ui->vlUsers, this);

    // Chatbox setup
    delete chatbox;
    auto saLayout = dynamic_cast<QVBoxLayout*>(ui->saChat->layout());
    if (saLayout == nullptr) throw;
    chatbox = new Chatbox(saLayout, this);


    ui->stackedWidget->setCurrentIndex(MainWindow::LobbyIndex);
}

void MainWindow::switchToMenu()
{
    ui->stackedWidget->setCurrentIndex(MainWindow::MainMenuIndex);
}

void MainWindow::createLobbyPressed() {
    int PORT = 7777;
    QString code = generateLobbyCode();

    if(!server){
        server = new GameServer(this);
    }

    bool started = server->start(PORT, code);
    if(!started){
        QMessageBox::warning(this, "Greška", "Nije uspelo povezivanje porta!");
        return;
    }

    ui->leCode->setText(code);
    ui->leIP->setText(getHostIPAddress());

    client->connectToServer("127.0.0.1", PORT);

    QObject::disconnect(m_pendingConnectedHandler);
    m_pendingConnectedHandler = connect(client, &GameClient::connected, this, [this, code](){
        Config &conf = Config::getConfig();
        client->joinLobby(conf.mUsername, code);
    }, Qt::SingleShotConnection);



    host = true;
    switchToLobby();
}

void MainWindow::joinLobbyPressed() {
    JoinLobbyWindow *jlw = new JoinLobbyWindow(this);
    jlw->setAttribute(Qt::WA_DeleteOnClose);
    jlw->open();

    connect(jlw, &QDialog::accepted, this, [this, jlw]() {
        Config &conf = Config::getConfig();
        QString ip = jlw->getIP();
        QString password = jlw->getPassword();
        QString username = conf.mUsername;
        quint16 port = 7777;

        if (ip.trimmed().isEmpty() || password.trimmed().isEmpty()) {
            QMessageBox::warning(this, "Greška", "Unesite IP adresu i šifru!");
            return;
        }

        client->connectToServer(ip, port);

        QObject::disconnect(m_pendingConnectedHandler);
        m_pendingConnectedHandler = connect(client, &GameClient::connected, this, [this, username, password]() {
            client->joinLobby(username, password);
        }, Qt::SingleShotConnection);

        host = false;
    });
}

void MainWindow::settingsPressed() {
    sw = new SettingsWindow(this);
    sw->setAttribute(Qt::WA_DeleteOnClose);
    sw->open();
}

void MainWindow::backFromLobbyPressed() {
    client->leaveLobby();
    client->disconnectFromServer();

    if (server) {
        server->stop();
        delete server;
        server = nullptr;
    }

    host = false;
    switchToMenu();
}

void MainWindow::chatSendPressed()
{
    QString msg = ui->leChatInput->text();
    if (msg.isEmpty()) return;

    client->sendChatMessage(msg);

    ui->leChatInput->clear();
}

void MainWindow::readyTogglePressed()
{
    m_ready = !m_ready;
    if (client) {
        client->setReady(m_ready);
    }

    ui->pbReady->setText(m_ready ? "Nisam spreman" : "Spreman sam");
}

void MainWindow::startGamePressed()
{
    for (const PlayerInfo& player : client->lobbyState().players){
        if (!player.ready){
            QMessageBox::warning(this, "Greška", "Nisu svi spremni!");
            return;
        }
    }

    if (host && client) {
        Message message(MessageType::StartGame);
        client->sendMessage(message);
    }
}

void MainWindow::gameWindowClosed()
{
    client->disconnectFromServer();

    if (server) {
        server->stop();
        delete server;
        server = nullptr;
    }

    host = false;

    this->show();
    switchToMenu();
}

QString MainWindow::generateLobbyCode() {
    return QString::number(QRandomGenerator::global()->bounded(100000,1000000));
}

QString MainWindow::getHostIPAddress() {
    QList<QHostAddress> ipList = QNetworkInterface::allAddresses();

    for (const QHostAddress &addr: ipList){
        if(addr!= QHostAddress::LocalHost &&
            addr.toIPv4Address() &&
            !addr.isLoopback()){
            return addr.toString();
        }
    }
    return "127.0.0.1";
}
