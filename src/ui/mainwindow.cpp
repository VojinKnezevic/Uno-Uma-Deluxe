#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPixmap>
#include <QLabel>
#include <QMessageBox>
#include "uiutils.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    this->setWindowTitle("Uno Uma Deluxe");

    ui->stackedWidget->setCurrentIndex(MainWindow::MainMenuIndex);

    // Main Menu
    connect(ui->pbCreateLobby, &QPushButton::clicked, this, &MainWindow::createLobbyPressed);
    connect(ui->pbJoinLobby, &QPushButton::clicked, this, &MainWindow::joinLobbyPressed);
    connect(ui->pbSettings, &QPushButton::clicked, this, &MainWindow::settingsPressed);

    // Lobby Screen
    connect(ui->pbBack, &QPushButton::clicked, this, &MainWindow::backFromLobbyPressed);

    // Example chat messages
    auto saLayout = dynamic_cast<QVBoxLayout*>(ui->saChat->layout());
    if (saLayout != nullptr){
        for (int i = 0; i < 50; i++){
            auto dummyMsg = new QLabel(QString("Neki lik: Hello there, message num %0").arg(i));
            dummyMsg->setWordWrap(true);
            saLayout->insertWidget(saLayout->count() - 1, dummyMsg);
        }
        auto dummyMsg = new QLabel(QString("Neki lik: Gotta send a really really long text to see if how this will look in the chatbox"));
        dummyMsg->setWordWrap(true);
        saLayout->insertWidget(saLayout->count() - 1, dummyMsg);
    }
}

MainWindow::~MainWindow()
{
    delete ui;
    delete jlw;
    delete sw;

    delete userlist;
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
    //auto saLayout = dynamic_cast<QVBoxLayout*>(ui->saChat->layout());
    UIUtils::clearLayout(ui->saChat->layout());

    ui->stackedWidget->setCurrentIndex(MainWindow::LobbyIndex);
}

void MainWindow::createLobbyPressed() {
    // TODO
    // Create lobby code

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

    ui->stackedWidget->setCurrentIndex(MainWindow::MainMenuIndex);
}
