#include "settingswindow.h"
#include "ui_settingswindow.h"
#include "../client/config.h"

SettingsWindow::SettingsWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SettingsWindow)
{
    ui->setupUi(this);
    this->setWindowTitle("Ime i avatar");

    connect(this, &QDialog::accepted, this, &SettingsWindow::saveData);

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
