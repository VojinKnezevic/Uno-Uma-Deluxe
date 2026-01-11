#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    this->setWindowTitle("Uno Uma Deluxe");

    connect(ui->pbPlay, &QPushButton::clicked, this, &MainWindow::play_button_pressed);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::play_button_pressed() {
    ui->pbPlay->setText(ui->pbPlay->text().removeLast().append("ay"));
}
