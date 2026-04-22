#include "omemomanager.h"

#include <QXmppClient.h>
#include <QXmppOmemoManager.h>
#include <QXmppOmemoStorage.h>

OmemoManager::OmemoManager(QXmppClient *client, QObject *parent)
    : QObject(parent)
    , m_client(client)
    , m_omemoManager(nullptr)
    , m_enabled(false)
{
    // Note: QXmppOmemoManager requires a storage backend to be set up
    // This is a simplified implementation - real usage requires proper storage setup
}

OmemoManager::~OmemoManager()
{
}

bool OmemoManager::isEnabled() const
{
    return m_enabled;
}

bool OmemoManager::isAvailable() const
{
#ifdef BUILD_OMEMO
    return true;
#else
    return false;
#endif
}

QVariantList OmemoManager::ownDevices() const
{
    QVariantList devices;

    if (!m_omemoManager)
        return devices;

    // This would need to query the OMEMO storage for own devices
    // Simplified - return empty list

    return devices;
}

void OmemoManager::enable()
{
    if (m_enabled)
        return;

    // In a real implementation, you would:
    // 1. Set up QXmppOmemoStorage (e.g., using QXmppOmemoMemoryStorage or custom SQLite storage)
    // 2. Create and configure QXmppOmemoManager
    // 3. Add it as an extension to the client
    // 4. Start the OMEMO session

    // Example (would need proper storage setup):
    // auto storage = std::make_unique<QXmppOmemoMemoryStorage>();
    // m_omemoManager = new QXmppOmemoManager(std::move(storage));
    // m_client->addExtension(m_omemoManager);
    // m_omemoManager->start();

    m_enabled = true;
    Q_EMIT enabledChanged();
}

void OmemoManager::disable()
{
    if (!m_enabled)
        return;

    if (m_omemoManager) {
        m_client->removeExtension(m_omemoManager);
        delete m_omemoManager;
        m_omemoManager = nullptr;
    }

    m_enabled = false;
    Q_EMIT enabledChanged();
}

void OmemoManager::trustDevice(const QString &jid, int deviceId)
{
    if (!m_omemoManager)
        return;

    // In real implementation:
    // m_omemoManager->trustLevel() and related APIs would be used

    Q_EMIT deviceTrustChanged(jid, deviceId, true);
}

void OmemoManager::distrustDevice(const QString &jid, int deviceId)
{
    if (!m_omemoManager)
        return;

    Q_EMIT deviceTrustChanged(jid, deviceId, false);
}

QVariantList OmemoManager::getDevices(const QString &jid)
{
    QVariantList devices;

    if (!m_omemoManager)
        return devices;

    // Query OMEMO storage for devices belonging to this JID
    // This is simplified - real implementation would query the storage

    return devices;
}

void OmemoManager::refreshDevices(const QString &jid)
{
    if (!m_omemoManager)
        return;

    // Request device list from the server
    // m_omemoManager->requestDeviceList(jid);
}
