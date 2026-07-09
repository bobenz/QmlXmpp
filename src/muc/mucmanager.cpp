#include "mucmanager.h"
#include "room.h"
#include "roommodel.h"

#include <QXmppClient.h>
#include <QXmppMucManager.h>

MucManager::MucManager(QXmppClient *client, QObject *parent)
    : QObject(parent)
    , m_client(client)
    , m_mucManager(new QXmppMucManager())
    , m_roomModel(new RoomModel(this))
{
    m_client->addExtension(m_mucManager);

    connect(m_mucManager, &QXmppMucManager::invitationReceived,
            this, &MucManager::onInvitationReceived);
}

MucManager::~MucManager()
{
    qDeleteAll(m_rooms);
}

RoomModel* MucManager::rooms() const
{
    return m_roomModel;
}

Room* MucManager::joinRoom(const QString &roomJid, const QString &nickname)
{
    return joinRoom(roomJid, nickname, QString());
}

Room* MucManager::joinRoom(const QString &roomJid, const QString &nickname, const QString &password)
{
    // Check if already in this room
    if (m_rooms.contains(roomJid)) {
        Room *existingRoom = m_rooms.value(roomJid);
        if (!existingRoom->isJoined()) {
            existingRoom->join();
        }
        return existingRoom;
    }

    // Create or get QXmppMucRoom
    QXmppMucRoom *mucRoom = m_mucManager->addRoom(roomJid);
    if (!mucRoom)
        return nullptr;

    mucRoom->setNickName(nickname);
    if (!password.isEmpty()) {
        mucRoom->setPassword(password);
    }

    // Create our Room wrapper
    Room *room = new Room(mucRoom, this);
    m_rooms.insert(roomJid, room);
    m_roomModel->addRoom(room);

    // Connect to joined signal
    connect(room, &Room::joinedChanged, this, [this, room]() {
        if (room->isJoined()) {
            Q_EMIT roomJoined(room);
        }
    });

    // Join the room
    room->join();

    return room;
}

void MucManager::leaveRoom(const QString &roomJid)
{
    if (!m_rooms.contains(roomJid))
        return;

    Room *room = m_rooms.value(roomJid);
    room->leave();

    m_roomModel->removeRoom(roomJid);
    m_rooms.remove(roomJid);

    Q_EMIT roomLeft(roomJid);

    room->deleteLater();
}

Room* MucManager::getRoom(const QString &roomJid) const
{
    return m_rooms.value(roomJid, nullptr);
}

void MucManager::onInvitationReceived(const QString &roomJid, const QString &inviter, const QString &reason)
{
    Q_EMIT invitationReceived(roomJid, inviter, reason);
}
