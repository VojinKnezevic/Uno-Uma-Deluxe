#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    this->setWindowTitle("Uno Uma Deluxe");

    connect(ui->pbCreateLobby, &QPushButton::clicked, this, &MainWindow::createLobbyPressed);
    connect(ui->pbJoinLobby, &QPushButton::clicked, this, &MainWindow::joinLobbyPressed);
    connect(ui->pbSettings, &QPushButton::clicked, this, &MainWindow::settingsPressed);
}

MainWindow::~MainWindow()
{
    delete ui;
    delete jlw;
    delete sw;
}

void MainWindow::createLobbyPressed() {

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
