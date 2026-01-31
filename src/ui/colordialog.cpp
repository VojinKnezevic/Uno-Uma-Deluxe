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
    GameWindow *gw = dynamic_cast<GameWindow *>(parent);

    connect(ui->pbChoose,&QPushButton::clicked,this,[=](){
        QString color = ui->cbColor->currentText().toLower();
        gw->setSelectedColor(color);
        accept();
    });
}

ColorDialog::~ColorDialog()
{
    delete ui;
}
