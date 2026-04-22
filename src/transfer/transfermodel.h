#ifndef QMLXMPP_TRANSFERMODEL_H
#define QMLXMPP_TRANSFERMODEL_H

#include <QAbstractListModel>
#include <QHash>

class Transfer;

class TransferModel : public QAbstractListModel
{
    Q_OBJECT

    Q_PROPERTY(int count READ rowCount NOTIFY countChanged)

public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        JidRole,
        FileNameRole,
        FilePathRole,
        FileSizeRole,
        DirectionRole,
        StateRole,
        BytesTransferredRole,
        ProgressRole,
        ErrorRole,
        TransferRole
    };
    Q_ENUM(Roles)

    explicit TransferModel(QObject *parent = nullptr);
    ~TransferModel() override;

    // QAbstractListModel interface
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    // Transfer management
    void addTransfer(Transfer *transfer);
    void removeTransfer(const QString &id);
    Transfer* getTransfer(const QString &id) const;
    void clear();

    Q_INVOKABLE Transfer* at(int index) const;

Q_SIGNALS:
    void countChanged();

private:
    QList<Transfer*> m_transfers;
    QHash<QString, Transfer*> m_transfersById;
};

#endif // QMLXMPP_TRANSFERMODEL_H
