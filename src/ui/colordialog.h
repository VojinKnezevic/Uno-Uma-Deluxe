#ifndef COLORDIALOG_H
#define COLORDIALOG_H

#include <QObject>
#include <QDialog>

#include <gamewindow.h>

namespace Ui{
class ColorDialog;
}

class ColorDialog : public QDialog {
    Q_OBJECT

public:
    explicit ColorDialog(QWidget* parent = nullptr, Qt::WindowFlags f = Qt::WindowFlags());
    ~ColorDialog();

private:
    Ui::ColorDialog *ui;
    GameWindow* gw;

private slots:
    void redPressed();
    void bluePressed();
    void yellowPressed();
    void greenPressed();

signals:
    void select(const QString& color);

};

#endif // COLORDIALOG_H
