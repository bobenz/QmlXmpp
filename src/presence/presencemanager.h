#ifndef QMLXMPP_PRESENCEMANAGER_H
#define QMLXMPP_PRESENCEMANAGER_H

#include <QObject>
#include "types.h"

class QXmppClient;

class PresenceManager : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QmlXmpp::PresenceStatus status READ status WRITE setStatus NOTIFY statusChanged)
    Q_PROPERTY(QString statusText READ statusText WRITE setStatusText NOTIFY statusTextChanged)
    Q_PROPERTY(int priority READ priority WRITE setPriority NOTIFY priorityChanged)

public:
    explicit PresenceManager(QXmppClient *client, QObject *parent = nullptr);

    QmlXmpp::PresenceStatus status() const;
    QString statusText() const;
    int priority() const;

    void setStatus(QmlXmpp::PresenceStatus status);
    void setStatusText(const QString &text);
    void setPriority(int priority);

public Q_SLOTS:
    void setPresence(QmlXmpp::PresenceStatus status, const QString &statusText = QString());
    void setOnline(const QString &statusText = QString());
    void setAway(const QString &statusText = QString());
    void setDoNotDisturb(const QString &statusText = QString());
    void setExtendedAway(const QString &statusText = QString());
    void setInvisible();

Q_SIGNALS:
    void statusChanged();
    void statusTextChanged();
    void priorityChanged();
    void presenceReceived(const QString &jid, QmlXmpp::PresenceStatus status, const QString &statusText);

private:
    void sendPresence();

    QXmppClient *m_client;
    QmlXmpp::PresenceStatus m_status;
    QString m_statusText;
    int m_priority;
};

#endif // QMLXMPP_PRESENCEMANAGER_H
