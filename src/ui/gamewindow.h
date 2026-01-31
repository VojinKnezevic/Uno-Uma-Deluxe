#ifndef GAMEWINDOW_H
#define GAMEWINDOW_H

#include"../client/hand.h"
#include"cardrenderer.h"
#include"../common/pile.h"
#include"../common/deck.h"
#include"../common/card.h"
#include <QDialog>
#include <QMainWindow>
#include <QGraphicsScene>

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

private:
    Ui::GameWindow *ui;
    QString m_selectedColor;

signals:

public slots:
    void colorChanged(QString &color);
    void pileIntialization(QString cardType, QString color, int value);
private slots:
};

#endif // GAMEWINDOW_H
