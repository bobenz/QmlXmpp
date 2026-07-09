#ifndef QMLXMPP_TRANSFER_H
#define QMLXMPP_TRANSFER_H

#include <QObject>
#include <QString>
#include <QUrl>
#include <QXmppTransferManager.h>

#include "types.h"

class Transfer : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QString id READ id CONSTANT)
    Q_PROPERTY(QString jid READ jid CONSTANT)
    Q_PROPERTY(QString fileName READ fileName CONSTANT)
    Q_PROPERTY(QString filePath READ filePath CONSTANT)
    Q_PROPERTY(qint64 fileSize READ fileSize CONSTANT)
    Q_PROPERTY(QString mimeType READ mimeType CONSTANT)
    Q_PROPERTY(QmlXmpp::TransferDirection direction READ direction CONSTANT)
    Q_PROPERTY(QmlXmpp::TransferState state READ state NOTIFY stateChanged)
    Q_PROPERTY(qint64 bytesTransferred READ bytesTransferred NOTIFY progressChanged)
    Q_PROPERTY(int progress READ progress NOTIFY progressChanged)
    Q_PROPERTY(QString errorString READ errorString NOTIFY errorChanged)

public:
    explicit Transfer(QXmppTransferJob *job, QObject *parent = nullptr);
    ~Transfer() override;

    QString id() const;
    QString jid() const;
    QString fileName() const;
    QString filePath() const;
    qint64 fileSize() const;
    QString mimeType() const;
    QmlXmpp::TransferDirection direction() const;
    QmlXmpp::TransferState state() const;
    qint64 bytesTransferred() const;
    int progress() const;
    QString errorString() const;

    QXmppTransferJob* job() const;

public Q_SLOTS:
    void accept(const QString &savePath);
    void cancel();

Q_SIGNALS:
    void stateChanged();
    void progressChanged();
    void errorChanged();
    void finished();

private Q_SLOTS:
    void onStateChanged(QXmppTransferJob::State state);
    void onProgress(qint64 done, qint64 total);
    void onError(QXmppTransferJob::Error error);
    void onFinished();

private:
    QXmppTransferJob *m_job;
    QString m_id;
    QmlXmpp::TransferState m_state;
    qint64 m_bytesTransferred;
    QString m_errorString;
    QString m_savePath;
};

#endif // QMLXMPP_TRANSFER_H
