#ifndef QMLXMPP_ROSTERMANAGER_H
#define QMLXMPP_ROSTERMANAGER_H

#include <QObject>

#include "rostermodel.h"
#include "rosteritem.h"

class QXmppClient;
class QXmppRosterManager;
class QXmppPresence;

class RosterManager : public QObject
{
    Q_OBJECT

    Q_PROPERTY(RosterModel* model READ model CONSTANT)
    Q_PROPERTY(int count READ count NOTIFY countChanged)

public:
    explicit RosterManager(QXmppClient *client, QObject *parent = nullptr);

    RosterModel* model() const;
    int count() const;

public Q_SLOTS:
    void addContact(const QString &jid, const QString &name = QString(), const QStringList &groups = QStringList());
    void removeContact(const QString &jid);
    void renameContact(const QString &jid, const QString &name);
    void subscribe(const QString &jid, const QString &reason = QString());
    void unsubscribe(const QString &jid, const QString &reason = QString());
    void acceptSubscription(const QString &jid, const QString &reason = QString());
    void refuseSubscription(const QString &jid, const QString &reason = QString());

Q_SIGNALS:
    void countChanged();
    void contactAdded(RosterItem *contact);
    void contactRemoved(const QString &jid);
    void contactChanged(RosterItem *contact);
    void subscriptionReceived(const QString &jid, const QString &reason);

private Q_SLOTS:
    void onRosterReceived();
    void onItemAdded(const QString &bareJid);
    void onItemChanged(const QString &bareJid);
    void onItemRemoved(const QString &bareJid);
    void onPresenceChanged(const QString &bareJid, const QString &resource);
    void onSubscriptionReceived(const QString &bareJid);

private:
    void updateItemFromRoster(RosterItem *item, const QString &bareJid);
    void updateItemPresence(RosterItem *item, const QXmppPresence &presence);

    QXmppClient *m_client;
    QXmppRosterManager *m_rosterManager;
    RosterModel *m_model;
};

#endif // QMLXMPP_ROSTERMANAGER_H
