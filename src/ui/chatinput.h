#ifndef CHATINPUT_H
#define CHATINPUT_H

#include <QLineEdit>
#include <QObject>

class ChatInput : public QLineEdit
{
    Q_OBJECT
public:
    using QLineEdit::QLineEdit;

protected:
    void keyPressEvent(QKeyEvent *event) override;

signals:
    void enterPressed();
};

#endif // CHATINPUT_H
