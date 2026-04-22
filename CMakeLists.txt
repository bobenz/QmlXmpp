cmake_minimum_required(VERSION 3.16)
project(QmlXmpp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

# Find required packages
find_package(Qt6 REQUIRED COMPONENTS Core Quick Qml)
find_package(QXmpp REQUIRED)

# Optional features
option(WITH_OMEMO "Enable OMEMO encryption support" ON)
option(WITH_CALL "Enable voice/video call support" OFF)

# Source files
set(PLUGIN_SOURCES
    src/plugin.cpp
    src/plugin.h
    src/types.h

    # Core
    src/core/xmppclient.cpp
    src/core/xmppclient.h

    # Roster
    src/roster/rostermanager.cpp
    src/roster/rostermanager.h
    src/roster/rostermodel.cpp
    src/roster/rostermodel.h
    src/roster/rosteritem.cpp
    src/roster/rosteritem.h

    # Presence
    src/presence/presencemanager.cpp
    src/presence/presencemanager.h

    # Messaging
    src/messaging/messagemanager.cpp
    src/messaging/messagemanager.h
    src/messaging/conversationmodel.cpp
    src/messaging/conversationmodel.h
    src/messaging/message.cpp
    src/messaging/message.h

    # MUC (Multi-User Chat)
    src/muc/mucmanager.cpp
    src/muc/mucmanager.h
    src/muc/room.cpp
    src/muc/room.h
    src/muc/roommodel.cpp
    src/muc/roommodel.h
    src/muc/roomparticipantmodel.cpp
    src/muc/roomparticipantmodel.h

    # vCard
    src/vcard/vcardmanager.cpp
    src/vcard/vcardmanager.h
    src/vcard/vcard.cpp
    src/vcard/vcard.h

    # File Transfer
    src/transfer/filetransfermanager.cpp
    src/transfer/filetransfermanager.h
    src/transfer/transfer.cpp
    src/transfer/transfer.h
    src/transfer/transfermodel.cpp
    src/transfer/transfermodel.h

    # Message Archive
    src/archive/archivemanager.cpp
    src/archive/archivemanager.h
)

# Conditional sources for OMEMO
if(WITH_OMEMO)
    list(APPEND PLUGIN_SOURCES
        src/crypto/omemomanager.cpp
        src/crypto/omemomanager.h
    )
endif()

# Conditional sources for calls
if(WITH_CALL)
    list(APPEND PLUGIN_SOURCES
        src/call/callmanager.cpp
        src/call/callmanager.h
        src/call/call.cpp
        src/call/call.h
    )
endif()

# Create the QML module
qt_add_qml_module(qmlxmppplugin
    URI QmlXmpp
    VERSION 1.0
    PLUGIN_TARGET qmlxmppplugin
    CLASS_NAME QmlXmppPlugin
    NO_GENERATE_PLUGIN_SOURCE
    OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/QmlXmpp
    SOURCES ${PLUGIN_SOURCES}
)

# Link libraries
target_link_libraries(qmlxmppplugin PRIVATE
    Qt6::Core
    Qt6::Quick
    Qt6::Qml
    QXmpp::QXmpp
)

# Include directories
target_include_directories(qmlxmppplugin PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core
    ${CMAKE_CURRENT_SOURCE_DIR}/src/roster
    ${CMAKE_CURRENT_SOURCE_DIR}/src/presence
    ${CMAKE_CURRENT_SOURCE_DIR}/src/messaging
    ${CMAKE_CURRENT_SOURCE_DIR}/src/muc
    ${CMAKE_CURRENT_SOURCE_DIR}/src/vcard
    ${CMAKE_CURRENT_SOURCE_DIR}/src/transfer
    ${CMAKE_CURRENT_SOURCE_DIR}/src/archive
)

# OMEMO support
if(WITH_OMEMO)
    target_compile_definitions(qmlxmppplugin PRIVATE WITH_OMEMO)
    target_include_directories(qmlxmppplugin PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src/crypto
    )
endif()

# Voice/Video call support
if(WITH_CALL)
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(GSTREAMER REQUIRED gstreamer-1.0)
    target_include_directories(qmlxmppplugin PRIVATE ${GSTREAMER_INCLUDE_DIRS})
    target_link_libraries(qmlxmppplugin PRIVATE ${GSTREAMER_LIBRARIES})
    target_compile_definitions(qmlxmppplugin PRIVATE WITH_CALL)
    target_include_directories(qmlxmppplugin PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src/call
    )
endif()

# Example application
option(BUILD_EXAMPLES "Build example applications" OFF)
if(BUILD_EXAMPLES)
    add_subdirectory(examples/basic)
endif()
