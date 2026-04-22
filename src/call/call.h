#ifndef QMLXMPP_CALL_H
#define QMLXMPP_CALL_H

#include <QObject>
#include <QString>

#include "types.h"

class QXmppCall;

class Call : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QString jid READ jid CONSTANT)
    Q_PROPERTY(QmlXmpp::CallState state READ state NOTIFY stateChanged)
    Q_PROPERTY(bool incoming READ isIncoming CONSTANT)
    Q_PROPERTY(bool hasVideo READ hasVideo CONSTANT)
    Q_PROPERTY(int duration READ duration NOTIFY durationChanged)

public:
    explicit Call(QXmppCall *call, QObject *parent = nullptr);
    ~Call() override;

    QString jid() const;
    QmlXmpp::CallState state() const;
    bool isIncoming() const;
    bool hasVideo() const;
    int duration() const;

    QXmppCall* xmppCall() const;

public Q_SLOTS:
    void accept();
    void hangup();
    void startVideo();
    void stopVideo();

Q_SIGNALS:
    void stateChanged();
    void durationChanged();

private Q_SLOTS:
    void onStateChanged(QXmppCall::State state);

private:
    QXmppCall *m_call;
    QmlXmpp::CallState m_state;
    bool m_incoming;
    bool m_hasVideo;
};

#endif // QMLXMPP_CALL_H
