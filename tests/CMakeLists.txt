find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Test Network Widgets)

include(FetchContent)

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.8.1
)

FetchContent_MakeAvailable(Catch2)

# GameClient tests
add_executable(test_gameclient
    test_gameclient.cpp
    ../src/client/gameclient.cpp
    ../src/client/gameclient.h
    ../src/client/config.cpp
    ../src/client/config.h
    ../src/common/chatmessage.cpp
    ../src/common/chatmessage.h
    ../src/common/message.cpp
    ../src/common/message.h
    ../src/common/lobbystate.cpp
    ../src/common/lobbystate.h
    ../src/common/gamestate.cpp
    ../src/common/gamestate.h
    ../src/common/card.cpp
    ../src/common/card.h
)

target_include_directories(test_gameclient PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/client
    ${CMAKE_SOURCE_DIR}/src/common
    ${CMAKE_SOURCE_DIR}/src/server
    ${CMAKE_SOURCE_DIR}/src/ui
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(test_gameclient PRIVATE
    Qt${QT_VERSION_MAJOR}::Test
    Qt${QT_VERSION_MAJOR}::Network
    Qt${QT_VERSION_MAJOR}::Core
    Catch2::Catch2WithMain
)

# GameServer tests
add_executable(test_gameserver
    test_gameserver.cpp
    ../src/server/gameserver.cpp
    ../src/server/gameserver.h
    ../src/common/chatmessage.cpp
    ../src/common/chatmessage.h
    ../src/common/message.cpp
    ../src/common/message.h
    ../src/common/lobbystate.cpp
    ../src/common/lobbystate.h
    ../src/common/game.cpp
    ../src/common/game.h
    ../src/common/player.cpp
    ../src/common/player.h
    ../src/common/card.cpp
    ../src/common/card.h
    ../src/common/deck.cpp
    ../src/common/deck.h
    ../src/common/pile.cpp
    ../src/common/pile.h
    ../src/common/setofcards.cpp
    ../src/common/setofcards.h
    ../src/common/gamestate.cpp
    ../src/common/gamestate.h
    ../src/client/hand.cpp
    ../src/client/hand.h
    ../src/ui/cardrenderer.cpp
    ../src/ui/cardrenderer.h
)

target_include_directories(test_gameserver PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/client
    ${CMAKE_SOURCE_DIR}/src/common
    ${CMAKE_SOURCE_DIR}/src/server
    ${CMAKE_SOURCE_DIR}/src/ui
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(test_gameserver PRIVATE
    Qt${QT_VERSION_MAJOR}::Test
    Qt${QT_VERSION_MAJOR}::Network
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Widgets
    Catch2::Catch2WithMain
)

# Message tests
add_executable(test_message
    test_message.cpp
    ../src/common/message.cpp
    ../src/common/message.h
)
target_include_directories(test_message PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/common
    ${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_libraries(test_message PRIVATE
    Qt${QT_VERSION_MAJOR}::Test
    Qt${QT_VERSION_MAJOR}::Core
    Catch2::Catch2WithMain
)

# LobbyState tests
add_executable(test_lobbystate
    test_lobbystate.cpp
    ../src/common/lobbystate.cpp
    ../src/common/lobbystate.h
)
target_include_directories(test_lobbystate PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/common
    ${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_libraries(test_lobbystate PRIVATE
    Qt${QT_VERSION_MAJOR}::Test
    Qt${QT_VERSION_MAJOR}::Core
    Catch2::Catch2WithMain
)

# GameState tests
add_executable(test_gamestate
    test_gamestate.cpp
    ../src/common/gamestate.cpp
    ../src/common/gamestate.h
    ../src/common/card.cpp
    ../src/common/card.h
)
target_include_directories(test_gamestate PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/common
    ${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_libraries(test_gamestate PRIVATE
    Qt${QT_VERSION_MAJOR}::Test
    Qt${QT_VERSION_MAJOR}::Core
    Catch2::Catch2WithMain
)

# SetOfCards tests
add_executable(test_setofcards
    test_setofcards.cpp
    ../src/common/setofcards.cpp
    ../src/common/setofcards.h
    ../src/common/card.cpp
    ../src/common/card.h
)
target_include_directories(test_setofcards PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/common
    ${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_libraries(test_setofcards PRIVATE
    Qt${QT_VERSION_MAJOR}::Test
    Qt${QT_VERSION_MAJOR}::Core
    Catch2::Catch2WithMain
)

# Game tests
add_executable(test_game
    test_game.cpp
    ../src/common/game.cpp
    ../src/common/game.h
    ../src/server/gameserver.cpp
    ../src/server/gameserver.h
    ../src/common/chatmessage.cpp
    ../src/common/chatmessage.h
    ../src/common/message.cpp
    ../src/common/message.h
    ../src/common/lobbystate.cpp
    ../src/common/lobbystate.h
    ../src/common/player.cpp
    ../src/common/player.h
    ../src/common/card.cpp
    ../src/common/card.h
    ../src/common/deck.cpp
    ../src/common/deck.h
    ../src/common/pile.cpp
    ../src/common/pile.h
    ../src/common/setofcards.cpp
    ../src/common/setofcards.h
    ../src/common/gamestate.cpp
    ../src/common/gamestate.h
    ../src/client/hand.cpp
    ../src/client/hand.h
    ../src/ui/cardrenderer.cpp
    ../src/ui/cardrenderer.h
)
target_include_directories(test_game PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/client
    ${CMAKE_SOURCE_DIR}/src/common
    ${CMAKE_SOURCE_DIR}/src/server
    ${CMAKE_SOURCE_DIR}/src/ui
    ${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_libraries(test_game PRIVATE
    Qt${QT_VERSION_MAJOR}::Test
    Qt${QT_VERSION_MAJOR}::Network
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Widgets
    Catch2::Catch2WithMain
)

# Card tests
add_executable(test_card
    test_card.cpp
    ../src/common/card.cpp
    ../src/common/card.h
)
target_include_directories(test_card PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/common
    ${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_libraries(test_card PRIVATE
    Qt${QT_VERSION_MAJOR}::Test
    Qt${QT_VERSION_MAJOR}::Core
    Catch2::Catch2WithMain
)
# Player tests
add_executable(test_player
    test_player.cpp
    ../src/common/player.cpp
    ../src/common/player.h
    ../src/server/gameserver.cpp
    ../src/server/gameserver.h
    ../src/common/chatmessage.cpp
    ../src/common/chatmessage.h
    ../src/common/message.cpp
    ../src/common/message.h
    ../src/common/lobbystate.cpp
    ../src/common/lobbystate.h
    ../src/common/game.cpp
    ../src/common/game.h
    ../src/common/player.cpp
    ../src/common/player.h
    ../src/common/card.cpp
    ../src/common/card.h
    ../src/common/deck.cpp
    ../src/common/deck.h
    ../src/common/pile.cpp
    ../src/common/pile.h
    ../src/common/setofcards.cpp
    ../src/common/setofcards.h
    ../src/common/gamestate.cpp
    ../src/common/gamestate.h
    ../src/client/hand.cpp
    ../src/client/hand.h
    ../src/ui/cardrenderer.cpp
    ../src/ui/cardrenderer.h
)
target_include_directories(test_player PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/client
    ${CMAKE_SOURCE_DIR}/src/common
    ${CMAKE_SOURCE_DIR}/src/server
    ${CMAKE_SOURCE_DIR}/src/ui
    ${CMAKE_CURRENT_SOURCE_DIR}

)
target_link_libraries(test_player PRIVATE
    Qt${QT_VERSION_MAJOR}::Test
    Qt${QT_VERSION_MAJOR}::Network
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Widgets
    Catch2::Catch2WithMain
)
# Pile tests
add_executable(test_pile
    test_pile.cpp
    ../src/common/pile.cpp
    ../src/common/pile.h
    ../src/server/gameserver.cpp
    ../src/server/gameserver.h
    ../src/common/chatmessage.cpp
    ../src/common/chatmessage.h
    ../src/common/message.cpp
    ../src/common/message.h
    ../src/common/lobbystate.cpp
    ../src/common/lobbystate.h
    ../src/common/game.cpp
    ../src/common/game.h
    ../src/common/player.cpp
    ../src/common/player.h
    ../src/common/card.cpp
    ../src/common/card.h
    ../src/common/deck.cpp
    ../src/common/deck.h
    ../src/common/pile.cpp
    ../src/common/pile.h
    ../src/common/setofcards.cpp
    ../src/common/setofcards.h
    ../src/common/gamestate.cpp
    ../src/common/gamestate.h
    ../src/client/hand.cpp
    ../src/client/hand.h
    ../src/ui/cardrenderer.cpp
    ../src/ui/cardrenderer.h
)
target_include_directories(test_pile PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/client
    ${CMAKE_SOURCE_DIR}/src/common
    ${CMAKE_SOURCE_DIR}/src/server
    ${CMAKE_SOURCE_DIR}/src/ui
    ${CMAKE_CURRENT_SOURCE_DIR}

)
target_link_libraries(test_pile PRIVATE
    Qt${QT_VERSION_MAJOR}::Test
    Qt${QT_VERSION_MAJOR}::Network
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Widgets
    Catch2::Catch2WithMain
)
enable_testing()
add_test(NAME test_gameclient COMMAND test_gameclient)
add_test(NAME test_gameserver COMMAND test_gameserver)
add_test(NAME test_message COMMAND test_message)
add_test(NAME test_lobbystate COMMAND test_lobbystate)
add_test(NAME test_gamestate COMMAND test_gamestate)
add_test(NAME test_setofcards COMMAND test_setofcards)
add_test(NAME test_game COMMAND test_game)
add_test(NAME test_card COMMAND test_card)
