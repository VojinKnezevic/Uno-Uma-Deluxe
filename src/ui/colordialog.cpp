#include "colordialog.h"
#include "ui_colordialog.h"
#include "../common/card.h"
#include "gamewindow.h"
#include <QLabel>
#include <QComboBox>
#include <QPushButton>

ColorDialog::ColorDialog(QWidget* parent) : QDialog(parent)
    , ui(new Ui::ColorDialog){
    ui->setupUi(this);
}

ColorDialog::~ColorDialog()
{
    delete ui;
}
