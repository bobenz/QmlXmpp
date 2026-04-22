#ifndef QMLXMPP_MESSAGE_H
#define QMLXMPP_MESSAGE_H

#include <QObject>
#include <QString>
#include <QDateTime>

#include "types.h"

class Message : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QString id READ id CONSTANT)
    Q_PROPERTY(QString from READ from CONSTANT)
    Q_PROPERTY(QString to READ to CONSTANT)
    Q_PROPERTY(QString body READ body CONSTANT)
    Q_PROPERTY(QString subject READ subject CONSTANT)
    Q_PROPERTY(QmlXmpp::MessageType type READ type CONSTANT)
    Q_PROPERTY(QDateTime timestamp READ timestamp CONSTANT)
    Q_PROPERTY(bool outgoing READ isOutgoing CONSTANT)
    Q_PROPERTY(bool delivered READ isDelivered NOTIFY deliveredChanged)
    Q_PROPERTY(bool read READ isRead NOTIFY readChanged)
    Q_PROPERTY(bool encrypted READ isEncrypted CONSTANT)

public:
    explicit Message(QObject *parent = nullptr);

    QString id() const;
    QString from() const;
    QString to() const;
    QString body() const;
    QString subject() const;
    QmlXmpp::MessageType type() const;
    QDateTime timestamp() const;
    bool isOutgoing() const;
    bool isDelivered() const;
    bool isRead() const;
    bool isEncrypted() const;

    // Setters for internal use
    void setId(const QString &id);
    void setFrom(const QString &from);
    void setTo(const QString &to);
    void setBody(const QString &body);
    void setSubject(const QString &subject);
    void setType(QmlXmpp::MessageType type);
    void setTimestamp(const QDateTime &timestamp);
    void setOutgoing(bool outgoing);
    void setDelivered(bool delivered);
    void setRead(bool read);
    void setEncrypted(bool encrypted);

Q_SIGNALS:
    void deliveredChanged();
    void readChanged();

private:
    QString m_id;
    QString m_from;
    QString m_to;
    QString m_body;
    QString m_subject;
    QmlXmpp::MessageType m_type;
    QDateTime m_timestamp;
    bool m_outgoing;
    bool m_delivered;
    bool m_read;
    bool m_encrypted;
};

#endif // QMLXMPP_MESSAGE_H
