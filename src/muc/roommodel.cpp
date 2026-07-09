#include "roommodel.h"
#include "room.h"
#include "roomparticipantmodel.h"

RoomModel::RoomModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

RoomModel::~RoomModel()
{
    // Rooms are owned by MucManager, not by this model
}

int RoomModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return m_rooms.count();
}

QVariant RoomModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_rooms.count())
        return QVariant();

    Room *room = m_rooms.at(index.row());

    switch (role) {
    case JidRole:
        return room->jid();
    case NameRole:
        return room->name();
    case SubjectRole:
        return room->subject();
    case NicknameRole:
        return room->nickname();
    case JoinedRole:
        return room->isJoined();
    case ParticipantCountRole:
        return room->participants()->rowCount();
    case RoomRole:
        return QVariant::fromValue(room);
    default:
        return QVariant();
    }
}

QHash<int, QByteArray> RoomModel::roleNames() const
{
    return {
        {JidRole, "jid"},
        {NameRole, "name"},
        {SubjectRole, "subject"},
        {NicknameRole, "nickname"},
        {JoinedRole, "joined"},
        {ParticipantCountRole, "participantCount"},
        {RoomRole, "room"}
    };
}

void RoomModel::addRoom(Room *room)
{
    if (!room || m_roomsByJid.contains(room->jid()))
        return;

    beginInsertRows(QModelIndex(), m_rooms.count(), m_rooms.count());
    m_rooms.append(room);
    m_roomsByJid.insert(room->jid(), room);
    endInsertRows();

    // Connect to room signals for updates
    connect(room, &Room::joinedChanged, this, [this, room]() {
        int idx = indexOf(room->jid());
        if (idx >= 0) {
            QModelIndex modelIndex = createIndex(idx, 0);
            Q_EMIT dataChanged(modelIndex, modelIndex);
        }
    });

    connect(room, &Room::subjectChanged, this, [this, room]() {
        int idx = indexOf(room->jid());
        if (idx >= 0) {
            QModelIndex modelIndex = createIndex(idx, 0);
            Q_EMIT dataChanged(modelIndex, modelIndex, {SubjectRole});
        }
    });

    Q_EMIT countChanged();
}

void RoomModel::removeRoom(const QString &jid)
{
    int index = indexOf(jid);
    if (index < 0)
        return;

    beginRemoveRows(QModelIndex(), index, index);
    Room *room = m_rooms.takeAt(index);
    m_roomsByJid.remove(jid);
    endRemoveRows();

    Q_EMIT countChanged();

    // Note: Room deletion is handled by MucManager
}

Room* RoomModel::getRoom(const QString &jid) const
{
    return m_roomsByJid.value(jid, nullptr);
}

void RoomModel::clear()
{
    if (m_rooms.isEmpty())
        return;

    beginResetModel();
    m_rooms.clear();
    m_roomsByJid.clear();
    endResetModel();

    Q_EMIT countChanged();
}

Room* RoomModel::at(int index) const
{
    if (index < 0 || index >= m_rooms.count())
        return nullptr;
    return m_rooms.at(index);
}

int RoomModel::indexOf(const QString &jid) const
{
    for (int i = 0; i < m_rooms.count(); ++i) {
        if (m_rooms.at(i)->jid() == jid)
            return i;
    }
    return -1;
}
