#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    connect(ui->pushButton, &QPushButton::clicked, this, &MainWindow::kliknuto_dugme);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::kliknuto_dugme() {
    ui->lbText->setText(ui->lbText->text().append('a'));
}
