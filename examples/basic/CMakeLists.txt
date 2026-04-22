cmake_minimum_required(VERSION 3.16)
project(QmlXmppExample LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Quick Qml QuickDialogs2)

qt_add_executable(qmlxmpp_example
    main.cpp
)

qt_add_qml_module(qmlxmpp_example
    URI QmlXmppExample
    VERSION 1.0
    QML_FILES
        main.qml
        LoginPage.qml
        RosterPage.qml
        ChatPage.qml
        RoomsPage.qml
        RoomChatPage.qml
        TransfersPage.qml
)

target_link_libraries(qmlxmpp_example PRIVATE
    Qt6::Core
    Qt6::Quick
    Qt6::Qml
)

# Set QML import path to find our plugin
set_target_properties(qmlxmpp_example PROPERTIES
    QT_QML_IMPORT_PATH "${CMAKE_BINARY_DIR}"
)
