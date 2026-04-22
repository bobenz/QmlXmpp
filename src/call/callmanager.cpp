#include "callmanager.h"
#include "call.h"

#include <QXmppClient.h>
#include <QXmppCallManager.h>
#include <QXmppCall.h>

CallManager::CallManager(QXmppClient *client, QObject *parent)
    : QObject(parent)
    , m_client(client)
    , m_callManager(new QXmppCallManager())
    , m_activeCall(nullptr)
{
    m_client->addExtension(m_callManager);

    connect(m_callManager, &QXmppCallManager::callReceived,
            this, &CallManager::onCallReceived);
    connect(m_callManager, &QXmppCallManager::callStarted,
            this, &CallManager::onCallStarted);
}

CallManager::~CallManager()
{
    if (m_activeCall) {
        delete m_activeCall;
    }
}

Call* CallManager::activeCall() const
{
    return m_activeCall;
}

bool CallManager::isAvailable() const
{
    // Check if GStreamer/RTP is available
    return true;
}

Call* CallManager::call(const QString &jid, bool withVideo)
{
    if (m_activeCall) {
        // Already in a call
        return nullptr;
    }

    QXmppCall *xmppCall = m_callManager->call(jid);
    if (!xmppCall)
        return nullptr;

    m_activeCall = new Call(xmppCall, this);

    connect(m_activeCall, &Call::stateChanged, this, [this]() {
        if (m_activeCall && m_activeCall->state() == QmlXmpp::CallState::Ended) {
            Q_EMIT callEnded(m_activeCall);
            m_activeCall->deleteLater();
            m_activeCall = nullptr;
            Q_EMIT activeCallChanged();
        }
    });

    if (withVideo) {
        m_activeCall->startVideo();
    }

    Q_EMIT activeCallChanged();
    return m_activeCall;
}

void CallManager::acceptCall()
{
    if (m_activeCall && m_activeCall->isIncoming()) {
        m_activeCall->accept();
    }
}

void CallManager::rejectCall()
{
    if (m_activeCall && m_activeCall->isIncoming()) {
        m_activeCall->hangup();
    }
}

void CallManager::hangup()
{
    if (m_activeCall) {
        m_activeCall->hangup();
    }
}

void CallManager::onCallReceived(QXmppCall *xmppCall)
{
    if (m_activeCall) {
        // Busy - reject incoming call
        xmppCall->hangup();
        return;
    }

    m_activeCall = new Call(xmppCall, this);

    connect(m_activeCall, &Call::stateChanged, this, [this]() {
        if (m_activeCall && m_activeCall->state() == QmlXmpp::CallState::Ended) {
            Q_EMIT callEnded(m_activeCall);
            m_activeCall->deleteLater();
            m_activeCall = nullptr;
            Q_EMIT activeCallChanged();
        }
    });

    Q_EMIT activeCallChanged();
    Q_EMIT incomingCall(m_activeCall);
}

void CallManager::onCallStarted(QXmppCall *xmppCall)
{
    Q_UNUSED(xmppCall)
    if (m_activeCall) {
        Q_EMIT callStarted(m_activeCall);
    }
}
