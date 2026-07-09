#ifndef QMLXMPP_FILETRANSFERMANAGER_H
#define QMLXMPP_FILETRANSFERMANAGER_H

#include <QObject>

#include "transfer.h"
#include "transfermodel.h"

class QXmppClient;
class QXmppTransferManager;
class QXmppTransferJob;

class FileTransferManager : public QObject
{
    Q_OBJECT

    Q_PROPERTY(TransferModel* activeTransfers READ activeTransfers CONSTANT)

public:
    explicit FileTransferManager(QXmppClient *client, QObject *parent = nullptr);
    ~FileTransferManager() override;

    TransferModel* activeTransfers() const;

public Q_SLOTS:
    Transfer* sendFile(const QString &to, const QString &filePath);
    Transfer* sendFile(const QString &to, const QString &filePath, const QString &description);
    void acceptTransfer(Transfer *transfer, const QString &savePath);
    void rejectTransfer(Transfer *transfer);
    void cancelTransfer(Transfer *transfer);

Q_SIGNALS:
    void transferRequested(Transfer *transfer);
    void transferProgress(const QString &id, qint64 bytesTransferred, qint64 bytesTotal);
    void transferCompleted(const QString &id);
    void transferFailed(const QString &id, const QString &error);

private Q_SLOTS:
    void onFileReceived(QXmppTransferJob *job);

private:
    QXmppClient *m_client;
    QXmppTransferManager *m_transferManager;
    TransferModel *m_model;
};

#endif // QMLXMPP_FILETRANSFERMANAGER_H
