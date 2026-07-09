#include "transfermodel.h"
#include "transfer.h"

TransferModel::TransferModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

TransferModel::~TransferModel()
{
    qDeleteAll(m_transfers);
}

int TransferModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return m_transfers.count();
}

QVariant TransferModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_transfers.count())
        return QVariant();

    Transfer *transfer = m_transfers.at(index.row());

    switch (role) {
    case IdRole:
        return transfer->id();
    case JidRole:
        return transfer->jid();
    case FileNameRole:
        return transfer->fileName();
    case FilePathRole:
        return transfer->filePath();
    case FileSizeRole:
        return transfer->fileSize();
    case DirectionRole:
        return QVariant::fromValue(transfer->direction());
    case StateRole:
        return QVariant::fromValue(transfer->state());
    case BytesTransferredRole:
        return transfer->bytesTransferred();
    case ProgressRole:
        return transfer->progress();
    case ErrorRole:
        return transfer->errorString();
    case TransferRole:
        return QVariant::fromValue(transfer);
    default:
        return QVariant();
    }
}

QHash<int, QByteArray> TransferModel::roleNames() const
{
    return {
        {IdRole, "transferId"},
        {JidRole, "jid"},
        {FileNameRole, "fileName"},
        {FilePathRole, "filePath"},
        {FileSizeRole, "fileSize"},
        {DirectionRole, "direction"},
        {StateRole, "state"},
        {BytesTransferredRole, "bytesTransferred"},
        {ProgressRole, "progress"},
        {ErrorRole, "error"},
        {TransferRole, "transfer"}
    };
}

void TransferModel::addTransfer(Transfer *transfer)
{
    if (!transfer || m_transfersById.contains(transfer->id()))
        return;

    transfer->setParent(this);

    beginInsertRows(QModelIndex(), m_transfers.count(), m_transfers.count());
    m_transfers.append(transfer);
    m_transfersById.insert(transfer->id(), transfer);
    endInsertRows();

    // Connect to transfer signals for updates
    connect(transfer, &Transfer::stateChanged, this, [this, transfer]() {
        int idx = m_transfers.indexOf(transfer);
        if (idx >= 0) {
            QModelIndex modelIndex = createIndex(idx, 0);
            Q_EMIT dataChanged(modelIndex, modelIndex, {StateRole});
        }
    });

    connect(transfer, &Transfer::progressChanged, this, [this, transfer]() {
        int idx = m_transfers.indexOf(transfer);
        if (idx >= 0) {
            QModelIndex modelIndex = createIndex(idx, 0);
            Q_EMIT dataChanged(modelIndex, modelIndex, {BytesTransferredRole, ProgressRole});
        }
    });

    Q_EMIT countChanged();
}

void TransferModel::removeTransfer(const QString &id)
{
    Transfer *transfer = m_transfersById.value(id, nullptr);
    if (!transfer)
        return;

    int index = m_transfers.indexOf(transfer);
    if (index < 0)
        return;

    beginRemoveRows(QModelIndex(), index, index);
    m_transfers.removeAt(index);
    m_transfersById.remove(id);
    endRemoveRows();

    transfer->deleteLater();

    Q_EMIT countChanged();
}

Transfer* TransferModel::getTransfer(const QString &id) const
{
    return m_transfersById.value(id, nullptr);
}

void TransferModel::clear()
{
    if (m_transfers.isEmpty())
        return;

    beginResetModel();
    qDeleteAll(m_transfers);
    m_transfers.clear();
    m_transfersById.clear();
    endResetModel();

    Q_EMIT countChanged();
}

Transfer* TransferModel::at(int index) const
{
    if (index < 0 || index >= m_transfers.count())
        return nullptr;
    return m_transfers.at(index);
}
