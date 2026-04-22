#include "rostermanager.h"
#include "rostermodel.h"
#include "rosteritem.h"

#include <QXmppClient.h>
#include <QXmppRosterManager.h>
#include <QXmppRosterIq.h>
#include <QXmppPresence.h>

RosterManager::RosterManager(QXmppClient *client, QObject *parent)
    : QObject(parent)
    , m_client(client)
    , m_rosterManager(client->findExtension<QXmppRosterManager>())
    , m_model(new RosterModel(this))
{
    connect(m_rosterManager, &QXmppRosterManager::rosterReceived, this, &RosterManager::onRosterReceived);
    connect(m_rosterManager, &QXmppRosterManager::itemAdded, this, &RosterManager::onItemAdded);
    connect(m_rosterManager, &QXmppRosterManager::itemChanged, this, &RosterManager::onItemChanged);
    connect(m_rosterManager, &QXmppRosterManager::itemRemoved, this, &RosterManager::onItemRemoved);
    connect(m_rosterManager, &QXmppRosterManager::presenceChanged, this, &RosterManager::onPresenceChanged);
    connect(m_rosterManager, &QXmppRosterManager::subscriptionReceived, this, &RosterManager::onSubscriptionReceived);

    connect(m_model, &RosterModel::countChanged, this, &RosterManager::countChanged);
}

RosterModel* RosterManager::model() const
{
    return m_model;
}

int RosterManager::count() const
{
    return m_model->rowCount();
}

void RosterManager::addContact(const QString &jid, const QString &name, const QStringList &groups)
{
    QSet<QString> groupSet(groups.begin(), groups.end());
    m_rosterManager->addItem(jid, name, groupSet);
}

void RosterManager::removeContact(const QString &jid)
{
    m_rosterManager->removeItem(jid);
}

void RosterManager::renameContact(const QString &jid, const QString &name)
{
    m_rosterManager->renameItem(jid, name);
}

void RosterManager::subscribe(const QString &jid, const QString &reason)
{
    m_rosterManager->subscribe(jid, reason);
}

void RosterManager::unsubscribe(const QString &jid, const QString &reason)
{
    m_rosterManager->unsubscribe(jid, reason);
}

void RosterManager::acceptSubscription(const QString &jid, const QString &reason)
{
    m_rosterManager->acceptSubscription(jid, reason);
}

void RosterManager::refuseSubscription(const QString &jid, const QString &reason)
{
    m_rosterManager->refuseSubscription(jid, reason);
}

void RosterManager::onRosterReceived()
{
    m_model->clear();

    const QStringList jids = m_rosterManager->getRosterBareJids();
    for (const QString &jid : jids) {
        auto *item = new RosterItem(jid);
        updateItemFromRoster(item, jid);

        // Get presence
        const QMap<QString, QXmppPresence> presences = m_rosterManager->getAllPresencesForBareJid(jid);
        if (!presences.isEmpty()) {
            // Use the first available presence (best resource selection could be improved)
            updateItemPresence(item, presences.first());
        }

        m_model->addItem(item);
    }
}

void RosterManager::onItemAdded(const QString &bareJid)
{
    if (m_model->getItem(bareJid))
        return;

    auto *item = new RosterItem(bareJid);
    updateItemFromRoster(item, bareJid);
    m_model->addItem(item);

    Q_EMIT contactAdded(item);
}

void RosterManager::onItemChanged(const QString &bareJid)
{
    RosterItem *item = m_model->getItem(bareJid);
    if (!item)
        return;

    updateItemFromRoster(item, bareJid);
    m_model->updateItem(bareJid);

    Q_EMIT contactChanged(item);
}

void RosterManager::onItemRemoved(const QString &bareJid)
{
    m_model->removeItem(bareJid);
    Q_EMIT contactRemoved(bareJid);
}

void RosterManager::onPresenceChanged(const QString &bareJid, const QString &resource)
{
    Q_UNUSED(resource)

    RosterItem *item = m_model->getItem(bareJid);
    if (!item)
        return;

    const QMap<QString, QXmppPresence> presences = m_rosterManager->getAllPresencesForBareJid(bareJid);
    if (presences.isEmpty()) {
        item->setPresenceStatus(QmlXmpp::PresenceStatus::Offline);
        item->setStatusText(QString());
    } else {
        // Find the best presence (highest priority or most available)
        QXmppPresence bestPresence = presences.first();
        for (const QXmppPresence &presence : presences) {
            if (presence.priority() > bestPresence.priority()) {
                bestPresence = presence;
            }
        }
        updateItemPresence(item, bestPresence);
    }

    m_model->updateItem(bareJid);
}

void RosterManager::onSubscriptionReceived(const QString &bareJid)
{
    Q_EMIT subscriptionReceived(bareJid, QString());
}

void RosterManager::updateItemFromRoster(RosterItem *item, const QString &bareJid)
{
    QXmppRosterIq::Item rosterItem = m_rosterManager->getRosterEntry(bareJid);

    item->setName(rosterItem.name());
    item->setGroups(rosterItem.groups().values());

    switch (rosterItem.subscriptionType()) {
    case QXmppRosterIq::Item::None:
        item->setSubscription(QmlXmpp::SubscriptionType::None);
        break;
    case QXmppRosterIq::Item::From:
        item->setSubscription(QmlXmpp::SubscriptionType::From);
        break;
    case QXmppRosterIq::Item::To:
        item->setSubscription(QmlXmpp::SubscriptionType::To);
        break;
    case QXmppRosterIq::Item::Both:
        item->setSubscription(QmlXmpp::SubscriptionType::Both);
        break;
    default:
        item->setSubscription(QmlXmpp::SubscriptionType::None);
        break;
    }
}

void RosterManager::updateItemPresence(RosterItem *item, const QXmppPresence &presence)
{
    item->setStatusText(presence.statusText());

    if (presence.type() == QXmppPresence::Unavailable) {
        item->setPresenceStatus(QmlXmpp::PresenceStatus::Offline);
        return;
    }

    switch (presence.availableStatusType()) {
    case QXmppPresence::Online:
        item->setPresenceStatus(QmlXmpp::PresenceStatus::Online);
        break;
    case QXmppPresence::Away:
        item->setPresenceStatus(QmlXmpp::PresenceStatus::Away);
        break;
    case QXmppPresence::Chat:
        item->setPresenceStatus(QmlXmpp::PresenceStatus::Chat);
        break;
    case QXmppPresence::DND:
        item->setPresenceStatus(QmlXmpp::PresenceStatus::DoNotDisturb);
        break;
    case QXmppPresence::XA:
        item->setPresenceStatus(QmlXmpp::PresenceStatus::ExtendedAway);
        break;
    case QXmppPresence::Invisible:
        item->setPresenceStatus(QmlXmpp::PresenceStatus::Invisible);
        break;
    default:
        item->setPresenceStatus(QmlXmpp::PresenceStatus::Online);
        break;
    }
}
