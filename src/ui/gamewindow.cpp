#include "gamewindow.h"
#include "ui_gamewindow.h"
#include "colordialog.h"
#include <Paths.h>

#include <QCloseEvent>

GameWindow::GameWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::GameWindow)
{
    ui->setupUi(this);
    QPixmap bkgnd(Paths::gameBackground);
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

QString GameWindow::selectedColor(){
    return this->m_selectedColor;
}

void GameWindow::setSelectedColor(QString &color){
    this->m_selectedColor=color;
}

void GameWindow::closeEvent(QCloseEvent *event)
{
    // TODO : tell server we left, etc.

    emit(closed());
    event->accept();
}

void GameWindow::colorChanged(QString &color){}

void GameWindow::pileIntialization(QString cardType, QString color, int value){}
