#include "conversationmodel.h"
#include "message.h"

ConversationModel::ConversationModel(const QString &jid, QObject *parent)
    : QAbstractListModel(parent)
    , m_jid(jid)
    , m_unreadCount(0)
{
}

ConversationModel::~ConversationModel()
{
    qDeleteAll(m_messages);
}

int ConversationModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return m_messages.count();
}

QVariant ConversationModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_messages.count())
        return QVariant();

    Message *msg = m_messages.at(index.row());

    switch (role) {
    case IdRole:
        return msg->id();
    case FromRole:
        return msg->from();
    case ToRole:
        return msg->to();
    case BodyRole:
        return msg->body();
    case SubjectRole:
        return msg->subject();
    case TypeRole:
        return QVariant::fromValue(msg->type());
    case TimestampRole:
        return msg->timestamp();
    case OutgoingRole:
        return msg->isOutgoing();
    case DeliveredRole:
        return msg->isDelivered();
    case ReadRole:
        return msg->isRead();
    case EncryptedRole:
        return msg->isEncrypted();
    case MessageRole:
        return QVariant::fromValue(msg);
    default:
        return QVariant();
    }
}

QHash<int, QByteArray> ConversationModel::roleNames() const
{
    return {
        {IdRole, "messageId"},
        {FromRole, "from"},
        {ToRole, "to"},
        {BodyRole, "body"},
        {SubjectRole, "subject"},
        {TypeRole, "messageType"},
        {TimestampRole, "timestamp"},
        {OutgoingRole, "outgoing"},
        {DeliveredRole, "delivered"},
        {ReadRole, "read"},
        {EncryptedRole, "encrypted"},
        {MessageRole, "message"}
    };
}

QString ConversationModel::jid() const
{
    return m_jid;
}

int ConversationModel::unreadCount() const
{
    return m_unreadCount;
}

void ConversationModel::addMessage(Message *message)
{
    if (!message || m_messagesById.contains(message->id()))
        return;

    message->setParent(this);

    // Insert message sorted by timestamp
    int insertIndex = m_messages.count();
    for (int i = m_messages.count() - 1; i >= 0; --i) {
        if (m_messages.at(i)->timestamp() <= message->timestamp()) {
            insertIndex = i + 1;
            break;
        }
        insertIndex = i;
    }

    beginInsertRows(QModelIndex(), insertIndex, insertIndex);
    m_messages.insert(insertIndex, message);
    m_messagesById.insert(message->id(), message);
    endInsertRows();

    Q_EMIT countChanged();
    updateUnreadCount();

    // Connect to message signals
    connect(message, &Message::deliveredChanged, this, [this, message]() {
        updateMessage(message->id());
    });
    connect(message, &Message::readChanged, this, [this, message]() {
        updateMessage(message->id());
        updateUnreadCount();
    });
}

void ConversationModel::updateMessage(const QString &id)
{
    for (int i = 0; i < m_messages.count(); ++i) {
        if (m_messages.at(i)->id() == id) {
            QModelIndex modelIndex = createIndex(i, 0);
            Q_EMIT dataChanged(modelIndex, modelIndex);
            return;
        }
    }
}

Message* ConversationModel::getMessage(const QString &id) const
{
    return m_messagesById.value(id, nullptr);
}

void ConversationModel::clear()
{
    if (m_messages.isEmpty())
        return;

    beginResetModel();
    qDeleteAll(m_messages);
    m_messages.clear();
    m_messagesById.clear();
    endResetModel();

    Q_EMIT countChanged();
    m_unreadCount = 0;
    Q_EMIT unreadCountChanged();
}

Message* ConversationModel::at(int index) const
{
    if (index < 0 || index >= m_messages.count())
        return nullptr;
    return m_messages.at(index);
}

void ConversationModel::markAllAsRead()
{
    for (Message *msg : m_messages) {
        if (!msg->isOutgoing() && !msg->isRead()) {
            msg->setRead(true);
        }
    }
}

void ConversationModel::updateUnreadCount()
{
    int count = 0;
    for (const Message *msg : m_messages) {
        if (!msg->isOutgoing() && !msg->isRead()) {
            ++count;
        }
    }

    if (m_unreadCount != count) {
        m_unreadCount = count;
        Q_EMIT unreadCountChanged();
    }
}
