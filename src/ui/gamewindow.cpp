#include <gamewindow.h>
#include <ui_gamewindow.h>
#include <colordialog.h>
#include <hand.h>
#include <game.h>
#include <Paths.h>
#include <uiutils.h>
#include <config.h>
#include <QMessageBox>
#include <QDebug>
#include <QCloseEvent>
#include <QResizeEvent>
#include <QGridLayout>
#include <QSet>
#include <cardrenderer.h>
#include <QAudioOutput>
#include <QMediaPlayer>
GameWindow::GameWindow(QVector<QString> playerNames, QVector<int> playerAvatars, int mainIndex, GameClient* client, bool isHost, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::GameWindow)
    , m_client(client)
    , m_isHost(isHost)
    , playerNamesVec(playerNames)
    , playerAvatarsVec(playerAvatars)
    , mainPlayerIndex(mainIndex)
{
    ui->setupUi(this);
    setWindowTitle("Uno Uma Deluxe");

    m_contentWidget = new QWidget();
    m_contentWidget->setFixedSize(1400, 800);

    const auto children = ui->centralWidget->children();
    for (QObject* child : children) {
        if (QWidget* w = qobject_cast<QWidget*>(child)) {
            w->setParent(m_contentWidget);
        }
    }

    QGridLayout* centerLayout = new QGridLayout(ui->centralWidget);
    centerLayout->setContentsMargins(0, 0, 0, 0);
    centerLayout->addWidget(m_contentWidget, 0, 0, Qt::AlignCenter);
    ui->hsMusic->setValue(15);
    musicPlayer = new QMediaPlayer(this);
    musicOutput = new QAudioOutput(this);
    musicPlayer->setAudioOutput(musicOutput);
    musicPlayer->setSource(Paths::gameBackgroundMusic());
    qreal volume = static_cast<qreal>(ui->hsMusic->value()) / 100.0;
    musicOutput->setVolume(volume);
    musicPlayer->play();


    setUpUIPointers();
    mapPlayersToUI();
    QPixmap cardBack(Paths::cardBack());
    QIcon deckIcon(cardBack);
    ui->pbDeck->setIcon(deckIcon);
    ui->pbDeck->setIconSize(ui->pbDeck->size());
    updateBackground();

    ui->lbP1Name->setStyleSheet("color:white");
    ui->lbP2Name->setStyleSheet("color:white");
    ui->lbP3Name->setStyleSheet("color:white");
    ui->lbP4Name->setStyleSheet("color:white");

    connect(ui->pbChatSend, &QPushButton::clicked, this, &GameWindow::chatSendPressed);
    connect(ui->leChatInput, &ChatInput::enterPressed, this, &GameWindow::chatSendPressed);
    connect(ui->pbLeave, &QPushButton::clicked, this, &GameWindow::leavePressed);
    connect(ui->pbUno, &QPushButton::clicked, this, &GameWindow::onUnoCalled);
    connect(ui->pbDeck, &QPushButton::clicked, this, &GameWindow::drawCardPressed);
    connect(ui->hsMusic, &QSlider::valueChanged, this, &GameWindow::onVolumeChanged);
    if (m_client) {
        connect(m_client, &GameClient::gameStateChanged, this, &GameWindow::onGameStateChanged);
        connect(m_client, &GameClient::gameEnded, this, &GameWindow::onGameEnded);
        connect(m_client, &GameClient::chatMessageReceived, this, [this](const QString& sender, const QString& text) {
            if (chatbox) {
                if (sender.isEmpty()) {
                    chatbox->addSysMsg(text);
                } else {
                    chatbox->addMsg(sender, text);
                }
            }
        });
    }

    delete chatbox;

    auto saLayout = dynamic_cast<QVBoxLayout*>(ui->saChat->layout());
    if (saLayout == nullptr) {
        throw;
    }
    chatbox = new Chatbox(saLayout, this);
    if(mainPlayerIndex!=0){
        ui->pbDeck->setDisabled(true);
        ui->lbHighlight->hide();
    }
}

void GameWindow::updateBackground() {
    QPixmap bkgnd(Paths::gameBackground());
    bkgnd = bkgnd.scaled(this->size(), Qt::IgnoreAspectRatio);
    QPalette palette;
    palette.setBrush(QPalette::Window, bkgnd);
    this->setPalette(palette);
}

void GameWindow::resizeEvent(QResizeEvent* event) {
    QMainWindow::resizeEvent(event);
    updateBackground();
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
    dlg->open();

    connect(dlg, &ColorDialog::select, this, &GameWindow::colorSelected);
}

QString GameWindow::getSelectedColor(){
    return this->selectedColor;
}

void GameWindow::setSelectedColor(const QString &color){
    this->selectedColor=color;
}
void GameWindow::closeEvent(QCloseEvent *event)
{
    if (m_gameEndedByServer) {
        event->accept();
        return;
    }

    QMessageBox msg;
    msg.setText("Da li ste sigurni da želite da napustite igru?");
    msg.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
    msg.setDefaultButton(QMessageBox::Yes);
    int ret = msg.exec();

    if (ret == QMessageBox::Yes){
        if (m_client) {
            m_client->leaveGame();
        }
        emit closed();
        event->accept();
    }
    else {
        event->ignore();
    }
}

void GameWindow::colorSelected(const QString &color){
    setSelectedColor(color);
    m_client->selectColor(color);
}

void GameWindow::pileInitialization(QString color, QString cardType, int value){
    Card* card = nullptr;
    Card* newCard = new Card(Card::colorStringToEnum(color),Card::typeStringToEnum(cardType), value);
    CardRenderer* cardRend = new CardRenderer(newCard);
    changePileIcon(cardRend);

    delete cardRend;
}

void GameWindow::chatSendPressed()
{
    QString msg = ui->leChatInput->text();
    if (msg.isEmpty()) return;
    if (m_client) m_client->sendChatMessage(msg);
    ui->leChatInput->clear();
}

void GameWindow::leavePressed()
{
    this->close();
}

void GameWindow::setMainPlayerIndex(int index){
    mainPlayerIndex = index;
}
void GameWindow::mapPlayersToUI(){
    int n = playerNamesVec.size();
    int k = 0;
    for (int j = 0, i = 0; i < n; i++, j++){
        k = (i + mainPlayerIndex) % n;
        playerNameLabels[j]->setText(playerNamesVec[k]);
        UIUtils::setAvatar(playerAvatarLabels[j],playerAvatarsVec[k],128);
        players.append(new Hand());
        m_usernameToUISlot[playerNamesVec[k]] = j;
        if(n==2){
            j++;
        }
    }
    for (int j = 0, i = 0; i < n; i++, j++){
        k = (i + mainPlayerIndex) % n;
        Hand* hand = dynamic_cast<Hand*>(players[k]);
        hand->setPlayerIndex(k);

        playerViews[j]->setScene(players[k]);
        playerViews[j]->setRenderHint(QPainter::Antialiasing);

        hand->setViewWidth(playerViews[j]->width());
        hand->setViewHeight(playerViews[j]->height());

        connect(this,&GameWindow::addCardSignal,hand,&Hand::addCard);
        connect(this,&GameWindow::removeCardSignal,hand,&Hand::removeCard);
        connect(hand,&Hand::selectCard,this,&GameWindow::selectedCard);

        if(n==2){
            j++;
        }
    }

    int usedSlots = (n == 2) ? 4 : n;
    for (int j = usedSlots; j < 4; j++) {
        playerNameLabels[j]->hide();
        playerAvatarLabels[j]->hide();
        playerViews[j]->hide();
    }

    if (n == 2) {
        playerNameLabels[1]->hide();
        playerAvatarLabels[1]->hide();
        playerViews[1]->hide();
        playerNameLabels[3]->hide();
        playerAvatarLabels[3]->hide();
        playerViews[3]->hide();
    }
}

void GameWindow::newTurn(int currIndex){
    currentPlayer = currIndex;
    if(currentPlayer==mainPlayerIndex){
        ui->pbDeck->setDisabled(false);
        ui->lbHighlight->show();
    }
    else{
        ui->pbDeck->setDisabled(true);
        ui->lbHighlight->hide();
    }
}

void GameWindow::addCard(int playerIndex, QString cardType, QString color, int value){
    Card* card = nullptr;

    card = new Card(Card::colorStringToEnum(color),Card::typeStringToEnum(cardType),value);

    CardRenderer* cardRend = new CardRenderer(card);

    if (playerIndex != mainPlayerIndex){
        cardRend->setVisibility(false);
    }

    players[playerIndex]->addItem(cardRend);

    emit addCardSignal(cardRend, playerIndex);

}

void GameWindow::selectedCard(CardRenderer *cardRend){

    if (currentPlayer != mainPlayerIndex){
        return;
    }
    Hand *player = qobject_cast<Hand *>(players[mainPlayerIndex]);
    int handCardIdx = player->getCards().indexOf(cardRend);

    if (!m_client) {
        return;
    }

    Card card = cardRend->getCard();
    QString cardColor = card.colorEnumToString();
    QString chosenColor;

    if (cardColor.compare("Black") == 0) {
        openColorDialog();
    }

    m_client->playCard(handCardIdx);
}

void GameWindow::cardPlayed(int playerIndex, int cardIndex){

        Hand *player = qobject_cast<Hand *>(players[playerIndex]);
        CardRenderer* cardRend = player->getCards().at(cardIndex);
        Card card = cardRend->getCard();
        QString cardColor = card.colorEnumToString();
        if(playerIndex == mainPlayerIndex && cardColor.compare("Black") == 0){
            openColorDialog();
        }

        changePileIcon(cardRend);

        emit removeCardSignal(cardRend);
}

void GameWindow::changePileIcon(CardRenderer* cardRend){
    Card* card = new Card(cardRend->getCard());
    QString cardImage = cardRend->getImage(card);

    QPixmap pixmapPile(cardImage);
    QIcon pbPileIcon(pixmapPile);
    ui->pbPile->setIcon(pbPileIcon);
    ui->pbPile->setIconSize(ui->pbPile->size());
}

void GameWindow::setUpUIPointers(){
    playerNameLabels.append(ui->lbP1Name);
    playerNameLabels.append(ui->lbP2Name);
    playerNameLabels.append(ui->lbP3Name);
    playerNameLabels.append(ui->lbP4Name);
    playerAvatarLabels.append(ui->lbP1Avatar);
    playerAvatarLabels.append(ui->lbP2Avatar);
    playerAvatarLabels.append(ui->lbP3Avatar);
    playerAvatarLabels.append(ui->lbP4Avatar);
    playerViews.append(ui->gvPlayer1);
    playerViews.append(ui->gvPlayer2);
    playerViews.append(ui->gvPlayer3);
    playerViews.append(ui->gvPlayer4);
}

void GameWindow::onUnoCalled(){
    if (m_client) {
        m_client->callUno();
    }
}

void GameWindow::drawCardPressed(){
    if (m_client) {
        m_client->drawCard();
    }
}

void GameWindow::onGameStateChanged(const GameState& state) {
    for (int i = 0; i < players.size(); ++i) {
        Hand* hand = qobject_cast<Hand*>(players[i]);
        if (hand) {
            hand->clearCards();
        }
    }

    for (const PlayerGameInfo& playerInfo : state.players) {
        int playerIndex = -1;
        for (int i = 0; i < playerNamesVec.size(); ++i) {
            if (playerNamesVec[i] == playerInfo.username) {
                playerIndex = i;
                break;
            }
        }

        if (playerIndex == -1) continue;

        if (playerIndex == mainPlayerIndex && !playerInfo.hand.isEmpty()) {
            for (const Card& card : playerInfo.hand) {
                Card cardCopy = card;
                QString color = cardCopy.colorEnumToString();
                QString type = cardCopy.typeEnumToString();
                int value = cardCopy.numberValue();
                addCard(playerIndex, type, color, value);
            }
        } else {
            for (int i = 0; i < playerInfo.numCards; ++i) {
                addCard(playerIndex, "Regular", "Black", 0);
            }
        }
    }

    if (!state.topColor.isEmpty()) {
        Card topCardCopy = state.topCard;
        QString topColor = state.topColor;
        QString topType = topCardCopy.typeEnumToString();
        int topValue = topCardCopy.numberValue();
        pileInitialization(topColor, topType, topValue);
    }

    int currentPlayerIndex = -1;
    for (const PlayerGameInfo& playerInfo : state.players) {
        if (playerInfo.id == state.currentPlayerId) {
            for (int i = 0; i < playerNamesVec.size(); ++i) {
                if (playerNamesVec[i] == playerInfo.username) {
                    currentPlayerIndex = i;
                    break;
                }
            }
            break;
        }
    }

    if (currentPlayerIndex != -1) {
        newTurn(currentPlayerIndex);
    }

    QSet<QString> activeUsernames;
    for (const PlayerGameInfo& playerInfo : state.players)
        activeUsernames.insert(playerInfo.username);

    for (const QString& username : playerNamesVec) {
        if (!activeUsernames.contains(username) && m_usernameToUISlot.contains(username)) {
            int slot = m_usernameToUISlot[username];
            playerNameLabels[slot]->hide();
            playerAvatarLabels[slot]->hide();
            playerViews[slot]->hide();
        }
    }
}

void GameWindow::onVolumeChanged(int value){
    if (musicOutput)
    {
        qreal volume = static_cast<qreal>(value) / 100.0;
        musicOutput->setVolume(volume);
    }
}

void GameWindow::onGameEnded(quint8 winnerId) {
    m_gameEndedByServer = true;
    QMessageBox::information(this, "Igra zavrsena", "Igra zavrsena");
    emit closed();
    this->close();
}
