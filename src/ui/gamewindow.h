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
    QString selectedColor();
    void setSelectedColor(QString &color);

private:
    Ui::GameWindow *ui;
    QString m_selectedColor;

protected:
    void closeEvent(QCloseEvent *event) override;

public slots:
    void colorChanged(QString &color);
    void pileIntialization(QString cardType, QString color, int value);

signals:
    void closed();
};

#endif // GAMEWINDOW_H
