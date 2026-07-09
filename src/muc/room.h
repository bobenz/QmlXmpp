#ifndef QMLXMPP_ROOM_H
#define QMLXMPP_ROOM_H

#include <QObject>
#include <QString>

#include "types.h"
#include "roomparticipantmodel.h"
#include "messaging/conversationmodel.h"

class QXmppMucRoom;

class Room : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QString jid READ jid CONSTANT)
    Q_PROPERTY(QString name READ name NOTIFY nameChanged)
    Q_PROPERTY(QString subject READ subject NOTIFY subjectChanged)
    Q_PROPERTY(QString nickname READ nickname NOTIFY nicknameChanged)
    Q_PROPERTY(bool joined READ isJoined NOTIFY joinedChanged)
    Q_PROPERTY(RoomParticipantModel* participants READ participants CONSTANT)
    Q_PROPERTY(ConversationModel* messages READ messages CONSTANT)

public:
    explicit Room(QXmppMucRoom *mucRoom, QObject *parent = nullptr);
    ~Room() override;

    QString jid() const;
    QString name() const;
    QString subject() const;
    QString nickname() const;
    bool isJoined() const;
    RoomParticipantModel* participants() const;
    ConversationModel* messages() const;

    QXmppMucRoom* mucRoom() const;

public Q_SLOTS:
    void sendMessage(const QString &body);
    void setSubject(const QString &subject);
    void invite(const QString &jid, const QString &reason = QString());
    void kick(const QString &nickname, const QString &reason = QString());
    void ban(const QString &jid, const QString &reason = QString());
    void leave();
    bool join();

Q_SIGNALS:
    void nameChanged();
    void subjectChanged();
    void nicknameChanged();
    void joinedChanged();
    void participantJoined(const QString &nickname);
    void participantLeft(const QString &nickname);
    void messageReceived(const QString &from, const QString &body);

private Q_SLOTS:
    void onJoined();
    void onLeft();
    void onSubjectChanged(const QString &subject);
    void onParticipantAdded(const QString &jid);
    void onParticipantRemoved(const QString &jid);

private:
    QXmppMucRoom *m_mucRoom;
    RoomParticipantModel *m_participants;
    ConversationModel *m_messages;
    QString m_name;
    bool m_joined;
};

#endif // QMLXMPP_ROOM_H
