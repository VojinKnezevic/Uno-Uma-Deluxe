#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    this->setWindowTitle("Uno Uma Deluxe");

    connect(ui->pbIgraj, &QPushButton::clicked, this, &MainWindow::kliknuto_dugme);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::kliknuto_dugme() {
    ui->pbIgraj->setText(ui->pbIgraj->text().removeLast().append("aj"));
}
