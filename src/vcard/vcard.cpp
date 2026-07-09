#include "vcard.h"

#include <QFile>
#include <QMimeDatabase>
#include <QMimeType>

VCard::VCard(QObject *parent)
    : QObject(parent)
{
}

QString VCard::jid() const
{
    return m_jid;
}

QString VCard::fullName() const
{
    return m_fullName;
}

QString VCard::firstName() const
{
    return m_firstName;
}

QString VCard::lastName() const
{
    return m_lastName;
}

QString VCard::middleName() const
{
    return m_middleName;
}

QString VCard::nickname() const
{
    return m_nickname;
}

QString VCard::email() const
{
    return m_email;
}

QDate VCard::birthday() const
{
    return m_birthday;
}

QString VCard::description() const
{
    return m_description;
}

QUrl VCard::url() const
{
    return m_url;
}

QUrl VCard::photoUrl() const
{
    return m_photoUrl;
}

QByteArray VCard::photo() const
{
    return m_photo;
}

QString VCard::photoType() const
{
    return m_photoType;
}

void VCard::setJid(const QString &jid)
{
    if (m_jid != jid) {
        m_jid = jid;
        Q_EMIT jidChanged();
    }
}

void VCard::setFullName(const QString &fullName)
{
    if (m_fullName != fullName) {
        m_fullName = fullName;
        Q_EMIT fullNameChanged();
    }
}

void VCard::setFirstName(const QString &firstName)
{
    if (m_firstName != firstName) {
        m_firstName = firstName;
        Q_EMIT firstNameChanged();
    }
}

void VCard::setLastName(const QString &lastName)
{
    if (m_lastName != lastName) {
        m_lastName = lastName;
        Q_EMIT lastNameChanged();
    }
}

void VCard::setMiddleName(const QString &middleName)
{
    if (m_middleName != middleName) {
        m_middleName = middleName;
        Q_EMIT middleNameChanged();
    }
}

void VCard::setNickname(const QString &nickname)
{
    if (m_nickname != nickname) {
        m_nickname = nickname;
        Q_EMIT nicknameChanged();
    }
}

void VCard::setEmail(const QString &email)
{
    if (m_email != email) {
        m_email = email;
        Q_EMIT emailChanged();
    }
}

void VCard::setBirthday(const QDate &birthday)
{
    if (m_birthday != birthday) {
        m_birthday = birthday;
        Q_EMIT birthdayChanged();
    }
}

void VCard::setDescription(const QString &description)
{
    if (m_description != description) {
        m_description = description;
        Q_EMIT descriptionChanged();
    }
}

void VCard::setUrl(const QUrl &url)
{
    if (m_url != url) {
        m_url = url;
        Q_EMIT urlChanged();
    }
}

void VCard::setPhoto(const QByteArray &photo)
{
    if (m_photo != photo) {
        m_photo = photo;
        updatePhotoUrl();
        Q_EMIT photoChanged();
    }
}

void VCard::setPhotoType(const QString &type)
{
    if (m_photoType != type) {
        m_photoType = type;
        updatePhotoUrl();
        Q_EMIT photoTypeChanged();
    }
}

void VCard::setPhotoFromFile(const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly))
        return;

    QByteArray data = file.readAll();
    file.close();

    // Detect MIME type
    QMimeDatabase db;
    QMimeType mimeType = db.mimeTypeForData(data);

    setPhotoType(mimeType.name());
    setPhoto(data);
}

void VCard::clear()
{
    setJid(QString());
    setFullName(QString());
    setFirstName(QString());
    setLastName(QString());
    setMiddleName(QString());
    setNickname(QString());
    setEmail(QString());
    setBirthday(QDate());
    setDescription(QString());
    setUrl(QUrl());
    setPhoto(QByteArray());
    setPhotoType(QString());
}

void VCard::updatePhotoUrl()
{
    if (m_photo.isEmpty()) {
        if (!m_photoUrl.isEmpty()) {
            m_photoUrl = QUrl();
            Q_EMIT photoUrlChanged();
        }
        return;
    }

    // Create data URL for the photo
    QString mimeType = m_photoType.isEmpty() ? "image/png" : m_photoType;
    QString dataUrl = QString("data:%1;base64,%2")
                          .arg(mimeType)
                          .arg(QString::fromLatin1(m_photo.toBase64()));

    QUrl newUrl(dataUrl);
    if (m_photoUrl != newUrl) {
        m_photoUrl = newUrl;
        Q_EMIT photoUrlChanged();
    }
}
