#ifndef QMLXMPP_ARCHIVEMANAGER_H
#define QMLXMPP_ARCHIVEMANAGER_H

#include <QObject>
#include <QDateTime>
#include <QList>

class QXmppClient;
class QXmppMamManager;
class QXmppMessage;
class QXmppResultSetReply;
class Message;

class ArchiveManager : public QObject
{
    Q_OBJECT

    Q_PROPERTY(bool available READ isAvailable NOTIFY availableChanged)

public:
    explicit ArchiveManager(QXmppClient *client, QObject *parent = nullptr);
    ~ArchiveManager() override;

    bool isAvailable() const;

public Q_SLOTS:
    void queryArchive(const QString &jid, const QDateTime &start = QDateTime(),
                     const QDateTime &end = QDateTime(), int max = 50);
    void queryArchiveWithId(const QString &jid, const QString &beforeId,
                           const QString &afterId = QString(), int max = 50);
    void queryAllArchive(const QDateTime &start = QDateTime(),
                        const QDateTime &end = QDateTime(), int max = 50);

Q_SIGNALS:
    void availableChanged();
    void messagesReceived(const QString &jid, const QList<Message*> &messages);
    void queryComplete(const QString &queryId, bool complete, const QString &firstId, const QString &lastId);
    void archiveError(const QString &error);

private Q_SLOTS:
    void onArchivedMessageReceived(const QString &queryId, const QXmppMessage &message);
    void onResultsReceived(const QString &queryId, const QXmppResultSetReply &resultSet, bool complete);

private:
    Message* createMessageFromArchive(const QXmppMessage &xmppMessage);

    QXmppClient *m_client;
    QXmppMamManager *m_mamManager;
    bool m_available;

    // Query tracking
    struct QueryInfo {
        QString jid;
        QList<Message*> messages;
    };
    QHash<QString, QueryInfo> m_activeQueries;
};

#endif // QMLXMPP_ARCHIVEMANAGER_H
