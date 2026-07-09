#include "rosteritem.h"

RosterItem::RosterItem(QObject *parent)
    : QObject(parent)
    , m_subscription(QmlXmpp::SubscriptionType::None)
    , m_presenceStatus(QmlXmpp::PresenceStatus::Offline)
{
}

RosterItem::RosterItem(const QString &jid, QObject *parent)
    : QObject(parent)
    , m_jid(jid)
    , m_subscription(QmlXmpp::SubscriptionType::None)
    , m_presenceStatus(QmlXmpp::PresenceStatus::Offline)
{
}

QString RosterItem::jid() const
{
    return m_jid;
}

QString RosterItem::name() const
{
    return m_name.isEmpty() ? m_jid : m_name;
}

QStringList RosterItem::groups() const
{
    return m_groups;
}

QmlXmpp::SubscriptionType RosterItem::subscription() const
{
    return m_subscription;
}

QmlXmpp::PresenceStatus RosterItem::presenceStatus() const
{
    return m_presenceStatus;
}

QString RosterItem::statusText() const
{
    return m_statusText;
}

QUrl RosterItem::avatarUrl() const
{
    return m_avatarUrl;
}

bool RosterItem::isAvailable() const
{
    return m_presenceStatus != QmlXmpp::PresenceStatus::Offline &&
           m_presenceStatus != QmlXmpp::PresenceStatus::Invisible;
}

void RosterItem::setName(const QString &name)
{
    if (m_name != name) {
        m_name = name;
        Q_EMIT nameChanged();
    }
}

void RosterItem::setGroups(const QStringList &groups)
{
    if (m_groups != groups) {
        m_groups = groups;
        Q_EMIT groupsChanged();
    }
}

void RosterItem::setSubscription(QmlXmpp::SubscriptionType subscription)
{
    if (m_subscription != subscription) {
        m_subscription = subscription;
        Q_EMIT subscriptionChanged();
    }
}

void RosterItem::setPresenceStatus(QmlXmpp::PresenceStatus status)
{
    if (m_presenceStatus != status) {
        m_presenceStatus = status;
        Q_EMIT presenceStatusChanged();
    }
}

void RosterItem::setStatusText(const QString &text)
{
    if (m_statusText != text) {
        m_statusText = text;
        Q_EMIT statusTextChanged();
    }
}

void RosterItem::setAvatarUrl(const QUrl &url)
{
    if (m_avatarUrl != url) {
        m_avatarUrl = url;
        Q_EMIT avatarUrlChanged();
    }
}
