#ifndef MESSAGETYPE_H
#define MESSAGETYPE_H

#include <QtGlobal>

enum class MessageType : quint8 {
    Join,
    JoinResponse,
    Leave,

    LobbyStateUpdate,
    ChatMessage,
    ReadyToggle,
    StartGame,

    GameAction,
    GameStateUpdate,
    PlayCard,
    SelectColor,
    DrawCard,
    CallUno,
    LeaveGame,
    GameStarted,
    GameEnded
};

enum class JoinResult : quint8 {
    Success,
    LobbyFull,
    WrongPassword,
    UsernameTaken
};

#endif
