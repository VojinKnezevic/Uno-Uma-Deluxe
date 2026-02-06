#include <joinlobbywindow.h>
#include <ui_joinlobbywindow.h>

JoinLobbyWindow::JoinLobbyWindow(QWidget *parent, Qt::WindowFlags f)
    : QDialog(parent, f)
    , ui(new Ui::JoinLobbyWindow)
{
    ui->setupUi(this);
    this->setWindowTitle("Info o lobiju");
}

JoinLobbyWindow::~JoinLobbyWindow()
{
    delete ui;
}

QString JoinLobbyWindow::getIP() const {
    return ui->leIP->text();
}

QString JoinLobbyWindow::getPassword() const {
    return ui->leKod->text();
}
