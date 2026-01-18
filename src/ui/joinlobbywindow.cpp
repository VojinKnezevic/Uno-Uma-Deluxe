#include "joinlobbywindow.h"
#include "ui_joinlobbywindow.h"

JoinLobbyWindow::JoinLobbyWindow(QWidget *parent, Qt::WindowFlags f)
    : QDialog(parent, f)
    , ui(new Ui::JoinLobbyWindow)
{
    ui->setupUi(this);
    this->setWindowTitle("Uđi u lobi");
}

JoinLobbyWindow::~JoinLobbyWindow()
{
    delete ui;
}
