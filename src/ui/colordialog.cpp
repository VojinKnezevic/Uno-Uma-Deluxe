#include "colordialog.h"
#include "ui_colordialog.h"
#include "../common/card.h"
#include "gamewindow.h"
#include <QLabel>
#include <QComboBox>
#include <QPushButton>

ColorDialog::ColorDialog(QWidget* parent, Qt::WindowFlags f)
    : QDialog(parent, f)
    , ui(new Ui::ColorDialog)
{
    Qt::WindowFlags flags = windowFlags();
    Qt::WindowFlags closeFlag = Qt::WindowCloseButtonHint;
    flags = flags & (~closeFlag);
    setWindowFlags(flags);
    setWindowTitle("Izaberite boju!");

    ui->setupUi(this);

    gw = dynamic_cast<GameWindow *>(parent);

    connect(ui->pbRed, &QPushButton::clicked, this, &ColorDialog::redPressed);
    connect(ui->pbBlue, &QPushButton::clicked, this, &ColorDialog::bluePressed);
    connect(ui->pbYellow, &QPushButton::clicked, this, &ColorDialog::yellowPressed);
    connect(ui->pbGreen, &QPushButton::clicked, this, &ColorDialog::greenPressed);
}

ColorDialog::~ColorDialog()
{
    delete ui;
}

void ColorDialog::redPressed()
{
    QString str("Red");
    emit select(str);
    accept();
}

void ColorDialog::bluePressed()
{
    QString str("Blue");
    emit select(str);
    accept();
}

void ColorDialog::yellowPressed()
{
    QString str("Yellow");
    emit select(str);
    accept();
}

void ColorDialog::greenPressed()
{
    QString str("Green");
    emit select(str);
    accept();
}
