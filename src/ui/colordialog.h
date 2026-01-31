#ifndef COLORDIALOG_H
#define COLORDIALOG_H

#include <QObject>
#include <QDialog>

namespace Ui{
class ColorDialog;
}

class ColorDialog : public QDialog {
    Q_OBJECT

public:
    explicit ColorDialog(QWidget* parent = nullptr);
    ~ColorDialog();

private:
    Ui::ColorDialog *ui;

signals:
    void colorChosen(const QString& color);
};

#endif // COLORDIALOG_H
