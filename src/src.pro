TEMPLATE = lib
CONFIG  += plugin c++17
CONFIG  -= app_bundle
QT      += core qml quick network xml

TARGET = qmlxmppplugin
# Adds the platform-appropriate debug suffix (e.g. "d" on Windows) so
# Debug and Release builds of the plugin never clash with each other.
TARGET = $$qtLibraryTarget($$TARGET)

uri = QmlXmpp

# ---------------------------------------------------------------------
# Debug / Release / "Release with debug symbols"
# ---------------------------------------------------------------------
CONFIG += debug_and_release

CONFIG(release, debug|release) {
    # Optimized build that still keeps debug symbols, i.e. qmake's
    # equivalent of CMake's RelWithDebInfo: MSVC emits a .pdb next to
    # the dll, gcc/clang keep -g and split the symbols out separately.
    CONFIG += force_debug_info
    unix:!macx: CONFIG += separate_debug_info
}

DESTDIR = $$OUT_PWD/../QmlXmpp

# ---------------------------------------------------------------------
# Optional features (mirrors WITH_OMEMO / WITH_CALL in CMakeLists.txt)
# ---------------------------------------------------------------------
# Plain variables (not CONFIG features) so a command-line override such
# as "qmake WITH_OMEMO=0" isn't re-added by the CONFIG+= below it.
isEmpty(WITH_OMEMO): WITH_OMEMO = 1
isEmpty(WITH_CALL): WITH_CALL = 0

equals(WITH_OMEMO, 1): CONFIG += with_omemo
equals(WITH_CALL, 1): CONFIG += with_call

INCLUDEPATH += \
    $$PWD \
    $$PWD/core \
    $$PWD/roster \
    $$PWD/presence \
    $$PWD/messaging \
    $$PWD/muc \
    $$PWD/vcard \
    $$PWD/transfer \
    $$PWD/archive

HEADERS += \
    plugin.h \
    types.h \
    core/xmppclient.h \
    roster/rostermanager.h \
    roster/rostermodel.h \
    roster/rosteritem.h \
    presence/presencemanager.h \
    messaging/messagemanager.h \
    messaging/conversationmodel.h \
    messaging/message.h \
    muc/mucmanager.h \
    muc/room.h \
    muc/roommodel.h \
    muc/roomparticipantmodel.h \
    vcard/vcardmanager.h \
    vcard/vcard.h \
    transfer/filetransfermanager.h \
    transfer/transfer.h \
    transfer/transfermodel.h \
    archive/archivemanager.h

SOURCES += \
    plugin.cpp \
    core/xmppclient.cpp \
    roster/rostermanager.cpp \
    roster/rostermodel.cpp \
    roster/rosteritem.cpp \
    presence/presencemanager.cpp \
    messaging/messagemanager.cpp \
    messaging/conversationmodel.cpp \
    messaging/message.cpp \
    muc/mucmanager.cpp \
    muc/room.cpp \
    muc/roommodel.cpp \
    muc/roomparticipantmodel.cpp \
    vcard/vcardmanager.cpp \
    vcard/vcard.cpp \
    transfer/filetransfermanager.cpp \
    transfer/transfer.cpp \
    transfer/transfermodel.cpp \
    archive/archivemanager.cpp

with_omemo {
    DEFINES += WITH_OMEMO
    INCLUDEPATH += $$PWD/crypto
    HEADERS += crypto/omemomanager.h
    SOURCES += crypto/omemomanager.cpp
}

with_call {
    DEFINES += WITH_CALL
    INCLUDEPATH += $$PWD/call
    HEADERS += call/callmanager.h call/call.h
    SOURCES += call/callmanager.cpp call/call.cpp

    CONFIG += link_pkgconfig
    PKGCONFIG += gstreamer-1.0
}

# ---------------------------------------------------------------------
# QXmpp
# ---------------------------------------------------------------------
# Prefer pkg-config; if QXmpp doesn't ship a .pc file on this system,
# point qmake at it directly: qmake QXMPP_PREFIX=/path/to/qxmpp
packagesExist(QXmppQt6) {
    CONFIG += link_pkgconfig
    PKGCONFIG += QXmppQt6
} else:packagesExist(qxmpp) {
    CONFIG += link_pkgconfig
    PKGCONFIG += qxmpp
} else {
    isEmpty(QXMPP_PREFIX): QXMPP_PREFIX = $$(QXMPP_PREFIX)
    !isEmpty(QXMPP_PREFIX) {
        INCLUDEPATH += $$QXMPP_PREFIX/include/QXmppQt6
        LIBS        += -L$$QXMPP_PREFIX/lib -lQXmppQt6
    } else {
        warning("QXmpp was not found via pkg-config. Pass its location with: qmake QXMPP_PREFIX=/path/to/qxmpp")
    }
}

# ---------------------------------------------------------------------
# qmldir (CMake's qt_add_qml_module generates this automatically; for
# the qmake build we ship it ourselves and copy it next to the plugin)
# ---------------------------------------------------------------------
DISTFILES += qmldir

copy_qmldir.target = $$DESTDIR/qmldir
copy_qmldir.depends = $$PWD/qmldir
copy_qmldir.commands = \
    -$(MKDIR) \"$$shell_path($$DESTDIR)\" $$escape_expand(\\n\\t) \
    $(COPY_FILE) \"$$shell_path($$PWD/qmldir)\" \"$$shell_path($$DESTDIR/qmldir)\"
QMAKE_EXTRA_TARGETS += copy_qmldir
PRE_TARGETDEPS += $$copy_qmldir.target
