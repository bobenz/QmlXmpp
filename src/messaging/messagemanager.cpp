#include "messagemanager.h"
#include "conversationmodel.h"
#include "message.h"

#include <QXmppClient.h>
#include <QXmppMessage.h>
#include <QUuid>

MessageManager::MessageManager(QXmppClient *client, QObject *parent)
    : QObject(parent)
    , m_client(client)
{
    connect(m_client, &QXmppClient::messageReceived, this, &MessageManager::onMessageReceived);
}

MessageManager::~MessageManager()
{
    qDeleteAll(m_conversations);
}

void MessageManager::sendMessage(const QString &to, const QString &body)
{
    sendMessage(to, body, QmlXmpp::MessageType::Chat);
}

void MessageManager::sendMessage(const QString &to, const QString &body, QmlXmpp::MessageType type)
{
    QXmppMessage xmppMessage;
    xmppMessage.setTo(to);
    xmppMessage.setBody(body);
    xmppMessage.setId(QUuid::createUuid().toString(QUuid::WithoutBraces));
    xmppMessage.setStamp(QDateTime::currentDateTimeUtc());

    // Request delivery receipt
    xmppMessage.setReceiptRequested(true);

    switch (type) {
    case QmlXmpp::MessageType::Chat:
        xmppMessage.setType(QXmppMessage::Chat);
        break;
    case QmlXmpp::MessageType::GroupChat:
        xmppMessage.setType(QXmppMessage::GroupChat);
        break;
    case QmlXmpp::MessageType::Headline:
        xmppMessage.setType(QXmppMessage::Headline);
        break;
    case QmlXmpp::MessageType::Normal:
        xmppMessage.setType(QXmppMessage::Normal);
        break;
    case QmlXmpp::MessageType::Error:
        xmppMessage.setType(QXmppMessage::Error);
        break;
    }

    m_client->sendPacket(xmppMessage);

    // Create local message object
    Message *message = createMessage(xmppMessage, true);
    message->setFrom(m_client->configuration().jid());

    // Add to conversation
    ConversationModel *conversation = getConversation(bareJid(to));
    conversation->addMessage(message);

    Q_EMIT messageSent(message);
}

void MessageManager::sendChatState(const QString &to, const QString &state)
{
    QXmppMessage xmppMessage;
    xmppMessage.setTo(to);
    xmppMessage.setType(QXmppMessage::Chat);

    if (state == "composing") {
        xmppMessage.setState(QXmppMessage::Composing);
    } else if (state == "paused") {
        xmppMessage.setState(QXmppMessage::Paused);
    } else if (state == "active") {
        xmppMessage.setState(QXmppMessage::Active);
    } else if (state == "inactive") {
        xmppMessage.setState(QXmppMessage::Inactive);
    } else if (state == "gone") {
        xmppMessage.setState(QXmppMessage::Gone);
    }

    m_client->sendPacket(xmppMessage);
}

ConversationModel* MessageManager::getConversation(const QString &jid)
{
    QString bareJid = this->bareJid(jid);

    if (!m_conversations.contains(bareJid)) {
        m_conversations.insert(bareJid, new ConversationModel(bareJid, this));
    }

    return m_conversations.value(bareJid);
}

void MessageManager::clearConversation(const QString &jid)
{
    QString bareJid = this->bareJid(jid);

    if (m_conversations.contains(bareJid)) {
        m_conversations.value(bareJid)->clear();
    }
}

void MessageManager::clearAllConversations()
{
    for (ConversationModel *conversation : m_conversations) {
        conversation->clear();
    }
}

void MessageManager::onMessageReceived(const QXmppMessage &xmppMessage)
{
    // Handle chat state notifications
    if (xmppMessage.state() != QXmppMessage::None && xmppMessage.body().isEmpty()) {
        QString state;
        switch (xmppMessage.state()) {
        case QXmppMessage::Active:
            state = "active";
            break;
        case QXmppMessage::Composing:
            state = "composing";
            break;
        case QXmppMessage::Paused:
            state = "paused";
            break;
        case QXmppMessage::Inactive:
            state = "inactive";
            break;
        case QXmppMessage::Gone:
            state = "gone";
            break;
        default:
            break;
        }

        if (!state.isEmpty()) {
            Q_EMIT chatStateReceived(bareJid(xmppMessage.from()), state);
        }
        return;
    }

    // Handle delivery receipts
    if (!xmppMessage.receiptId().isEmpty()) {
        // This is a delivery receipt
        QString receiptId = xmppMessage.receiptId();

        // Find the message in conversations
        for (ConversationModel *conversation : m_conversations) {
            Message *msg = conversation->getMessage(receiptId);
            if (msg) {
                msg->setDelivered(true);
                Q_EMIT messageDelivered(receiptId);
                break;
            }
        }
        return;
    }

    // Skip empty messages
    if (xmppMessage.body().isEmpty())
        return;

    // Create message object
    Message *message = createMessage(xmppMessage, false);

    // Add to conversation
    QString conversationJid = bareJid(xmppMessage.from());
    if (xmppMessage.type() == QXmppMessage::GroupChat) {
        // For group chat, use the room JID
        conversationJid = bareJid(xmppMessage.from());
    }

    ConversationModel *conversation = getConversation(conversationJid);
    conversation->addMessage(message);

    // Send delivery receipt if requested
    if (xmppMessage.isReceiptRequested()) {
        QXmppMessage receipt;
        receipt.setTo(xmppMessage.from());
        receipt.setReceiptId(xmppMessage.id());
        m_client->sendPacket(receipt);
    }

    Q_EMIT messageReceived(message);
}

Message* MessageManager::createMessage(const QXmppMessage &xmppMessage, bool outgoing)
{
    auto *message = new Message();

    message->setId(xmppMessage.id());
    message->setFrom(xmppMessage.from());
    message->setTo(xmppMessage.to());
    message->setBody(xmppMessage.body());
    message->setSubject(xmppMessage.subject());
    message->setOutgoing(outgoing);

    // Set timestamp
    if (xmppMessage.stamp().isValid()) {
        message->setTimestamp(xmppMessage.stamp());
    } else {
        message->setTimestamp(QDateTime::currentDateTimeUtc());
    }

    // Set message type
    switch (xmppMessage.type()) {
    case QXmppMessage::Chat:
        message->setType(QmlXmpp::MessageType::Chat);
        break;
    case QXmppMessage::GroupChat:
        message->setType(QmlXmpp::MessageType::GroupChat);
        break;
    case QXmppMessage::Headline:
        message->setType(QmlXmpp::MessageType::Headline);
        break;
    case QXmppMessage::Normal:
        message->setType(QmlXmpp::MessageType::Normal);
        break;
    case QXmppMessage::Error:
        message->setType(QmlXmpp::MessageType::Error);
        break;
    }

    return message;
}

QString MessageManager::bareJid(const QString &jid) const
{
    int slashIndex = jid.indexOf('/');
    if (slashIndex > 0) {
        return jid.left(slashIndex);
    }
    return jid;
}
