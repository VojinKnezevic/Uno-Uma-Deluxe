#include "gamewindow.h"
#include "ui_gamewindow.h"
#include "colordialog.h"
GameWindow::GameWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::GameWindow)
{
    ui->setupUi(this);
    QPixmap bkgnd("../../resources/nhnn9whdahz71.png");
    bkgnd = bkgnd.scaled(this->size(), Qt::IgnoreAspectRatio);
    QPalette palette;
    palette.setBrush(QPalette::Window, bkgnd);
    this->setPalette(palette);

}

GameWindow::~GameWindow()
{
    delete ui;
}
void GameWindow::openColorDialog()
{
    ColorDialog* dlg = new ColorDialog(this);

    dlg->exec();
}
void GameWindow::colorChanged(QString &color){
    this->m_selectedColor = color;
}
