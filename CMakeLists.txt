cmake_minimum_required(VERSION 3.16)

project(uno-uma-deluxe VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Network)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Network)

set(COMMON_SOURCES
    src/common/chatmessage.cpp
    src/common/chatmessage.h
    src/common/lobbystate.cpp
    src/common/lobbystate.h
    src/common/message.cpp
    src/common/message.h
    src/common/messagetype.h
    src/common/networkconfig.h
    src/common/card.cpp
    src/common/card.h
    src/common/deck.cpp
    src/common/deck.h
    src/common/pile.cpp
    src/common/pile.h
    src/common/player.cpp
    src/common/player.h
    src/common/setofcards.cpp
    src/common/setofcards.h
    src/common/game.cpp
    src/common/game.h
    src/common/gamestate.cpp
    src/common/gamestate.h
)

set(SERVER_SOURCES
    src/server/gameserver.cpp
    src/server/gameserver.h
)

set(CLIENT_SOURCES
    src/client/gameclient.cpp
    src/client/gameclient.h
)

set(PROJECT_SOURCES
    src/client/main.cpp
    src/client/config.cpp
    src/client/config.h
    src/ui/mainwindow.cpp
    src/ui/mainwindow.h
    src/ui/mainwindow.ui
    src/ui/joinlobbywindow.cpp
    src/ui/joinlobbywindow.h
    src/ui/joinlobbywindow.ui
    src/ui/settingswindow.cpp
    src/ui/settingswindow.h
    src/ui/settingswindow.ui
    src/ui/userlist.h
    src/ui/userlist.cpp
    src/ui/uiutils.h
    src/ui/uiutils.cpp
    src/ui/chatbox.h
    src/ui/chatbox.cpp
    src/ui/chatinput.h
    src/ui/chatinput.cpp
    src/ui/gamewindow.h
    src/ui/gamewindow.cpp
    src/ui/gamewindow.ui
    src/ui/cardrenderer.cpp
    src/ui/cardrenderer.h
    src/client/hand.cpp
    src/client/hand.h
    src/ui/colordialog.ui
    src/ui/colordialog.cpp
    src/ui/colordialog.h
)

include_directories(
    src/client
    src/common
    src/server
    src/ui
)

include_directories(
    src/client
    src/common
    src/server
    src/ui
)

include_directories(
    src/client
    src/common
    src/server
    src/ui
)

set(APP_RESOURCES resources/resources.qrc)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(uno-uma-deluxe
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        ${COMMON_SOURCES}
        ${SERVER_SOURCES}
        src/common/Paths.h
        ${CLIENT_SOURCES}
        ${APP_RESOURCES}
    )
else()
    if(ANDROID)
        add_library(uno-uma-deluxe SHARED
            ${PROJECT_SOURCES}
            ${COMMON_SOURCES}
            ${SERVER_SOURCES}
            ${CLIENT_SOURCES}
            ${APP_RESOURCES}
        )
    else()
        add_executable(uno-uma-deluxe
            ${PROJECT_SOURCES}
            ${COMMON_SOURCES}
            ${SERVER_SOURCES}
            ${CLIENT_SOURCES}
            ${APP_RESOURCES}
        )
    endif()
endif()

target_link_libraries(uno-uma-deluxe PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Network
)

if(WIN32)
    set(ICON_PATH "${CMAKE_CURRENT_SOURCE_DIR}/resources/misc/icon.ico")
    configure_file(
        ${CMAKE_CURRENT_SOURCE_DIR}/resources/misc/app_icon.rc.in
        ${CMAKE_CURRENT_BINARY_DIR}/app_icon.rc
        @ONLY
    )
    add_library(app_icon_rc OBJECT ${CMAKE_CURRENT_BINARY_DIR}/app_icon.rc)
    set_target_properties(app_icon_rc PROPERTIES
        AUTOMOC OFF
        AUTOUIC OFF
        AUTORCC OFF
        INCLUDE_DIRECTORIES ""
    )
    target_link_libraries(uno-uma-deluxe PRIVATE app_icon_rc)
endif()

if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.uno-uma-deluxe)
endif()

set_target_properties(uno-uma-deluxe PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS uno-uma-deluxe
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(uno-uma-deluxe)
endif()

add_subdirectory(tests)
