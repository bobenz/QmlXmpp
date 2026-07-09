#ifndef QMLXMPP_MUCMANAGER_H
#define QMLXMPP_MUCMANAGER_H

#include <QObject>
#include <QHash>

#include "room.h"
#include "roommodel.h"

class QXmppClient;
class QXmppMucManager;
class QXmppMucRoom;

class MucManager : public QObject
{
    Q_OBJECT

    Q_PROPERTY(RoomModel* rooms READ rooms CONSTANT)

public:
    explicit MucManager(QXmppClient *client, QObject *parent = nullptr);
    ~MucManager() override;

    RoomModel* rooms() const;

public Q_SLOTS:
    Room* joinRoom(const QString &roomJid, const QString &nickname);
    Room* joinRoom(const QString &roomJid, const QString &nickname, const QString &password);
    void leaveRoom(const QString &roomJid);
    Room* getRoom(const QString &roomJid) const;

Q_SIGNALS:
    void roomJoined(Room *room);
    void roomLeft(const QString &roomJid);
    void invitationReceived(const QString &roomJid, const QString &inviter, const QString &reason);

private Q_SLOTS:
    void onInvitationReceived(const QString &roomJid, const QString &inviter, const QString &reason);

private:
    QXmppClient *m_client;
    QXmppMucManager *m_mucManager;
    RoomModel *m_roomModel;
    QHash<QString, Room*> m_rooms;
};

#endif // QMLXMPP_MUCMANAGER_H
