#ifndef GAMEWINDOW_H
#define GAMEWINDOW_H

#include"../client/hand.h"
#include"cardrenderer.h"
#include"../common/pile.h"
#include"../common/deck.h"
#include"../common/card.h"
#include <chatbox.h>

#include <QDialog>
#include <QMainWindow>
#include <QGraphicsScene>
#include <QLabel>
#include <QGraphicsView>

namespace Ui {
class GameWindow;
}

class GameWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit GameWindow(QWidget *parent = nullptr);
    ~GameWindow();
    void openColorDialog();
    QString selectedColor();
    void setSelectedColor(QString &color);

private:
    Ui::GameWindow *ui;

    Chatbox* chatbox = nullptr;

    QString m_selectedColor;

    QLabel* playerAvatars[4];
    QLabel* playerNames[4];
    QGraphicsView* playerGraphicsViews[4];

    void initPlayerArrays();
    void setupPlayer(int playerIndex, QString username, int avatar);
    void setupPlayer(int playerIndex);

protected:
    void closeEvent(QCloseEvent *event) override;

public slots:
    void colorChanged(QString &color);
    void pileIntialization(QString cardType, QString color, int value);
    void chatSendPressed();
    void leavePressed();

signals:
    void closed();
};

#endif // GAMEWINDOW_H
