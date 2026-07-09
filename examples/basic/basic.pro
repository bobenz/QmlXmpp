TEMPLATE = app
TARGET   = qmlxmpp_example
QT      += core qml quick quickdialogs2
CONFIG  += c++17

# ---------------------------------------------------------------------
# Debug / Release / "Release with debug symbols"
# ---------------------------------------------------------------------
CONFIG += debug_and_release

CONFIG(release, debug|release) {
    CONFIG += force_debug_info
    unix:!macx: CONFIG += separate_debug_info
}

SOURCES += main.cpp

RESOURCES += qml.qrc

# Where src/src.pro drops the built QmlXmpp plugin (source-tree anchored,
# see DESTDIR in src/src.pro); picked up by Qt Creator for code completion
# and can be exported at runtime via QML2_IMPORT_PATH.
QML_IMPORT_PATH  += $$PWD/../../QmlXmpp
QML2_IMPORT_PATH += $$PWD/../../QmlXmpp
