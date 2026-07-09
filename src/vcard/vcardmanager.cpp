#include "vcardmanager.h"
#include "vcard.h"

#include <QXmppClient.h>
#include <QXmppVCardManager.h>
#include <QXmppVCardIq.h>

VCardManager::VCardManager(QXmppClient *client, QObject *parent)
    : QObject(parent)
    , m_client(client)
    , m_vcardManager(client->findExtension<QXmppVCardManager>())
    , m_ownVCard(new VCard(this))
{
    connect(m_vcardManager, &QXmppVCardManager::vCardReceived,
            this, &VCardManager::onVCardReceived);
    connect(m_vcardManager, &QXmppVCardManager::clientVCardReceived,
            this, &VCardManager::onClientVCardReceived);

    // Request own vCard on connection
    connect(m_client, &QXmppClient::connected, this, [this]() {
        requestOwnVCard();
    });
}

VCard* VCardManager::ownVCard() const
{
    return m_ownVCard;
}

void VCardManager::requestVCard(const QString &jid)
{
    if (jid.isEmpty()) {
        requestOwnVCard();
    } else {
        m_vcardManager->requestVCard(jid);
    }
}

void VCardManager::setVCard(VCard *vcard)
{
    if (!vcard)
        return;

    QXmppVCardIq iq = vCardToIq(vcard);
    m_vcardManager->setClientVCard(iq);

    // Update own vCard
    m_ownVCard->setFullName(vcard->fullName());
    m_ownVCard->setFirstName(vcard->firstName());
    m_ownVCard->setLastName(vcard->lastName());
    m_ownVCard->setMiddleName(vcard->middleName());
    m_ownVCard->setNickname(vcard->nickname());
    m_ownVCard->setEmail(vcard->email());
    m_ownVCard->setBirthday(vcard->birthday());
    m_ownVCard->setDescription(vcard->description());
    m_ownVCard->setUrl(vcard->url());
    m_ownVCard->setPhoto(vcard->photo());
    m_ownVCard->setPhotoType(vcard->photoType());

    Q_EMIT ownVCardChanged();
}

void VCardManager::requestOwnVCard()
{
    m_vcardManager->requestClientVCard();
}

VCard* VCardManager::getCachedVCard(const QString &jid) const
{
    return m_cache.value(jid, nullptr);
}

void VCardManager::onVCardReceived(const QXmppVCardIq &vcardIq)
{
    VCard *vcard = vCardFromIq(vcardIq);

    // Cache the vCard
    QString jid = vcardIq.from();
    if (m_cache.contains(jid)) {
        delete m_cache.take(jid);
    }
    m_cache.insert(jid, vcard);

    Q_EMIT vCardReceived(jid, vcard);
}

void VCardManager::onClientVCardReceived()
{
    QXmppVCardIq vcardIq = m_vcardManager->clientVCard();

    m_ownVCard->setJid(m_client->configuration().jid());
    m_ownVCard->setFullName(vcardIq.fullName());
    m_ownVCard->setFirstName(vcardIq.firstName());
    m_ownVCard->setLastName(vcardIq.lastName());
    m_ownVCard->setMiddleName(vcardIq.middleName());
    m_ownVCard->setNickname(vcardIq.nickName());
    m_ownVCard->setEmail(vcardIq.email());
    m_ownVCard->setBirthday(vcardIq.birthday());
    m_ownVCard->setDescription(vcardIq.description());
    m_ownVCard->setUrl(QUrl(vcardIq.url()));
    m_ownVCard->setPhoto(vcardIq.photo());
    m_ownVCard->setPhotoType(vcardIq.photoType());

    Q_EMIT ownVCardChanged();
}

VCard* VCardManager::vCardFromIq(const QXmppVCardIq &iq)
{
    VCard *vcard = new VCard(this);

    vcard->setJid(iq.from());
    vcard->setFullName(iq.fullName());
    vcard->setFirstName(iq.firstName());
    vcard->setLastName(iq.lastName());
    vcard->setMiddleName(iq.middleName());
    vcard->setNickname(iq.nickName());
    vcard->setEmail(iq.email());
    vcard->setBirthday(iq.birthday());
    vcard->setDescription(iq.description());
    vcard->setUrl(QUrl(iq.url()));
    vcard->setPhoto(iq.photo());
    vcard->setPhotoType(iq.photoType());

    return vcard;
}

QXmppVCardIq VCardManager::vCardToIq(VCard *vcard)
{
    QXmppVCardIq iq;

    iq.setFullName(vcard->fullName());
    iq.setFirstName(vcard->firstName());
    iq.setLastName(vcard->lastName());
    iq.setMiddleName(vcard->middleName());
    iq.setNickName(vcard->nickname());
    iq.setEmail(vcard->email());
    iq.setBirthday(vcard->birthday());
    iq.setDescription(vcard->description());
    iq.setUrl(vcard->url().toString());
    iq.setPhoto(vcard->photo());
    iq.setPhotoType(vcard->photoType());

    return iq;
}
