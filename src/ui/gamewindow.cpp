#include "gamewindow.h"
#include "ui_gamewindow.h"
#include "colordialog.h"
#include <Paths.h>
#include <uiutils.h>
#include <config.h>

#include <QMessageBox>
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

    initPlayerArrays();

    // FIXME: hard coded
    setupPlayer(0, Config::getConfig().mUsername, Config::getConfig().mAvatar);
    setupPlayer(1, "Kul lik", 2);
    setupPlayer(2);
    setupPlayer(3, "Guy #2", 3);

    connect(ui->pbChatSend, &QPushButton::clicked, this, &GameWindow::chatSendPressed);
    connect(ui->leChatInput, &ChatInput::enterPressed, this, &GameWindow::chatSendPressed);
    connect(ui->pbLeave, &QPushButton::clicked, this, &GameWindow::leavePressed);

    delete chatbox;

    auto saLayout = dynamic_cast<QVBoxLayout*>(ui->saChat->layout());
    if (saLayout == nullptr) {
        throw;
    }
    chatbox = new Chatbox(saLayout, this);
}

GameWindow::~GameWindow()
{
    delete ui;

    delete chatbox;
}

void GameWindow::openColorDialog()
{
    ColorDialog* dlg = new ColorDialog(this);
    dlg->setAttribute(Qt::WA_DeleteOnClose);
    dlg->exec();
}

QString GameWindow::selectedColor(){
    return this->m_selectedColor;
}

void GameWindow::setSelectedColor(QString &color){
    this->m_selectedColor=color;
}

void GameWindow::initPlayerArrays()
{
    playerAvatars[0] = ui->lbP1Avatar;
    playerAvatars[1] = ui->lbP2Avatar;
    playerAvatars[2] = ui->lbP3Avatar;
    playerAvatars[3] = ui->lbP4Avatar;

    playerNames[0] = ui->lbP1Name;
    playerNames[1] = ui->lbP2Name;
    playerNames[2] = ui->lbP3Name;
    playerNames[3] = ui->lbP4Name;

    playerGraphicsViews[0] = ui->gvPlayer1;
    playerGraphicsViews[1] = ui->gvPlayer2;
    playerGraphicsViews[2] = ui->gvPlayer3;
    playerGraphicsViews[3] = ui->gvPlayer4;
}

void GameWindow::setupPlayer(int playerIndex, QString username, int avatar)
{
    playerAvatars[playerIndex]->show();
    playerNames[playerIndex]->show();
    playerGraphicsViews[playerIndex]->show();

    UIUtils::setAvatar(playerAvatars[playerIndex], avatar, 128);
    playerNames[playerIndex]->setText(username);
}

void GameWindow::setupPlayer(int playerIndex)
{
    playerAvatars[playerIndex]->hide();
    playerNames[playerIndex]->hide();
    playerGraphicsViews[playerIndex]->hide();
}

void GameWindow::closeEvent(QCloseEvent *event)
{
    // TODO : tell server we left, etc.

    QMessageBox msg;
    msg.setText("Da li ste sigurni da želite da napustite igru?");
    msg.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
    msg.setDefaultButton(QMessageBox::Yes);
    int ret = msg.exec();

    if (ret == QMessageBox::Yes){
        emit(closed());
        event->accept();
    }
    else {
        event->ignore();
    }
}

void GameWindow::colorChanged(QString &color){}

void GameWindow::pileIntialization(QString cardType, QString color, int value){}

void GameWindow::chatSendPressed()
{
    QString msg = ui->leChatInput->text();
    if (msg.isEmpty()) return;
    Config &conf = Config::getConfig();
    chatbox->addMsg(conf.mUsername, msg);
    ui->leChatInput->clear();
}

void GameWindow::leavePressed()
{
    this->close();
}
