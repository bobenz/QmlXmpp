#include "roomparticipantmodel.h"

RoomParticipantModel::RoomParticipantModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int RoomParticipantModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return m_participants.count();
}

QVariant RoomParticipantModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_participants.count())
        return QVariant();

    const Participant &participant = m_participants.at(index.row());

    switch (role) {
    case JidRole:
        return participant.jid;
    case NicknameRole:
        return participant.nickname;
    case RealJidRole:
        return participant.realJid;
    case AffiliationRole:
        return QVariant::fromValue(participant.affiliation);
    case RoleRole:
        return QVariant::fromValue(participant.role);
    case PresenceStatusRole:
        return QVariant::fromValue(participant.status);
    case StatusTextRole:
        return participant.statusText;
    default:
        return QVariant();
    }
}

QHash<int, QByteArray> RoomParticipantModel::roleNames() const
{
    return {
        {JidRole, "jid"},
        {NicknameRole, "nickname"},
        {RealJidRole, "realJid"},
        {AffiliationRole, "affiliation"},
        {RoleRole, "role"},
        {PresenceStatusRole, "presenceStatus"},
        {StatusTextRole, "statusText"}
    };
}

void RoomParticipantModel::addParticipant(const Participant &participant)
{
    if (m_indexByJid.contains(participant.jid))
        return;

    beginInsertRows(QModelIndex(), m_participants.count(), m_participants.count());
    m_indexByJid.insert(participant.jid, m_participants.count());
    m_participants.append(participant);
    endInsertRows();

    Q_EMIT countChanged();
}

void RoomParticipantModel::removeParticipant(const QString &jid)
{
    if (!m_indexByJid.contains(jid))
        return;

    int index = m_indexByJid.value(jid);

    beginRemoveRows(QModelIndex(), index, index);
    m_participants.removeAt(index);
    m_indexByJid.remove(jid);

    // Update indices
    for (auto it = m_indexByJid.begin(); it != m_indexByJid.end(); ++it) {
        if (it.value() > index) {
            it.value()--;
        }
    }

    endRemoveRows();

    Q_EMIT countChanged();
}

void RoomParticipantModel::updateParticipant(const Participant &participant)
{
    if (!m_indexByJid.contains(participant.jid))
        return;

    int index = m_indexByJid.value(participant.jid);
    m_participants[index] = participant;

    QModelIndex modelIndex = createIndex(index, 0);
    Q_EMIT dataChanged(modelIndex, modelIndex);
}

void RoomParticipantModel::clear()
{
    if (m_participants.isEmpty())
        return;

    beginResetModel();
    m_participants.clear();
    m_indexByJid.clear();
    endResetModel();

    Q_EMIT countChanged();
}

QString RoomParticipantModel::nicknameAt(int index) const
{
    if (index < 0 || index >= m_participants.count())
        return QString();
    return m_participants.at(index).nickname;
}

int RoomParticipantModel::indexOf(const QString &nickname) const
{
    for (int i = 0; i < m_participants.count(); ++i) {
        if (m_participants.at(i).nickname == nickname)
            return i;
    }
    return -1;
}
