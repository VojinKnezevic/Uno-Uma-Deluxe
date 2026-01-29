#include "settingswindow.h"
#include "ui_settingswindow.h"
#include "../client/config.h"
#include <QComboBox>

SettingsWindow::SettingsWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SettingsWindow)
{
    ui->setupUi(this);
    this->setWindowTitle("Ime i avatar");

    connect(this, &QDialog::accepted, this, &SettingsWindow::saveData);
    connect(ui->cbAvatar, &QComboBox::currentIndexChanged, this, &SettingsWindow::avatarChanged);
    avatarChanged();

    Config& conf = Config::getConfig();
    ui->leName->setText(conf.mUsername);
    ui->cbAvatar->setCurrentIndex(conf.mAvatar);
}

SettingsWindow::~SettingsWindow()
{
    delete ui;
}

void SettingsWindow::saveData()
{
    Config& conf = Config::getConfig();
    conf.mUsername = ui->leName->text();
    conf.mAvatar = ui->cbAvatar->currentIndex();
}

void SettingsWindow::avatarChanged(){
    QString avatarPath = QString("../../resources/avatars/avatar%0.png").arg(ui->cbAvatar->currentIndex());
    QPixmap avatarPixmap(avatarPath);
    if (avatarPixmap.isNull()){
        avatarPath = QString("../../resources/avatars/avatar0.png");
        avatarPixmap.load(avatarPath);
    }
    ui->lbAvatar->setPixmap(avatarPixmap.scaledToWidth(64));
}
