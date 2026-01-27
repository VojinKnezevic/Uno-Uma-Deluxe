#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "joinlobbywindow.h"
#include "settingswindow.h"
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
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    JoinLobbyWindow *jlw = nullptr;
    SettingsWindow *sw = nullptr;

private slots:
    void createLobbyPressed();
    void joinLobbyPressed();
    void settingsPressed();
};
#endif // MAINWINDOW_H
