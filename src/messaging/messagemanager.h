#ifndef QMLXMPP_MESSAGEMANAGER_H
#define QMLXMPP_MESSAGEMANAGER_H

#include <QObject>
#include <QHash>

#include "types.h"
#include "conversationmodel.h"
#include "message.h"

class QXmppClient;
class QXmppMessage;

class MessageManager : public QObject
{
    Q_OBJECT

public:
    explicit MessageManager(QXmppClient *client, QObject *parent = nullptr);
    ~MessageManager() override;

public Q_SLOTS:
    void sendMessage(const QString &to, const QString &body);
    void sendMessage(const QString &to, const QString &body, QmlXmpp::MessageType type);
    void sendChatState(const QString &to, const QString &state);

    ConversationModel* getConversation(const QString &jid);
    void clearConversation(const QString &jid);
    void clearAllConversations();

Q_SIGNALS:
    void messageReceived(Message *message);
    void messageSent(Message *message);
    void messageDelivered(const QString &id);
    void messageRead(const QString &id);
    void chatStateReceived(const QString &jid, const QString &state);

private Q_SLOTS:
    void onMessageReceived(const QXmppMessage &xmppMessage);

private:
    Message* createMessage(const QXmppMessage &xmppMessage, bool outgoing);
    QString bareJid(const QString &jid) const;

    QXmppClient *m_client;
    QHash<QString, ConversationModel*> m_conversations;
};

#endif // QMLXMPP_MESSAGEMANAGER_H
