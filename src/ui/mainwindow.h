#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "joinlobbywindow.h"
#include "settingswindow.h"
#include "userlist.h"
#include "chatbox.h"
#include <gamewindow.h>
#include <gameclient.h>
#include <gameserver.h>

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    static const int MainMenuIndex = 0;
    static const int LobbyIndex = 1;

    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    JoinLobbyWindow *jlw = nullptr;
    SettingsWindow *sw = nullptr;
    GameWindow *gw = nullptr;

    GameClient *client = nullptr;
    GameServer *server = nullptr;
    QString generateLobbyCode();
    QString getHostIPAddress();

    Userlist* userlist = nullptr;
    Chatbox* chatbox = nullptr;

    bool host = false;
    bool m_ready = false;

    void switchToLobby();
    void switchToMenu();

private slots:
    // Main Menu
    void createLobbyPressed();
    void joinLobbyPressed();
    void joinedLobby();
    void settingsPressed();
    // Lobby
    void backFromLobbyPressed();
    void chatSendPressed();
    void readyTogglePressed();
    void startGamePressed();
    // Game
    void gameWindowClosed();
};
#endif // MAINWINDOW_H
