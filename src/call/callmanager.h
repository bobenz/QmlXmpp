#ifndef QMLXMPP_CALLMANAGER_H
#define QMLXMPP_CALLMANAGER_H

#include <QObject>

class QXmppClient;
class QXmppCallManager;
class QXmppCall;
class Call;

class CallManager : public QObject
{
    Q_OBJECT

    Q_PROPERTY(Call* activeCall READ activeCall NOTIFY activeCallChanged)
    Q_PROPERTY(bool available READ isAvailable CONSTANT)

public:
    explicit CallManager(QXmppClient *client, QObject *parent = nullptr);
    ~CallManager() override;

    Call* activeCall() const;
    bool isAvailable() const;

public Q_SLOTS:
    Call* call(const QString &jid, bool withVideo = false);
    void acceptCall();
    void rejectCall();
    void hangup();

Q_SIGNALS:
    void activeCallChanged();
    void incomingCall(Call *call);
    void callStarted(Call *call);
    void callEnded(Call *call);

private Q_SLOTS:
    void onCallReceived(QXmppCall *xmppCall);
    void onCallStarted(QXmppCall *xmppCall);

private:
    QXmppClient *m_client;
    QXmppCallManager *m_callManager;
    Call *m_activeCall;
};

#endif // QMLXMPP_CALLMANAGER_H
