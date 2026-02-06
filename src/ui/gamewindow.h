#ifndef GAMEWINDOW_H
#define GAMEWINDOW_H

#include"../client/hand.h"
#include"../client/gameclient.h"
#include"cardrenderer.h"
#include"../common/pile.h"
#include"../common/deck.h"
#include"../common/card.h"
#include"../common/gamestate.h"
#include <chatbox.h>
#include <QDialog>
#include <QMainWindow>
#include <QGraphicsScene>
#include <QLabel>
#include <QGraphicsView>
#include <QMap>
#include <cardrenderer.h>

namespace Ui {
class GameWindow;
}

class GameWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit GameWindow(QVector<QString> playerNames, QVector<int> playerAvatars, int mainIndex, GameClient* client, bool isHost, QWidget *parent = nullptr);
    ~GameWindow();
    void openColorDialog();
    void setSelectedColor(const QString &color);
    QString getSelectedColor();
    void setMainPlayerIndex(int index);
    void changePileIcon(CardRenderer* cardRend);
    void onUnoCalled();
private:
    Ui::GameWindow *ui;

    GameClient* m_client;
    Chatbox* chatbox = nullptr;
    bool m_isHost;
    bool m_gameEndedByServer = false;
    QMap<QString, int> m_usernameToUISlot;

    QString selectedColor;
    int currentPlayer=-1;
    void mapPlayersToUI();
    int mainPlayerIndex;
    QVector<int> playerAvatarsVec;
    QVector<QString> playerNamesVec;
    QVector<QLabel*> playerNameLabels;
    QVector<QLabel*> playerAvatarLabels;
    QVector<QGraphicsView*> playerViews;
    QVector<QGraphicsScene*> players;
    void setUpUIPointers();
protected:
    void closeEvent(QCloseEvent *event) override;

public slots:
    void colorSelected(const QString &color);
    void pileInitialization(QString cardType, QString color, int value);
    void selectedCard(CardRenderer *cardRend);
    void drawCardPressed();
    void chatSendPressed();
    void leavePressed();
    void addCard(int playerIndex, QString cardType, QString color, int value);
    void cardPlayed(int playerIndex, int cardIndex);
    void newTurn(int currIndex);
    void onGameStateChanged(const GameState& state);
    void onGameEnded(quint8 winnerId);

signals:
    void closed();
    void addCardSignal(CardRenderer *cardRend, quint8 index);
    void removeCardSignal(CardRenderer *cardRend);
};

#endif // GAMEWINDOW_H
