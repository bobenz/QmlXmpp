#include "filetransfermanager.h"
#include "transfer.h"
#include "transfermodel.h"

#include <QXmppClient.h>
#include <QXmppTransferManager.h>

FileTransferManager::FileTransferManager(QXmppClient *client, QObject *parent)
    : QObject(parent)
    , m_client(client)
    , m_transferManager(new QXmppTransferManager())
    , m_model(new TransferModel(this))
{
    m_client->addExtension(m_transferManager);

    connect(m_transferManager, &QXmppTransferManager::fileReceived,
            this, &FileTransferManager::onFileReceived);
}

FileTransferManager::~FileTransferManager()
{
}

TransferModel* FileTransferManager::activeTransfers() const
{
    return m_model;
}

Transfer* FileTransferManager::sendFile(const QString &to, const QString &filePath)
{
    return sendFile(to, filePath, QString());
}

Transfer* FileTransferManager::sendFile(const QString &to, const QString &filePath, const QString &description)
{
    QXmppTransferJob *job = m_transferManager->sendFile(to, filePath, description);
    if (!job)
        return nullptr;

    Transfer *transfer = new Transfer(job);
    m_model->addTransfer(transfer);

    // Connect signals
    connect(transfer, &Transfer::progressChanged, this, [this, transfer]() {
        Q_EMIT transferProgress(transfer->id(), transfer->bytesTransferred(), transfer->fileSize());
    });

    connect(transfer, &Transfer::finished, this, [this, transfer]() {
        if (transfer->state() == QmlXmpp::TransferState::Completed) {
            Q_EMIT transferCompleted(transfer->id());
        } else if (transfer->state() == QmlXmpp::TransferState::Failed) {
            Q_EMIT transferFailed(transfer->id(), transfer->errorString());
        }
    });

    return transfer;
}

void FileTransferManager::acceptTransfer(Transfer *transfer, const QString &savePath)
{
    if (transfer) {
        transfer->accept(savePath);
    }
}

void FileTransferManager::rejectTransfer(Transfer *transfer)
{
    if (transfer) {
        transfer->cancel();
        m_model->removeTransfer(transfer->id());
    }
}

void FileTransferManager::cancelTransfer(Transfer *transfer)
{
    if (transfer) {
        transfer->cancel();
    }
}

void FileTransferManager::onFileReceived(QXmppTransferJob *job)
{
    Transfer *transfer = new Transfer(job);
    m_model->addTransfer(transfer);

    // Connect signals
    connect(transfer, &Transfer::progressChanged, this, [this, transfer]() {
        Q_EMIT transferProgress(transfer->id(), transfer->bytesTransferred(), transfer->fileSize());
    });

    connect(transfer, &Transfer::finished, this, [this, transfer]() {
        if (transfer->state() == QmlXmpp::TransferState::Completed) {
            Q_EMIT transferCompleted(transfer->id());
        } else if (transfer->state() == QmlXmpp::TransferState::Failed) {
            Q_EMIT transferFailed(transfer->id(), transfer->errorString());
        }
    });

    Q_EMIT transferRequested(transfer);
}
