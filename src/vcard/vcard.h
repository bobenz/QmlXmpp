#ifndef QMLXMPP_VCARD_H
#define QMLXMPP_VCARD_H

#include <QObject>
#include <QString>
#include <QUrl>
#include <QDate>
#include <QByteArray>

class VCard : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QString jid READ jid WRITE setJid NOTIFY jidChanged)
    Q_PROPERTY(QString fullName READ fullName WRITE setFullName NOTIFY fullNameChanged)
    Q_PROPERTY(QString firstName READ firstName WRITE setFirstName NOTIFY firstNameChanged)
    Q_PROPERTY(QString lastName READ lastName WRITE setLastName NOTIFY lastNameChanged)
    Q_PROPERTY(QString middleName READ middleName WRITE setMiddleName NOTIFY middleNameChanged)
    Q_PROPERTY(QString nickname READ nickname WRITE setNickname NOTIFY nicknameChanged)
    Q_PROPERTY(QString email READ email WRITE setEmail NOTIFY emailChanged)
    Q_PROPERTY(QDate birthday READ birthday WRITE setBirthday NOTIFY birthdayChanged)
    Q_PROPERTY(QString description READ description WRITE setDescription NOTIFY descriptionChanged)
    Q_PROPERTY(QUrl url READ url WRITE setUrl NOTIFY urlChanged)
    Q_PROPERTY(QUrl photoUrl READ photoUrl NOTIFY photoUrlChanged)
    Q_PROPERTY(QByteArray photo READ photo WRITE setPhoto NOTIFY photoChanged)
    Q_PROPERTY(QString photoType READ photoType WRITE setPhotoType NOTIFY photoTypeChanged)

public:
    explicit VCard(QObject *parent = nullptr);

    QString jid() const;
    QString fullName() const;
    QString firstName() const;
    QString lastName() const;
    QString middleName() const;
    QString nickname() const;
    QString email() const;
    QDate birthday() const;
    QString description() const;
    QUrl url() const;
    QUrl photoUrl() const;
    QByteArray photo() const;
    QString photoType() const;

    void setJid(const QString &jid);
    void setFullName(const QString &fullName);
    void setFirstName(const QString &firstName);
    void setLastName(const QString &lastName);
    void setMiddleName(const QString &middleName);
    void setNickname(const QString &nickname);
    void setEmail(const QString &email);
    void setBirthday(const QDate &birthday);
    void setDescription(const QString &description);
    void setUrl(const QUrl &url);
    void setPhoto(const QByteArray &photo);
    void setPhotoType(const QString &type);

    Q_INVOKABLE void setPhotoFromFile(const QString &filePath);
    Q_INVOKABLE void clear();

Q_SIGNALS:
    void jidChanged();
    void fullNameChanged();
    void firstNameChanged();
    void lastNameChanged();
    void middleNameChanged();
    void nicknameChanged();
    void emailChanged();
    void birthdayChanged();
    void descriptionChanged();
    void urlChanged();
    void photoUrlChanged();
    void photoChanged();
    void photoTypeChanged();

private:
    void updatePhotoUrl();

    QString m_jid;
    QString m_fullName;
    QString m_firstName;
    QString m_lastName;
    QString m_middleName;
    QString m_nickname;
    QString m_email;
    QDate m_birthday;
    QString m_description;
    QUrl m_url;
    QByteArray m_photo;
    QString m_photoType;
    QUrl m_photoUrl;
};

#endif // QMLXMPP_VCARD_H
