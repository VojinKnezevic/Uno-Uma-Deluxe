#include "chatinput.h"
#include <QKeyEvent>

void ChatInput::keyPressEvent(QKeyEvent *event)
{
    if ((event->key() == Qt::Key_Enter) || (event->key() == Qt::Key_Return)){
        emit enterPressed();
    }
    else{
        QLineEdit::keyPressEvent(event);
    }
}
