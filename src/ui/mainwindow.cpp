#include "mainwindow.h"
#include "gameserver.h"
#include "ui_mainwindow.h"
#include "chatinput.h"
#include "../client/config.h"
#include <gamewindow.h>

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPixmap>
#include <QLabel>
#include <QMessageBox>
#include <QTimer>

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
        qDebug() << "Disconnected to server!";
    });

    connect(client, &GameClient::chatMessageReceived, this, [this](const QString& sender, const QString& text) {
        if(chatbox){
            chatbox->addMsg(sender, text);
        }

    });

    connect(client, &GameClient::lobbyStateChanged, this, [this](const LobbyState& state){
        qDebug() << "Lobby state updated. Player count: " << state.players.size();
    });




    this->setWindowTitle("Uno Uma Deluxe");

    ui->stackedWidget->setCurrentIndex(MainWindow::MainMenuIndex);

    // Main Menu
    connect(ui->pbCreateLobby, &QPushButton::clicked, this, &MainWindow::createLobbyPressed);
    connect(ui->pbJoinLobby, &QPushButton::clicked, this, &MainWindow::joinLobbyPressed);
    connect(ui->pbSettings, &QPushButton::clicked, this, &MainWindow::settingsPressed);

    // Lobby Screen
    connect(ui->pbBack, &QPushButton::clicked, this, &MainWindow::backFromLobbyPressed);
    connect(ui->pbChatSend, &QPushButton::clicked, this, &MainWindow::chatSendPressed);
    connect(ui->leChatInput, &ChatInput::enterPressed, this, &MainWindow::chatSendPressed);
    connect(ui->pbStartGame, &QPushButton::clicked, this, &MainWindow::startGamePressed);
}

MainWindow::~MainWindow()
{
    delete ui;
    delete jlw;
    delete sw;
    delete gw;

    delete userlist;
    delete chatbox;
}

void MainWindow::switchToLobby()
{
    // Ready / Start buttons
    if (host){
        ui->pbReady->hide();
        ui->pbStartGame->show();
    }
    else {
        ui->pbReady->show();
        ui->pbStartGame->hide();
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

    if(!server){
        server = new GameServer(this);
    }

    bool started = server->start(PORT);
    if(!started){
        QMessageBox::warning(this, "Error", "Failed to bind port!");
        return;
    }

    client->connectToServer("127.0.0.1", PORT);

    connect(client, &GameClient::connected, this, [this](){
        Config &conf = Config::getConfig();
        client->joinLobby(conf.mUsername, "");
    }, Qt::SingleShotConnection);



    host = true;
    switchToLobby();
}

void MainWindow::joinLobbyPressed() {
    delete jlw;
    jlw = new JoinLobbyWindow(this);
    jlw->open();

    connect(jlw, &QDialog::accepted, this, &MainWindow::joinedLobby);
}

void MainWindow::joinedLobby(){
    // TODO
    // Join lobby code

    QMessageBox msgbox;
    msgbox.setText("joined lobby successfully");
    msgbox.exec();

    host = false;
    switchToLobby();
}

void MainWindow::settingsPressed() {
    delete sw;
    sw = new SettingsWindow(this);
    sw->open();
}

void MainWindow::backFromLobbyPressed() {
    // TODO
    // tell the server we're leaving the lobby

    switchToMenu();
}

void MainWindow::chatSendPressed()
{
    QString msg = ui->leChatInput->text();
    if (msg.isEmpty()) return;
    Config &conf = Config::getConfig();
    chatbox->addMsg(conf.mUsername, msg);
    ui->leChatInput->clear();
}

void MainWindow::startGamePressed()
{
    delete gw;
    gw = new GameWindow();
    connect(gw, &GameWindow::closed, this, &MainWindow::gameWindowClosed);
    gw->show();
    this->hide();
}

void MainWindow::gameWindowClosed()
{
    this->show();
    switchToMenu();
}
