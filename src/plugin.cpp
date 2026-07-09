#include "plugin.h"
#include "types.h"

#include "core/xmppclient.h"
#include "roster/rostermanager.h"
#include "roster/rostermodel.h"
#include "roster/rosteritem.h"
#include "presence/presencemanager.h"
#include "messaging/messagemanager.h"
#include "messaging/conversationmodel.h"
#include "messaging/message.h"
#include "muc/mucmanager.h"
#include "muc/room.h"
#include "muc/roommodel.h"
#include "muc/roomparticipantmodel.h"
#include "vcard/vcardmanager.h"
#include "vcard/vcard.h"
#include "transfer/filetransfermanager.h"
#include "transfer/transfer.h"
#include "transfer/transfermodel.h"
#include "archive/archivemanager.h"

#ifdef WITH_OMEMO
#include "crypto/omemomanager.h"
#endif

#ifdef WITH_CALL
#include "call/callmanager.h"
#include "call/call.h"
#endif

#include <QtQml>

void QmlXmppPlugin::registerTypes(const char *uri)
{
    Q_ASSERT(uri == QLatin1String("QmlXmpp"));

    // Register namespace for enums
    qmlRegisterUncreatableMetaObject(
        QmlXmpp::staticMetaObject,
        uri, 1, 0,
        "QmlXmpp",
        "Access to enums only"
    );

    // Core - XmppClient as singleton
    qmlRegisterSingletonType<XmppClient>(uri, 1, 0, "XmppClient",
        [](QQmlEngine *engine, QJSEngine *scriptEngine) -> QObject * {
            Q_UNUSED(engine)
            Q_UNUSED(scriptEngine)
            return XmppClient::instance();
        }
    );

    // Roster types
    qmlRegisterUncreatableType<RosterManager>(uri, 1, 0, "RosterManager",
        "RosterManager is accessed via XmppClient.roster");
    qmlRegisterUncreatableType<RosterModel>(uri, 1, 0, "RosterModel",
        "RosterModel is accessed via XmppClient.roster.model");
    qmlRegisterUncreatableType<RosterItem>(uri, 1, 0, "RosterItem",
        "RosterItem is a data type");

    // Presence types
    qmlRegisterUncreatableType<PresenceManager>(uri, 1, 0, "PresenceManager",
        "PresenceManager is accessed via XmppClient.presence");

    // Messaging types
    qmlRegisterUncreatableType<MessageManager>(uri, 1, 0, "MessageManager",
        "MessageManager is accessed via XmppClient.messages");
    qmlRegisterUncreatableType<ConversationModel>(uri, 1, 0, "ConversationModel",
        "ConversationModel is accessed via MessageManager.getConversation()");
    qmlRegisterUncreatableType<Message>(uri, 1, 0, "XmppMessage",
        "XmppMessage is a data type");

    // MUC types
    qmlRegisterUncreatableType<MucManager>(uri, 1, 0, "MucManager",
        "MucManager is accessed via XmppClient.muc");
    qmlRegisterUncreatableType<Room>(uri, 1, 0, "MucRoom",
        "MucRoom is obtained from MucManager");
    qmlRegisterUncreatableType<RoomModel>(uri, 1, 0, "RoomModel",
        "RoomModel is accessed via XmppClient.muc.rooms");
    qmlRegisterUncreatableType<RoomParticipantModel>(uri, 1, 0, "RoomParticipantModel",
        "RoomParticipantModel is accessed via MucRoom.participants");

    // vCard types
    qmlRegisterUncreatableType<VCardManager>(uri, 1, 0, "VCardManager",
        "VCardManager is accessed via XmppClient.vcard");
    qmlRegisterType<VCard>(uri, 1, 0, "VCard");

    // File transfer types
    qmlRegisterUncreatableType<FileTransferManager>(uri, 1, 0, "FileTransferManager",
        "FileTransferManager is accessed via XmppClient.transfers");
    qmlRegisterUncreatableType<Transfer>(uri, 1, 0, "FileTransfer",
        "FileTransfer is obtained from FileTransferManager");
    qmlRegisterUncreatableType<TransferModel>(uri, 1, 0, "TransferModel",
        "TransferModel is accessed via XmppClient.transfers.activeTransfers");

    // Archive types
    qmlRegisterUncreatableType<ArchiveManager>(uri, 1, 0, "ArchiveManager",
        "ArchiveManager is accessed via XmppClient.archive");

#ifdef WITH_OMEMO
    qmlRegisterUncreatableType<OmemoManager>(uri, 1, 0, "OmemoManager",
        "OmemoManager is accessed via XmppClient.omemo");
#endif

#ifdef WITH_CALL
    qmlRegisterUncreatableType<CallManager>(uri, 1, 0, "CallManager",
        "CallManager is accessed via XmppClient.calls");
    qmlRegisterUncreatableType<Call>(uri, 1, 0, "XmppCall",
        "XmppCall is obtained from CallManager");
#endif
}
