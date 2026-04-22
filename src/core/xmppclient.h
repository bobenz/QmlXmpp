#ifndef QMLXMPP_XMPPCLIENT_H
#define QMLXMPP_XMPPCLIENT_H

#include <QObject>
#include <QQmlEngine>
#include <QXmppClient.h>
#include <QXmppError.h>

#include "types.h"
#include "roster/rostermanager.h"
#include "presence/presencemanager.h"
#include "messaging/messagemanager.h"
#include "muc/mucmanager.h"
#include "vcard/vcardmanager.h"
#include "transfer/filetransfermanager.h"
#include "archive/archivemanager.h"

#ifdef WITH_OMEMO
#include "crypto/omemomanager.h"
#endif

#ifdef WITH_CALL
#include "call/callmanager.h"
#endif

class XmppClient : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(bool connected READ isConnected NOTIFY connectedChanged)
    Q_PROPERTY(QString jid READ jid NOTIFY jidChanged)
    Q_PROPERTY(QmlXmpp::ConnectionState state READ state NOTIFY stateChanged)
    Q_PROPERTY(QString lastError READ lastError NOTIFY errorOccurred)
    Q_PROPERTY(bool ignoreSslErrors READ ignoreSslErrors WRITE setIgnoreSslErrors NOTIFY ignoreSslErrorsChanged)

    // Sub-managers
    Q_PROPERTY(RosterManager* roster READ roster CONSTANT)
    Q_PROPERTY(PresenceManager* presence READ presence CONSTANT)
    Q_PROPERTY(MessageManager* messages READ messages CONSTANT)
    Q_PROPERTY(MucManager* muc READ muc CONSTANT)
    Q_PROPERTY(VCardManager* vcard READ vcard CONSTANT)
    Q_PROPERTY(FileTransferManager* transfers READ transfers CONSTANT)
    Q_PROPERTY(ArchiveManager* archive READ archive CONSTANT)

#ifdef WITH_OMEMO
    Q_PROPERTY(OmemoManager* omemo READ omemo CONSTANT)
#endif

#ifdef WITH_CALL
    Q_PROPERTY(CallManager* calls READ calls CONSTANT)
#endif

public:
    static XmppClient* instance();
    static XmppClient* create(QQmlEngine *qmlEngine, QJSEngine *jsEngine);

    // Properties
    bool isConnected() const;
    QString jid() const;
    QmlXmpp::ConnectionState state() const;
    QString lastError() const;
    bool ignoreSslErrors() const;
    void setIgnoreSslErrors(bool ignore);

    // Sub-managers
    RosterManager* roster() const;
    PresenceManager* presence() const;
    MessageManager* messages() const;
    MucManager* muc() const;
    VCardManager* vcard() const;
    FileTransferManager* transfers() const;
    ArchiveManager* archive() const;

#ifdef WITH_OMEMO
    OmemoManager* omemo() const;
#endif

#ifdef WITH_CALL
    CallManager* calls() const;
#endif

    // Access to underlying QXmppClient for managers
    QXmppClient* qxmppClient() const;

public Q_SLOTS:
    void connectToServer(const QString &jid, const QString &password);
    void connectToServer(const QString &jid, const QString &password, const QString &host, quint16 port = 5222);
    void disconnectFromServer();

Q_SIGNALS:
    void connectedChanged();
    void jidChanged();
    void stateChanged();
    void errorOccurred(const QString &error);
    void ignoreSslErrorsChanged();

private:
    explicit XmppClient(QObject *parent = nullptr);
    ~XmppClient() override;

    void initializeManagers();

    // Slots for QXmppClient signals
    void onConnected();
    void onDisconnected();
    void onError(const QXmppError &error);
    void onStateChanged(QXmppClient::State state);

    static XmppClient *s_instance;

    QXmppClient *m_client;
    QmlXmpp::ConnectionState m_state;
    QString m_lastError;
    bool m_ignoreSslErrors;

    // Managers
    RosterManager *m_rosterManager;
    PresenceManager *m_presenceManager;
    MessageManager *m_messageManager;
    MucManager *m_mucManager;
    VCardManager *m_vcardManager;
    FileTransferManager *m_transferManager;
    ArchiveManager *m_archiveManager;

#ifdef WITH_OMEMO
    OmemoManager *m_omemoManager;
#endif

#ifdef WITH_CALL
    CallManager *m_callManager;
#endif
};

#endif // QMLXMPP_XMPPCLIENT_H
