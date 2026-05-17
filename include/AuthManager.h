#pragma once

#include <QString>
#include <QVector>

struct UserAccount {
    QString login;
    QString password;
};

class AuthManager {
public:
    static AuthManager& instance();
    AuthManager(const AuthManager&) = delete;
    AuthManager& operator=(const AuthManager&) = delete;

    void setStorageFile(const QString& filePath);
    QString storageFile() const;

    bool registerUser(const QString& login, const QString& password, QString* error = nullptr);
    bool loginUser(const QString& login, const QString& password, QString* error = nullptr) const;
    bool userExists(const QString& login) const;
    int userCount() const;

    bool save() const;
    bool load();
    void clear();

private:
    AuthManager();
    QVector<UserAccount> m_users;
    QString m_storageFile;
};
