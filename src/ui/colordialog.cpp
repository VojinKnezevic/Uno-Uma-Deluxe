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

    connect(this,&ColorDialog::colorChosen,gw,&GameWindow::colorChanged);
    connect(ui->pbChoose,&QPushButton::clicked,this,[=](){
        QString color = ui->cbColor->currentText().toLower();
        emit colorChosen(color);
        this->close();
    });
}

ColorDialog::~ColorDialog()
{
    delete ui;
}
