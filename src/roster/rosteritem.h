#ifndef QMLXMPP_ROSTERITEM_H
#define QMLXMPP_ROSTERITEM_H

#include <QObject>
#include <QString>
#include <QStringList>
#include <QUrl>

#include "types.h"

class RosterItem : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QString jid READ jid CONSTANT)
    Q_PROPERTY(QString name READ name NOTIFY nameChanged)
    Q_PROPERTY(QStringList groups READ groups NOTIFY groupsChanged)
    Q_PROPERTY(QmlXmpp::SubscriptionType subscription READ subscription NOTIFY subscriptionChanged)
    Q_PROPERTY(QmlXmpp::PresenceStatus presenceStatus READ presenceStatus NOTIFY presenceStatusChanged)
    Q_PROPERTY(QString statusText READ statusText NOTIFY statusTextChanged)
    Q_PROPERTY(QUrl avatarUrl READ avatarUrl NOTIFY avatarUrlChanged)
    Q_PROPERTY(bool available READ isAvailable NOTIFY presenceStatusChanged)

public:
    explicit RosterItem(QObject *parent = nullptr);
    explicit RosterItem(const QString &jid, QObject *parent = nullptr);

    QString jid() const;
    QString name() const;
    QStringList groups() const;
    QmlXmpp::SubscriptionType subscription() const;
    QmlXmpp::PresenceStatus presenceStatus() const;
    QString statusText() const;
    QUrl avatarUrl() const;
    bool isAvailable() const;

    // Setters for internal use
    void setName(const QString &name);
    void setGroups(const QStringList &groups);
    void setSubscription(QmlXmpp::SubscriptionType subscription);
    void setPresenceStatus(QmlXmpp::PresenceStatus status);
    void setStatusText(const QString &text);
    void setAvatarUrl(const QUrl &url);

Q_SIGNALS:
    void nameChanged();
    void groupsChanged();
    void subscriptionChanged();
    void presenceStatusChanged();
    void statusTextChanged();
    void avatarUrlChanged();

private:
    QString m_jid;
    QString m_name;
    QStringList m_groups;
    QmlXmpp::SubscriptionType m_subscription;
    QmlXmpp::PresenceStatus m_presenceStatus;
    QString m_statusText;
    QUrl m_avatarUrl;
};

#endif // QMLXMPP_ROSTERITEM_H
