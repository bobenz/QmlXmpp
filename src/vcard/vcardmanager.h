#ifndef QMLXMPP_VCARDMANAGER_H
#define QMLXMPP_VCARDMANAGER_H

#include <QObject>
#include <QHash>

#include "vcard.h"

class QXmppClient;
class QXmppVCardManager;
class QXmppVCardIq;

class VCardManager : public QObject
{
    Q_OBJECT

    Q_PROPERTY(VCard* ownVCard READ ownVCard NOTIFY ownVCardChanged)

public:
    explicit VCardManager(QXmppClient *client, QObject *parent = nullptr);

    VCard* ownVCard() const;

public Q_SLOTS:
    void requestVCard(const QString &jid = QString());
    void setVCard(VCard *vcard);
    void requestOwnVCard();
    VCard* getCachedVCard(const QString &jid) const;

Q_SIGNALS:
    void ownVCardChanged();
    void vCardReceived(const QString &jid, VCard *vcard);

private Q_SLOTS:
    void onVCardReceived(const QXmppVCardIq &vcard);
    void onClientVCardReceived();

private:
    VCard* vCardFromIq(const QXmppVCardIq &iq);
    QXmppVCardIq vCardToIq(VCard *vcard);

    QXmppClient *m_client;
    QXmppVCardManager *m_vcardManager;
    VCard *m_ownVCard;
    QHash<QString, VCard*> m_cache;
};

#endif // QMLXMPP_VCARDMANAGER_H
