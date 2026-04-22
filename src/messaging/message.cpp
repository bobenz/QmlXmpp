#include "message.h"

Message::Message(QObject *parent)
    : QObject(parent)
    , m_type(QmlXmpp::MessageType::Chat)
    , m_outgoing(false)
    , m_delivered(false)
    , m_read(false)
    , m_encrypted(false)
{
}

QString Message::id() const
{
    return m_id;
}

QString Message::from() const
{
    return m_from;
}

QString Message::to() const
{
    return m_to;
}

QString Message::body() const
{
    return m_body;
}

QString Message::subject() const
{
    return m_subject;
}

QmlXmpp::MessageType Message::type() const
{
    return m_type;
}

QDateTime Message::timestamp() const
{
    return m_timestamp;
}

bool Message::isOutgoing() const
{
    return m_outgoing;
}

bool Message::isDelivered() const
{
    return m_delivered;
}

bool Message::isRead() const
{
    return m_read;
}

bool Message::isEncrypted() const
{
    return m_encrypted;
}

void Message::setId(const QString &id)
{
    m_id = id;
}

void Message::setFrom(const QString &from)
{
    m_from = from;
}

void Message::setTo(const QString &to)
{
    m_to = to;
}

void Message::setBody(const QString &body)
{
    m_body = body;
}

void Message::setSubject(const QString &subject)
{
    m_subject = subject;
}

void Message::setType(QmlXmpp::MessageType type)
{
    m_type = type;
}

void Message::setTimestamp(const QDateTime &timestamp)
{
    m_timestamp = timestamp;
}

void Message::setOutgoing(bool outgoing)
{
    m_outgoing = outgoing;
}

void Message::setDelivered(bool delivered)
{
    if (m_delivered != delivered) {
        m_delivered = delivered;
        Q_EMIT deliveredChanged();
    }
}

void Message::setRead(bool read)
{
    if (m_read != read) {
        m_read = read;
        Q_EMIT readChanged();
    }
}

void Message::setEncrypted(bool encrypted)
{
    m_encrypted = encrypted;
}
