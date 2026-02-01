#include "settingswindow.h"
#include "ui_settingswindow.h"
#include "../client/config.h"
#include <QComboBox>
#include <uiutils.h>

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
    UIUtils::setAvatar(ui->lbAvatar, ui->cbAvatar->currentIndex(), 128);
}
