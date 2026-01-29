#include "mainwindow.h"
#include "ui_mainwindow.h"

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
}

void MainWindow::joinLobbyPressed() {
    delete jlw;
    jlw = new JoinLobbyWindow(this);
    jlw->open();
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
