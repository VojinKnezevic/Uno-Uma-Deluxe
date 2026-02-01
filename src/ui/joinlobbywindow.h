#ifndef JOINLOBBYWINDOW_H
#define JOINLOBBYWINDOW_H

#include <QDialog>

QT_BEGIN_NAMESPACE
namespace Ui {
class JoinLobbyWindow;
}
QT_END_NAMESPACE

class JoinLobbyWindow : public QDialog
{
    Q_OBJECT
public:
    JoinLobbyWindow(QWidget *parent = nullptr, Qt::WindowFlags f = Qt::WindowFlags());
    ~JoinLobbyWindow();
    QString getIP() const;
    QString getPassword() const;

private:
    Ui::JoinLobbyWindow *ui;

};

#endif // JOINLOBBYWINDOW_H
