#ifndef QMLXMPP_ROSTERMODEL_H
#define QMLXMPP_ROSTERMODEL_H

#include <QAbstractListModel>
#include <QHash>

class RosterItem;

class RosterModel : public QAbstractListModel
{
    Q_OBJECT

    Q_PROPERTY(int count READ rowCount NOTIFY countChanged)

public:
    enum Roles {
        JidRole = Qt::UserRole + 1,
        NameRole,
        GroupsRole,
        SubscriptionRole,
        PresenceStatusRole,
        StatusTextRole,
        AvatarUrlRole,
        AvailableRole,
        ItemRole
    };
    Q_ENUM(Roles)

    explicit RosterModel(QObject *parent = nullptr);
    ~RosterModel() override;

    // QAbstractListModel interface
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    // Item management
    void addItem(RosterItem *item);
    void removeItem(const QString &jid);
    void updateItem(const QString &jid);
    RosterItem* getItem(const QString &jid) const;
    void clear();

    Q_INVOKABLE RosterItem* at(int index) const;
    Q_INVOKABLE int indexOf(const QString &jid) const;

Q_SIGNALS:
    void countChanged();

private:
    QList<RosterItem*> m_items;
    QHash<QString, RosterItem*> m_itemsByJid;
};

#endif // QMLXMPP_ROSTERMODEL_H
