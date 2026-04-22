#include "call.h"

#include <QXmppCallManager.h>
#include <QXmppCall.h>

Call::Call(QXmppCall *call, QObject *parent)
    : QObject(parent)
    , m_call(call)
    , m_state(QmlXmpp::CallState::Idle)
    , m_incoming(call->direction() == QXmppCall::IncomingDirection)
    , m_hasVideo(false)
{
    connect(m_call, &QXmppCall::stateChanged, this, &Call::onStateChanged);

    // Set initial state
    onStateChanged(m_call->state());
}

Call::~Call()
{
}

QString Call::jid() const
{
    return m_call->jid();
}

QmlXmpp::CallState Call::state() const
{
    return m_state;
}

bool Call::isIncoming() const
{
    return m_incoming;
}

bool Call::hasVideo() const
{
    return m_hasVideo;
}

int Call::duration() const
{
    // Duration tracking would need a timer - simplified here
    return 0;
}

QXmppCall* Call::xmppCall() const
{
    return m_call;
}

void Call::accept()
{
    if (m_incoming && m_state == QmlXmpp::CallState::Ringing) {
        m_call->accept();
    }
}

void Call::hangup()
{
    m_call->hangup();
}

void Call::startVideo()
{
    m_call->startVideo();
    m_hasVideo = true;
}

void Call::stopVideo()
{
    m_call->stopVideo();
    m_hasVideo = false;
}

void Call::onStateChanged(QXmppCall::State state)
{
    switch (state) {
    case QXmppCall::ConnectingState:
        m_state = QmlXmpp::CallState::Connecting;
        break;
    case QXmppCall::ActiveState:
        m_state = QmlXmpp::CallState::Active;
        break;
    case QXmppCall::DisconnectingState:
    case QXmppCall::FinishedState:
        m_state = QmlXmpp::CallState::Ended;
        break;
    default:
        if (m_incoming) {
            m_state = QmlXmpp::CallState::Ringing;
        } else {
            m_state = QmlXmpp::CallState::Connecting;
        }
        break;
    }
    Q_EMIT stateChanged();
}
