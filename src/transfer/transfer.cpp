#include "transfer.h"

#include <QXmppTransferManager.h>
#include <QUuid>
#include <QFile>
#include <QFileInfo>

Transfer::Transfer(QXmppTransferJob *job, QObject *parent)
    : QObject(parent)
    , m_job(job)
    , m_id(QUuid::createUuid().toString(QUuid::WithoutBraces))
    , m_state(QmlXmpp::TransferState::Pending)
    , m_bytesTransferred(0)
{
    connect(m_job, &QXmppTransferJob::stateChanged, this, &Transfer::onStateChanged);
    connect(m_job, &QXmppTransferJob::progress, this, &Transfer::onProgress);
    connect(m_job, QOverload<QXmppTransferJob::Error>::of(&QXmppTransferJob::error), this, &Transfer::onError);
    connect(m_job, &QXmppTransferJob::finished, this, &Transfer::onFinished);
}

Transfer::~Transfer()
{
}

QString Transfer::id() const
{
    return m_id;
}

QString Transfer::jid() const
{
    return m_job->jid();
}

QString Transfer::fileName() const
{
    return m_job->fileName();
}

QString Transfer::filePath() const
{
    return m_job->localFileUrl().toLocalFile();
}

qint64 Transfer::fileSize() const
{
    return m_job->fileSize();
}

QString Transfer::mimeType() const
{
    // QXmpp doesn't expose MIME type directly, derive from filename
    return QString();
}

QmlXmpp::TransferDirection Transfer::direction() const
{
    return m_job->direction() == QXmppTransferJob::IncomingDirection
               ? QmlXmpp::TransferDirection::Incoming
               : QmlXmpp::TransferDirection::Outgoing;
}

QmlXmpp::TransferState Transfer::state() const
{
    return m_state;
}

qint64 Transfer::bytesTransferred() const
{
    return m_bytesTransferred;
}

int Transfer::progress() const
{
    if (m_job->fileSize() == 0)
        return 0;
    return static_cast<int>((m_bytesTransferred * 100) / m_job->fileSize());
}

QString Transfer::errorString() const
{
    return m_errorString;
}

QXmppTransferJob* Transfer::job() const
{
    return m_job;
}

void Transfer::accept(const QString &savePath)
{
    if (direction() != QmlXmpp::TransferDirection::Incoming)
        return;

    if (m_state != QmlXmpp::TransferState::Pending)
        return;

    m_savePath = savePath;
    m_job->accept(savePath);
}

void Transfer::cancel()
{
    m_job->abort();
    m_state = QmlXmpp::TransferState::Cancelled;
    Q_EMIT stateChanged();
}

void Transfer::onStateChanged(QXmppTransferJob::State state)
{
    switch (state) {
    case QXmppTransferJob::OfferState:
        m_state = QmlXmpp::TransferState::Pending;
        break;
    case QXmppTransferJob::StartState:
        m_state = QmlXmpp::TransferState::Accepted;
        break;
    case QXmppTransferJob::TransferState:
        m_state = QmlXmpp::TransferState::InProgress;
        break;
    case QXmppTransferJob::FinishedState:
        if (m_errorString.isEmpty()) {
            m_state = QmlXmpp::TransferState::Completed;
        } else {
            m_state = QmlXmpp::TransferState::Failed;
        }
        break;
    }
    Q_EMIT stateChanged();
}

void Transfer::onProgress(qint64 done, qint64 total)
{
    Q_UNUSED(total)
    m_bytesTransferred = done;
    Q_EMIT progressChanged();
}

void Transfer::onError(QXmppTransferJob::Error error)
{
    switch (error) {
    case QXmppTransferJob::NoError:
        m_errorString.clear();
        break;
    case QXmppTransferJob::AbortError:
        m_errorString = tr("Transfer was aborted");
        break;
    case QXmppTransferJob::FileAccessError:
        m_errorString = tr("Could not access the file");
        break;
    case QXmppTransferJob::FileCorruptError:
        m_errorString = tr("File is corrupt");
        break;
    case QXmppTransferJob::ProtocolError:
        m_errorString = tr("Protocol error");
        break;
    }
    Q_EMIT errorChanged();
}

void Transfer::onFinished()
{
    Q_EMIT finished();
}
