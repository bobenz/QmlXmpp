#include "room.h"
#include "roomparticipantmodel.h"
#include "messaging/conversationmodel.h"
#include "messaging/message.h"

#include <QXmppMucManager.h>
#include <QXmppMessage.h>

Room::Room(QXmppMucRoom *mucRoom, QObject *parent)
    : QObject(parent)
    , m_mucRoom(mucRoom)
    , m_participants(new RoomParticipantModel(this))
    , m_messages(new ConversationModel(mucRoom->jid(), this))
    , m_joined(false)
{
    connect(m_mucRoom, &QXmppMucRoom::joined, this, &Room::onJoined);
    connect(m_mucRoom, &QXmppMucRoom::left, this, &Room::onLeft);
    connect(m_mucRoom, &QXmppMucRoom::subjectChanged, this, &Room::onSubjectChanged);
    connect(m_mucRoom, &QXmppMucRoom::participantAdded, this, &Room::onParticipantAdded);
    connect(m_mucRoom, &QXmppMucRoom::participantRemoved, this, &Room::onParticipantRemoved);

    connect(m_mucRoom, &QXmppMucRoom::messageReceived, this,
        [this](const QXmppMessage &message) {
            if (message.body().isEmpty())
                return;

            auto *msg = new Message();
            msg->setId(message.id());
            msg->setFrom(message.from());
            msg->setTo(message.to());
            msg->setBody(message.body());
            msg->setType(QmlXmpp::MessageType::GroupChat);
            msg->setOutgoing(false);

            if (message.stamp().isValid()) {
                msg->setTimestamp(message.stamp());
            } else {
                msg->setTimestamp(QDateTime::currentDateTimeUtc());
            }

            // Check if this is our own message (echo)
            QString senderNick = message.from().split('/').last();
            if (senderNick == m_mucRoom->nickName()) {
                msg->setOutgoing(true);
            }

            m_messages->addMessage(msg);
            Q_EMIT messageReceived(message.from(), message.body());
        }
    );

    // Extract room name from JID
    m_name = mucRoom->jid().split('@').first();
}

Room::~Room()
{
}

QString Room::jid() const
{
    return m_mucRoom->jid();
}

QString Room::name() const
{
    return m_name;
}

QString Room::subject() const
{
    return m_mucRoom->subject();
}

QString Room::nickname() const
{
    return m_mucRoom->nickName();
}

bool Room::isJoined() const
{
    return m_joined;
}

RoomParticipantModel* Room::participants() const
{
    return m_participants;
}

ConversationModel* Room::messages() const
{
    return m_messages;
}

QXmppMucRoom* Room::mucRoom() const
{
    return m_mucRoom;
}

void Room::sendMessage(const QString &body)
{
    if (!m_joined || body.isEmpty())
        return;

    m_mucRoom->sendMessage(body);
}

void Room::setSubject(const QString &subject)
{
    if (!m_joined)
        return;

    m_mucRoom->setSubject(subject);
}

void Room::invite(const QString &jid, const QString &reason)
{
    if (!m_joined)
        return;

    m_mucRoom->sendInvitation(jid, reason);
}

void Room::kick(const QString &nickname, const QString &reason)
{
    if (!m_joined)
        return;

    m_mucRoom->kick(nickname, reason);
}

void Room::ban(const QString &jid, const QString &reason)
{
    if (!m_joined)
        return;

    m_mucRoom->ban(jid, reason);
}

void Room::leave()
{
    m_mucRoom->leave();
}

bool Room::join()
{
    return m_mucRoom->join();
}

void Room::onJoined()
{
    m_joined = true;
    Q_EMIT joinedChanged();

    // Populate participants
    m_participants->clear();
    const QStringList participants = m_mucRoom->participants();
    for (const QString &participantJid : participants) {
        onParticipantAdded(participantJid);
    }
}

void Room::onLeft()
{
    m_joined = false;
    m_participants->clear();
    Q_EMIT joinedChanged();
}

void Room::onSubjectChanged(const QString &subject)
{
    Q_UNUSED(subject)
    Q_EMIT subjectChanged();
}

void Room::onParticipantAdded(const QString &jid)
{
    QXmppPresence presence = m_mucRoom->participantPresence(jid);

    RoomParticipantModel::Participant participant;
    participant.jid = jid;
    participant.nickname = jid.split('/').last();

    // Get MUC item info
    QXmppMucItem mucItem = presence.mucItem();
    participant.realJid = mucItem.jid();

    // Map affiliation
    switch (mucItem.affiliation()) {
    case QXmppMucItem::OwnerAffiliation:
        participant.affiliation = QmlXmpp::Affiliation::Owner;
        break;
    case QXmppMucItem::AdminAffiliation:
        participant.affiliation = QmlXmpp::Affiliation::Admin;
        break;
    case QXmppMucItem::MemberAffiliation:
        participant.affiliation = QmlXmpp::Affiliation::Member;
        break;
    case QXmppMucItem::OutcastAffiliation:
        participant.affiliation = QmlXmpp::Affiliation::Outcast;
        break;
    default:
        participant.affiliation = QmlXmpp::Affiliation::None;
        break;
    }

    // Map role
    switch (mucItem.role()) {
    case QXmppMucItem::ModeratorRole:
        participant.role = QmlXmpp::Role::Moderator;
        break;
    case QXmppMucItem::ParticipantRole:
        participant.role = QmlXmpp::Role::Participant;
        break;
    case QXmppMucItem::VisitorRole:
        participant.role = QmlXmpp::Role::Visitor;
        break;
    default:
        participant.role = QmlXmpp::Role::None;
        break;
    }

    // Map presence status
    if (presence.type() == QXmppPresence::Unavailable) {
        participant.status = QmlXmpp::PresenceStatus::Offline;
    } else {
        switch (presence.availableStatusType()) {
        case QXmppPresence::Online:
            participant.status = QmlXmpp::PresenceStatus::Online;
            break;
        case QXmppPresence::Away:
            participant.status = QmlXmpp::PresenceStatus::Away;
            break;
        case QXmppPresence::DND:
            participant.status = QmlXmpp::PresenceStatus::DoNotDisturb;
            break;
        case QXmppPresence::XA:
            participant.status = QmlXmpp::PresenceStatus::ExtendedAway;
            break;
        default:
            participant.status = QmlXmpp::PresenceStatus::Online;
            break;
        }
    }

    participant.statusText = presence.statusText();

    m_participants->addParticipant(participant);
    Q_EMIT participantJoined(participant.nickname);
}

void Room::onParticipantRemoved(const QString &jid)
{
    QString nickname = jid.split('/').last();
    m_participants->removeParticipant(jid);
    Q_EMIT participantLeft(nickname);
}
