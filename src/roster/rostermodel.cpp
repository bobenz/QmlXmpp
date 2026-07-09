#include "rostermodel.h"
#include "rosteritem.h"

RosterModel::RosterModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

RosterModel::~RosterModel()
{
    qDeleteAll(m_items);
}

int RosterModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return m_items.count();
}

QVariant RosterModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_items.count())
        return QVariant();

    RosterItem *item = m_items.at(index.row());

    switch (role) {
    case JidRole:
        return item->jid();
    case NameRole:
        return item->name();
    case GroupsRole:
        return item->groups();
    case SubscriptionRole:
        return QVariant::fromValue(item->subscription());
    case PresenceStatusRole:
        return QVariant::fromValue(item->presenceStatus());
    case StatusTextRole:
        return item->statusText();
    case AvatarUrlRole:
        return item->avatarUrl();
    case AvailableRole:
        return item->isAvailable();
    case ItemRole:
        return QVariant::fromValue(item);
    default:
        return QVariant();
    }
}

QHash<int, QByteArray> RosterModel::roleNames() const
{
    return {
        {JidRole, "jid"},
        {NameRole, "name"},
        {GroupsRole, "groups"},
        {SubscriptionRole, "subscription"},
        {PresenceStatusRole, "presenceStatus"},
        {StatusTextRole, "statusText"},
        {AvatarUrlRole, "avatarUrl"},
        {AvailableRole, "available"},
        {ItemRole, "item"}
    };
}

void RosterModel::addItem(RosterItem *item)
{
    if (!item || m_itemsByJid.contains(item->jid()))
        return;

    item->setParent(this);

    beginInsertRows(QModelIndex(), m_items.count(), m_items.count());
    m_items.append(item);
    m_itemsByJid.insert(item->jid(), item);
    endInsertRows();

    Q_EMIT countChanged();
}

void RosterModel::removeItem(const QString &jid)
{
    int index = indexOf(jid);
    if (index < 0)
        return;

    beginRemoveRows(QModelIndex(), index, index);
    RosterItem *item = m_items.takeAt(index);
    m_itemsByJid.remove(jid);
    delete item;
    endRemoveRows();

    Q_EMIT countChanged();
}

void RosterModel::updateItem(const QString &jid)
{
    int index = indexOf(jid);
    if (index < 0)
        return;

    QModelIndex modelIndex = createIndex(index, 0);
    Q_EMIT dataChanged(modelIndex, modelIndex);
}

RosterItem* RosterModel::getItem(const QString &jid) const
{
    return m_itemsByJid.value(jid, nullptr);
}

void RosterModel::clear()
{
    if (m_items.isEmpty())
        return;

    beginResetModel();
    qDeleteAll(m_items);
    m_items.clear();
    m_itemsByJid.clear();
    endResetModel();

    Q_EMIT countChanged();
}

RosterItem* RosterModel::at(int index) const
{
    if (index < 0 || index >= m_items.count())
        return nullptr;
    return m_items.at(index);
}

int RosterModel::indexOf(const QString &jid) const
{
    for (int i = 0; i < m_items.count(); ++i) {
        if (m_items.at(i)->jid() == jid)
            return i;
    }
    return -1;
}
