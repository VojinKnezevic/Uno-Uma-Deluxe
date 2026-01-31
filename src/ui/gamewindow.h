#ifndef GAMEWINDOW_H
#define GAMEWINDOW_H

#include"../client/hand.h"
#include"cardrenderer.h"
#include"../common/pile.h"
#include"../common/deck.h"
#include"../common/card.h"
#include <QDialog>
#include <QMainWindow>

namespace Ui {
class GameWindow;
}

class GameWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit GameWindow(QWidget *parent = nullptr);
    ~GameWindow();

private:
    Ui::GameWindow *ui;

signals:

public slots:


private slots:

};

#endif // GAMEWINDOW_H
