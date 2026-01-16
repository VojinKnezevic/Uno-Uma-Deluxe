#ifndef NETWORKCONFIG_H
#define NETWORKCONFIG_H

#include <QtGlobal>

namespace NetworkConfig {
    constexpr quint16 PORT = 7777;
    constexpr quint16 DISCOVERY_PORT = 7778;
    constexpr int TIMEOUT_MS = 30000;
    constexpr int HEARTBEAT_INTERVAL_MS = 10000;
    constexpr int MAX_PLAYERS = 4;
    constexpr int MAX_USERNAME_LENGTH = 20;
    constexpr int MAX_PASSWORD_LENGTH = 32;
    constexpr int MAX_CHAT_LENGTH = 256;
}

#endif
