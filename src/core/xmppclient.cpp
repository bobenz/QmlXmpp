#include "xmppclient.h"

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

#include <QXmppConfiguration.h>
#include <QXmppLogger.h>
#include <QXmppError.h>

XmppClient* XmppClient::s_instance = nullptr;

XmppClient::XmppClient(QObject *parent)
    : QObject(parent)
    , m_client(new QXmppClient(this))
    , m_state(QmlXmpp::ConnectionState::Disconnected)
    , m_ignoreSslErrors(false)
    , m_rosterManager(nullptr)
    , m_presenceManager(nullptr)
    , m_messageManager(nullptr)
    , m_mucManager(nullptr)
    , m_vcardManager(nullptr)
    , m_transferManager(nullptr)
    , m_archiveManager(nullptr)
#ifdef WITH_OMEMO
    , m_omemoManager(nullptr)
#endif
#ifdef WITH_CALL
    , m_callManager(nullptr)
#endif
{
    // Enable logging for debugging
    m_client->logger()->setLoggingType(QXmppLogger::StdoutLogging);

    // Connect signals
    connect(m_client, &QXmppClient::connected, this, &XmppClient::onConnected);
    connect(m_client, &QXmppClient::disconnected, this, &XmppClient::onDisconnected);
    connect(m_client, &QXmppClient::errorOccurred, this, &XmppClient::onError);
    connect(m_client, &QXmppClient::stateChanged, this, &XmppClient::onStateChanged);

    initializeManagers();
}

XmppClient::~XmppClient()
{
    if (m_client->isConnected()) {
        m_client->disconnectFromServer();
    }
}

XmppClient* XmppClient::instance()
{
    if (!s_instance) {
        s_instance = new XmppClient();
    }
    return s_instance;
}

XmppClient* XmppClient::create(QQmlEngine *qmlEngine, QJSEngine *jsEngine)
{
    Q_UNUSED(qmlEngine)
    Q_UNUSED(jsEngine)
    return instance();
}

void XmppClient::initializeManagers()
{
    m_rosterManager = new RosterManager(m_client, this);
    m_presenceManager = new PresenceManager(m_client, this);
    m_messageManager = new MessageManager(m_client, this);
    m_mucManager = new MucManager(m_client, this);
    m_vcardManager = new VCardManager(m_client, this);
    m_transferManager = new FileTransferManager(m_client, this);
    m_archiveManager = new ArchiveManager(m_client, this);

#ifdef WITH_OMEMO
    m_omemoManager = new OmemoManager(m_client, this);
#endif

#ifdef WITH_CALL
    m_callManager = new CallManager(m_client, this);
#endif
}

bool XmppClient::isConnected() const
{
    return m_client->isConnected();
}

QString XmppClient::jid() const
{
    return m_client->configuration().jid();
}

QmlXmpp::ConnectionState XmppClient::state() const
{
    return m_state;
}

QString XmppClient::lastError() const
{
    return m_lastError;
}

bool XmppClient::ignoreSslErrors() const
{
    return m_ignoreSslErrors;
}

void XmppClient::setIgnoreSslErrors(bool ignore)
{
    if (m_ignoreSslErrors != ignore) {
        m_ignoreSslErrors = ignore;
        Q_EMIT ignoreSslErrorsChanged();
    }
}

RosterManager* XmppClient::roster() const
{
    return m_rosterManager;
}

PresenceManager* XmppClient::presence() const
{
    return m_presenceManager;
}

MessageManager* XmppClient::messages() const
{
    return m_messageManager;
}

MucManager* XmppClient::muc() const
{
    return m_mucManager;
}

VCardManager* XmppClient::vcard() const
{
    return m_vcardManager;
}

FileTransferManager* XmppClient::transfers() const
{
    return m_transferManager;
}

ArchiveManager* XmppClient::archive() const
{
    return m_archiveManager;
}

#ifdef WITH_OMEMO
OmemoManager* XmppClient::omemo() const
{
    return m_omemoManager;
}
#endif

#ifdef WITH_CALL
CallManager* XmppClient::calls() const
{
    return m_callManager;
}
#endif

QXmppClient* XmppClient::qxmppClient() const
{
    return m_client;
}

void XmppClient::connectToServer(const QString &jid, const QString &password)
{
    QXmppConfiguration config;
    config.setJid(jid);
    config.setPassword(password);
    config.setAutoReconnectionEnabled(true);
    config.setAutoAcceptSubscriptions(false);
    config.setIgnoreSslErrors(m_ignoreSslErrors);

    m_client->connectToServer(config);
}

void XmppClient::connectToServer(const QString &jid, const QString &password, const QString &host, quint16 port)
{
    QXmppConfiguration config;
    config.setJid(jid);
    config.setPassword(password);
    config.setHost(host);
    config.setPort(port);
    config.setAutoReconnectionEnabled(true);
    config.setAutoAcceptSubscriptions(false);
    config.setIgnoreSslErrors(m_ignoreSslErrors);

    m_client->connectToServer(config);
}

void XmppClient::disconnectFromServer()
{
    m_client->disconnectFromServer();
}

void XmppClient::onConnected()
{
    m_state = QmlXmpp::ConnectionState::Connected;
    Q_EMIT stateChanged();
    Q_EMIT connectedChanged();
    Q_EMIT jidChanged();
}

void XmppClient::onDisconnected()
{
    m_state = QmlXmpp::ConnectionState::Disconnected;
    Q_EMIT stateChanged();
    Q_EMIT connectedChanged();
}

void XmppClient::onError(const QXmppError &error)
{
    m_lastError = error.description;
    Q_EMIT errorOccurred(m_lastError);
}

void XmppClient::onStateChanged(QXmppClient::State state)
{
    switch (state) {
    case QXmppClient::DisconnectedState:
        m_state = QmlXmpp::ConnectionState::Disconnected;
        break;
    case QXmppClient::ConnectingState:
        m_state = QmlXmpp::ConnectionState::Connecting;
        break;
    case QXmppClient::ConnectedState:
        m_state = QmlXmpp::ConnectionState::Connected;
        break;
    }
    Q_EMIT stateChanged();
}
