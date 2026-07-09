#include "presencemanager.h"

#include <QXmppClient.h>
#include <QXmppPresence.h>

PresenceManager::PresenceManager(QXmppClient *client, QObject *parent)
    : QObject(parent)
    , m_client(client)
    , m_status(QmlXmpp::PresenceStatus::Offline)
    , m_priority(0)
{
    // Listen for incoming presence
    connect(m_client, &QXmppClient::presenceReceived, this,
        [this](const QXmppPresence &presence) {
            QmlXmpp::PresenceStatus status = QmlXmpp::PresenceStatus::Offline;

            if (presence.type() == QXmppPresence::Unavailable) {
                status = QmlXmpp::PresenceStatus::Offline;
            } else {
                switch (presence.availableStatusType()) {
                case QXmppPresence::Online:
                    status = QmlXmpp::PresenceStatus::Online;
                    break;
                case QXmppPresence::Away:
                    status = QmlXmpp::PresenceStatus::Away;
                    break;
                case QXmppPresence::Chat:
                    status = QmlXmpp::PresenceStatus::Chat;
                    break;
                case QXmppPresence::DND:
                    status = QmlXmpp::PresenceStatus::DoNotDisturb;
                    break;
                case QXmppPresence::XA:
                    status = QmlXmpp::PresenceStatus::ExtendedAway;
                    break;
                case QXmppPresence::Invisible:
                    status = QmlXmpp::PresenceStatus::Invisible;
                    break;
                default:
                    status = QmlXmpp::PresenceStatus::Online;
                    break;
                }
            }

            Q_EMIT presenceReceived(presence.from(), status, presence.statusText());
        }
    );

    // Update local status on connection
    connect(m_client, &QXmppClient::connected, this, [this]() {
        m_status = QmlXmpp::PresenceStatus::Online;
        Q_EMIT statusChanged();
    });

    connect(m_client, &QXmppClient::disconnected, this, [this]() {
        m_status = QmlXmpp::PresenceStatus::Offline;
        Q_EMIT statusChanged();
    });
}

QmlXmpp::PresenceStatus PresenceManager::status() const
{
    return m_status;
}

QString PresenceManager::statusText() const
{
    return m_statusText;
}

int PresenceManager::priority() const
{
    return m_priority;
}

void PresenceManager::setStatus(QmlXmpp::PresenceStatus status)
{
    if (m_status != status) {
        m_status = status;
        sendPresence();
        Q_EMIT statusChanged();
    }
}

void PresenceManager::setStatusText(const QString &text)
{
    if (m_statusText != text) {
        m_statusText = text;
        sendPresence();
        Q_EMIT statusTextChanged();
    }
}

void PresenceManager::setPriority(int priority)
{
    if (m_priority != priority) {
        m_priority = priority;
        sendPresence();
        Q_EMIT priorityChanged();
    }
}

void PresenceManager::setPresence(QmlXmpp::PresenceStatus status, const QString &statusText)
{
    bool changed = false;

    if (m_status != status) {
        m_status = status;
        changed = true;
    }

    if (m_statusText != statusText) {
        m_statusText = statusText;
        changed = true;
    }

    if (changed) {
        sendPresence();
        Q_EMIT statusChanged();
        Q_EMIT statusTextChanged();
    }
}

void PresenceManager::setOnline(const QString &statusText)
{
    setPresence(QmlXmpp::PresenceStatus::Online, statusText);
}

void PresenceManager::setAway(const QString &statusText)
{
    setPresence(QmlXmpp::PresenceStatus::Away, statusText);
}

void PresenceManager::setDoNotDisturb(const QString &statusText)
{
    setPresence(QmlXmpp::PresenceStatus::DoNotDisturb, statusText);
}

void PresenceManager::setExtendedAway(const QString &statusText)
{
    setPresence(QmlXmpp::PresenceStatus::ExtendedAway, statusText);
}

void PresenceManager::setInvisible()
{
    setPresence(QmlXmpp::PresenceStatus::Invisible, QString());
}

void PresenceManager::sendPresence()
{
    if (!m_client->isConnected())
        return;

    QXmppPresence presence;
    presence.setPriority(m_priority);
    presence.setStatusText(m_statusText);

    switch (m_status) {
    case QmlXmpp::PresenceStatus::Online:
        presence.setType(QXmppPresence::Available);
        presence.setAvailableStatusType(QXmppPresence::Online);
        break;
    case QmlXmpp::PresenceStatus::Away:
        presence.setType(QXmppPresence::Available);
        presence.setAvailableStatusType(QXmppPresence::Away);
        break;
    case QmlXmpp::PresenceStatus::Chat:
        presence.setType(QXmppPresence::Available);
        presence.setAvailableStatusType(QXmppPresence::Chat);
        break;
    case QmlXmpp::PresenceStatus::DoNotDisturb:
        presence.setType(QXmppPresence::Available);
        presence.setAvailableStatusType(QXmppPresence::DND);
        break;
    case QmlXmpp::PresenceStatus::ExtendedAway:
        presence.setType(QXmppPresence::Available);
        presence.setAvailableStatusType(QXmppPresence::XA);
        break;
    case QmlXmpp::PresenceStatus::Invisible:
        presence.setType(QXmppPresence::Available);
        presence.setAvailableStatusType(QXmppPresence::Invisible);
        break;
    case QmlXmpp::PresenceStatus::Offline:
        presence.setType(QXmppPresence::Unavailable);
        break;
    }

    m_client->setClientPresence(presence);
}
