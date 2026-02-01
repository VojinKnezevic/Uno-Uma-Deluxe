find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Test Network)

# GameClient tests
add_executable(test_gameclient
    test_gameclient.cpp
    ../src/client/gameclient.cpp
    ../src/client/gameclient.h
    ../src/common/chatmessage.cpp
    ../src/common/chatmessage.h
    ../src/common/message.cpp
    ../src/common/message.h
    ../src/common/lobbystate.cpp
    ../src/common/lobbystate.h
)

target_include_directories(test_gameclient PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(test_gameclient PRIVATE
    Qt${QT_VERSION_MAJOR}::Test
    Qt${QT_VERSION_MAJOR}::Network
    Qt${QT_VERSION_MAJOR}::Core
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
)

target_include_directories(test_gameserver PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(test_gameserver PRIVATE
    Qt${QT_VERSION_MAJOR}::Test
    Qt${QT_VERSION_MAJOR}::Network
    Qt${QT_VERSION_MAJOR}::Core
)

enable_testing()
add_test(NAME test_gameclient COMMAND test_gameclient)
add_test(NAME test_gameserver COMMAND test_gameserver)
