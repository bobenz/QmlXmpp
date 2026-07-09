#ifndef QMLXMPP_ROOMPARTICIPANTMODEL_H
#define QMLXMPP_ROOMPARTICIPANTMODEL_H

#include <QAbstractListModel>
#include <QHash>

#include "types.h"

class RoomParticipantModel : public QAbstractListModel
{
    Q_OBJECT

    Q_PROPERTY(int count READ rowCount NOTIFY countChanged)

public:
    struct Participant {
        QString jid;           // Full JID (room@server/nickname)
        QString nickname;
        QString realJid;       // Actual JID if available
        QmlXmpp::Affiliation affiliation;
        QmlXmpp::Role role;
        QmlXmpp::PresenceStatus status;
        QString statusText;
    };

    enum Roles {
        JidRole = Qt::UserRole + 1,
        NicknameRole,
        RealJidRole,
        AffiliationRole,
        RoleRole,
        PresenceStatusRole,
        StatusTextRole
    };
    Q_ENUM(Roles)

    explicit RoomParticipantModel(QObject *parent = nullptr);

    // QAbstractListModel interface
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    // Participant management
    void addParticipant(const Participant &participant);
    void removeParticipant(const QString &jid);
    void updateParticipant(const Participant &participant);
    void clear();

    Q_INVOKABLE QString nicknameAt(int index) const;
    Q_INVOKABLE int indexOf(const QString &nickname) const;

Q_SIGNALS:
    void countChanged();

private:
    QList<Participant> m_participants;
    QHash<QString, int> m_indexByJid;
};

#endif // QMLXMPP_ROOMPARTICIPANTMODEL_H
