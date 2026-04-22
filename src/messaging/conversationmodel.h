#ifndef QMLXMPP_CONVERSATIONMODEL_H
#define QMLXMPP_CONVERSATIONMODEL_H

#include <QAbstractListModel>
#include <QHash>

class Message;

class ConversationModel : public QAbstractListModel
{
    Q_OBJECT

    Q_PROPERTY(QString jid READ jid CONSTANT)
    Q_PROPERTY(int count READ rowCount NOTIFY countChanged)
    Q_PROPERTY(int unreadCount READ unreadCount NOTIFY unreadCountChanged)

public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        FromRole,
        ToRole,
        BodyRole,
        SubjectRole,
        TypeRole,
        TimestampRole,
        OutgoingRole,
        DeliveredRole,
        ReadRole,
        EncryptedRole,
        MessageRole
    };
    Q_ENUM(Roles)

    explicit ConversationModel(const QString &jid, QObject *parent = nullptr);
    ~ConversationModel() override;

    // QAbstractListModel interface
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    QString jid() const;
    int unreadCount() const;

    // Message management
    void addMessage(Message *message);
    void updateMessage(const QString &id);
    Message* getMessage(const QString &id) const;
    void clear();

    Q_INVOKABLE Message* at(int index) const;
    Q_INVOKABLE void markAllAsRead();

Q_SIGNALS:
    void countChanged();
    void unreadCountChanged();

private:
    void updateUnreadCount();

    QString m_jid;
    QList<Message*> m_messages;
    QHash<QString, Message*> m_messagesById;
    int m_unreadCount;
};

#endif // QMLXMPP_CONVERSATIONMODEL_H
