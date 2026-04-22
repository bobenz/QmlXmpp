#ifndef QMLXMPP_ROOMMODEL_H
#define QMLXMPP_ROOMMODEL_H

#include <QAbstractListModel>
#include <QHash>

class Room;

class RoomModel : public QAbstractListModel
{
    Q_OBJECT

    Q_PROPERTY(int count READ rowCount NOTIFY countChanged)

public:
    enum Roles {
        JidRole = Qt::UserRole + 1,
        NameRole,
        SubjectRole,
        NicknameRole,
        JoinedRole,
        ParticipantCountRole,
        RoomRole
    };
    Q_ENUM(Roles)

    explicit RoomModel(QObject *parent = nullptr);
    ~RoomModel() override;

    // QAbstractListModel interface
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    // Room management
    void addRoom(Room *room);
    void removeRoom(const QString &jid);
    Room* getRoom(const QString &jid) const;
    void clear();

    Q_INVOKABLE Room* at(int index) const;
    Q_INVOKABLE int indexOf(const QString &jid) const;

Q_SIGNALS:
    void countChanged();

private:
    QList<Room*> m_rooms;
    QHash<QString, Room*> m_roomsByJid;
};

#endif // QMLXMPP_ROOMMODEL_H
