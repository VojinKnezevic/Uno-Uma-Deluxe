#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPixmap>
#include <QLabel>
#include <QMessageBox>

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

    // Example user for user list
    auto dummyUserLayout = new QHBoxLayout();
    QPixmap avatarPixmap("../../resources/avatars/avatar0");
    auto dummyAvatar = new QLabel();
    dummyAvatar->setPixmap(avatarPixmap.scaledToWidth(64));
    auto dummyUsername = new QLabel("Neki lik neznammmmmm");
    dummyUserLayout->addWidget(dummyAvatar);
    dummyUserLayout->addWidget(dummyUsername);
    dummyUserLayout->addStretch(1);
    ui->vlUsers->insertLayout(ui->vlUsers->count() - 1, dummyUserLayout);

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
}

void MainWindow::createLobbyPressed() {
    // TODO
    // Create lobby code

    ui->stackedWidget->setCurrentIndex(MainWindow::LobbyIndex);
    ui->pbReady->hide();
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

    ui->stackedWidget->setCurrentIndex(MainWindow::LobbyIndex);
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
