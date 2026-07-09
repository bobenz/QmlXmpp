#ifndef QMLXMPP_OMEMOMANAGER_H
#define QMLXMPP_OMEMOMANAGER_H

#include <QObject>
#include <QList>
#include <QVariantMap>

class QXmppClient;
class QXmppOmemoManager;

class OmemoManager : public QObject
{
    Q_OBJECT

    Q_PROPERTY(bool enabled READ isEnabled NOTIFY enabledChanged)
    Q_PROPERTY(bool available READ isAvailable CONSTANT)
    Q_PROPERTY(QVariantList ownDevices READ ownDevices NOTIFY ownDevicesChanged)

public:
    explicit OmemoManager(QXmppClient *client, QObject *parent = nullptr);
    ~OmemoManager() override;

    bool isEnabled() const;
    bool isAvailable() const;
    QVariantList ownDevices() const;

public Q_SLOTS:
    void enable();
    void disable();
    void trustDevice(const QString &jid, int deviceId);
    void distrustDevice(const QString &jid, int deviceId);
    QVariantList getDevices(const QString &jid);
    void refreshDevices(const QString &jid);

Q_SIGNALS:
    void enabledChanged();
    void ownDevicesChanged();
    void deviceAdded(const QString &jid, const QVariantMap &device);
    void deviceRemoved(const QString &jid, int deviceId);
    void deviceTrustChanged(const QString &jid, int deviceId, bool trusted);

private:
    QXmppClient *m_client;
    QXmppOmemoManager *m_omemoManager;
    bool m_enabled;
};

#endif // QMLXMPP_OMEMOMANAGER_H
