#ifndef QMLXMPP_TYPES_H
#define QMLXMPP_TYPES_H

#include <QObject>
#include <QtQml/qqml.h>

namespace QmlXmpp {

Q_NAMESPACE
QML_ELEMENT

enum class ConnectionState {
    Disconnected,
    Connecting,
    Connected
};
Q_ENUM_NS(ConnectionState)

enum class PresenceStatus {
    Online,
    Away,
    Chat,
    DoNotDisturb,
    ExtendedAway,
    Invisible,
    Offline
};
Q_ENUM_NS(PresenceStatus)

enum class MessageType {
    Chat,
    GroupChat,
    Error,
    Headline,
    Normal
};
Q_ENUM_NS(MessageType)

enum class SubscriptionType {
    None,
    From,
    To,
    Both
};
Q_ENUM_NS(SubscriptionType)

enum class TransferState {
    Pending,
    Accepted,
    InProgress,
    Completed,
    Failed,
    Cancelled
};
Q_ENUM_NS(TransferState)

enum class TransferDirection {
    Incoming,
    Outgoing
};
Q_ENUM_NS(TransferDirection)

enum class CallState {
    Idle,
    Ringing,
    Connecting,
    Active,
    Ended
};
Q_ENUM_NS(CallState)

enum class Affiliation {
    None,
    Outcast,
    Member,
    Admin,
    Owner
};
Q_ENUM_NS(Affiliation)

enum class Role {
    None,
    Visitor,
    Participant,
    Moderator
};
Q_ENUM_NS(Role)

} // namespace QmlXmpp

#endif // QMLXMPP_TYPES_H
