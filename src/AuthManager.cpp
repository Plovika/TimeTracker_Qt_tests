#include "AuthManager.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QStandardPaths>

#include <utility>
AuthManager::AuthManager() {
    const QString appData = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(appData);
    m_storageFile = appData + QDir::separator() + "users.json";
}

AuthManager& AuthManager::instance() {
    static AuthManager auth;
    return auth;
}

void AuthManager::setStorageFile(const QString& filePath) {
    if (filePath.trimmed().isEmpty()) {
        return;
    }
    m_storageFile = QFileInfo(filePath).absoluteFilePath();
}

QString AuthManager::storageFile() const {
    return m_storageFile;
}

bool AuthManager::registerUser(const QString& login, const QString& password, QString* error) {
    const QString trimmedLogin = login.trimmed();
    if (trimmedLogin.isEmpty()) {
        if (error) *error = "Введите логин.";
        return false;
    }
    if (password.trimmed().isEmpty()) {
        if (error) *error = "Введите пароль.";
        return false;
    }
    if (userExists(trimmedLogin)) {
        if (error) *error = "Пользователь с таким логином уже существует.";
        return false;
    }
    m_users.push_back({trimmedLogin, password});
    save();
    if (error) error->clear();
    return true;
}

bool AuthManager::loginUser(const QString& login, const QString& password, QString* error) const {
    const QString trimmedLogin = login.trimmed();
    for (const UserAccount& user : m_users) {
        if (user.login == trimmedLogin && user.password == password) {
            if (error) error->clear();
            return true;
        }
    }
    if (error) *error = "Неверный логин или пароль.";
    return false;
}

bool AuthManager::userExists(const QString& login) const {
    const QString trimmedLogin = login.trimmed();
    for (const UserAccount& user : m_users) {
        if (user.login == trimmedLogin) {
            return true;
        }
    }
    return false;
}

int AuthManager::userCount() const {
    return m_users.size();
}

bool AuthManager::save() const {
    QFile file(m_storageFile);
    const QFileInfo info(file);
    if (!info.absolutePath().isEmpty()) {
        QDir().mkpath(info.absolutePath());
    }
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }
    QJsonArray array;
    for (const UserAccount& user : m_users) {
        QJsonObject object;
        object["login"] = user.login;
        object["password"] = user.password;
        array.push_back(object);
    }
    file.write(QJsonDocument(array).toJson(QJsonDocument::Indented));
    return true;
}

bool AuthManager::load() {
    QFile file(m_storageFile);
    if (!file.exists()) {
        return true;
    }
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }
    QJsonParseError error;
    const QJsonDocument document = QJsonDocument::fromJson(file.readAll(), &error);
    if (error.error != QJsonParseError::NoError || !document.isArray()) {
        return false;
    }
    QVector<UserAccount> users;
    for (const QJsonValue& value : document.array()) {
        const QJsonObject object = value.toObject();
        const QString login = object.value("login").toString();
        const QString password = object.value("password").toString();
        if (!login.trimmed().isEmpty() && !password.isEmpty()) {
            users.push_back({login, password});
        }
    }
    m_users = std::move(users);
    return true;
}

void AuthManager::clear() {
    m_users.clear();
}
