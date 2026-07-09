#include "archivemanager.h"
#include "messaging/message.h"

#include <QXmppClient.h>
#include <QXmppMamManager.h>
#include <QXmppMessage.h>
#include <QXmppResultSet.h>

ArchiveManager::ArchiveManager(QXmppClient *client, QObject *parent)
    : QObject(parent)
    , m_client(client)
    , m_mamManager(new QXmppMamManager())
    , m_available(false)
{
    m_client->addExtension(m_mamManager);

    connect(m_mamManager, &QXmppMamManager::archivedMessageReceived,
            this, &ArchiveManager::onArchivedMessageReceived);
    connect(m_mamManager, &QXmppMamManager::resultsRecieved,
            this, &ArchiveManager::onResultsReceived);

    // Check availability after connection
    connect(m_client, &QXmppClient::connected, this, [this]() {
        // MAM availability is usually discovered via service discovery
        // For now, assume available if connected
        m_available = true;
        Q_EMIT availableChanged();
    });

    connect(m_client, &QXmppClient::disconnected, this, [this]() {
        m_available = false;
        Q_EMIT availableChanged();
    });
}

ArchiveManager::~ArchiveManager()
{
    // Clean up pending queries
    for (auto &query : m_activeQueries) {
        qDeleteAll(query.messages);
    }
}

bool ArchiveManager::isAvailable() const
{
    return m_available;
}

void ArchiveManager::queryArchive(const QString &jid, const QDateTime &start,
                                 const QDateTime &end, int max)
{
    if (!m_available)
        return;

    QXmppResultSetQuery resultSet;
    resultSet.setMax(max);

    QString queryId = m_mamManager->retrieveArchivedMessages(QString(), QString(), jid,
                                                             start, end, resultSet);

    if (!queryId.isEmpty()) {
        QueryInfo info;
        info.jid = jid;
        m_activeQueries.insert(queryId, info);
    }
}

void ArchiveManager::queryArchiveWithId(const QString &jid, const QString &beforeId,
                                       const QString &afterId, int max)
{
    if (!m_available)
        return;

    QXmppResultSetQuery resultSet;
    resultSet.setMax(max);
    if (!beforeId.isEmpty()) {
        resultSet.setBefore(beforeId);
    }
    if (!afterId.isEmpty()) {
        resultSet.setAfter(afterId);
    }

    QString queryId = m_mamManager->retrieveArchivedMessages(QString(), QString(), jid,
                                                             QDateTime(), QDateTime(), resultSet);

    if (!queryId.isEmpty()) {
        QueryInfo info;
        info.jid = jid;
        m_activeQueries.insert(queryId, info);
    }
}

void ArchiveManager::queryAllArchive(const QDateTime &start, const QDateTime &end, int max)
{
    queryArchive(QString(), start, end, max);
}

void ArchiveManager::onArchivedMessageReceived(const QString &queryId, const QXmppMessage &message)
{
    if (!m_activeQueries.contains(queryId))
        return;

    Message *msg = createMessageFromArchive(message);
    m_activeQueries[queryId].messages.append(msg);
}

void ArchiveManager::onResultsReceived(const QString &queryId, const QXmppResultSetReply &resultSet, bool complete)
{
    if (!m_activeQueries.contains(queryId))
        return;

    QueryInfo info = m_activeQueries.take(queryId);

    // Emit the collected messages
    Q_EMIT messagesReceived(info.jid, info.messages);

    // Emit query completion
    Q_EMIT queryComplete(queryId, complete, resultSet.first(), resultSet.last());

    // Note: The messages are now owned by the receiver
    // They should not be deleted here
}

Message* ArchiveManager::createMessageFromArchive(const QXmppMessage &xmppMessage)
{
    auto *message = new Message();

    message->setId(xmppMessage.id());
    message->setFrom(xmppMessage.from());
    message->setTo(xmppMessage.to());
    message->setBody(xmppMessage.body());
    message->setSubject(xmppMessage.subject());

    // Set timestamp from delay stamp (archive messages have delay)
    if (xmppMessage.stamp().isValid()) {
        message->setTimestamp(xmppMessage.stamp());
    }

    // Determine if outgoing based on from/to and our JID
    // This is a simplified check - real implementation would compare with our JID
    message->setOutgoing(false);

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
