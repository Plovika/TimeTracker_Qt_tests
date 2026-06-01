#include "TaskManager.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QStandardPaths>

#include <utility>
TaskManager::TaskManager() {
    const QString appData = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(appData);
    m_storageFile = appData + QDir::separator() + "tasks.json";
}

TaskManager& TaskManager::instance() {
    static TaskManager manager;
    return manager;
}

void TaskManager::setStorageFile(const QString& filePath) {
    if (filePath.trimmed().isEmpty()) {
        return;
    }
    m_storageFile = QFileInfo(filePath).absoluteFilePath();
}

QString TaskManager::storageFile() const {
    return m_storageFile;
}

int TaskManager::nextId() const {
    int maxId = 0;
    for (const Task& task : m_tasks) {
        maxId = qMax(maxId, task.id());
    }
    return maxId + 1;
}

int TaskManager::addTask(const QString& title, const QString& description) {
    if (title.trimmed().isEmpty()) {
        return -1;
    }
    Task task(nextId(), title.trimmed(), description.trimmed());
    m_tasks.push_back(task);
    notifyObservers("Добавлена новая задача: " + task.title());
    save();
    return task.id();
}

bool TaskManager::addTask(const Task& task) {
    if (task.title().trimmed().isEmpty() || findTask(task.id()) != nullptr) {
        return false;
    }
    m_tasks.push_back(task);
    notifyObservers("Добавлена новая задача: " + task.title());
    save();
    return true;
}

bool TaskManager::editTask(int id, const QString& title, const QString& description) {
    Task* task = findTask(id);
    if (!task || !task->setTitle(title)) {
        return false;
    }
    task->setDescription(description);
    notifyObservers("Задача изменена: " + task->title());
    save();
    return true;
}

bool TaskManager::deleteTask(int id) {
    for (int i = 0; i < m_tasks.size(); ++i) {
        if (m_tasks[i].id() == id) {
            const QString title = m_tasks[i].title();
            m_tasks.removeAt(i);
            notifyObservers("Задача удалена: " + title);
            save();
            return true;
        }
    }
    return false;
}

bool TaskManager::markCompleted(int id) {
    Task* task = findTask(id);
    if (!task || !task->markCompleted()) {
        return false;
    }
    notifyObservers("Задача выполнена: " + task->title());
    save();
    return true;
}

bool TaskManager::startTimer(int id) {
    if (activeTaskId() != -1) {
        return false;
    }
    Task* task = findTask(id);
    if (!task || !task->start()) {
        return false;
    }
    notifyObservers("Таймер запущен: " + task->title());
    save();
    return true;
}

bool TaskManager::stopTimer(int id) {
    Task* task = findTask(id);
    if (!task || !task->isRunning()) {
        return false;
    }
    task->stop();
    notifyObservers("Таймер остановлен: " + task->title());
    save();
    return true;
}

Task* TaskManager::findTask(int id) {
    for (Task& task : m_tasks) {
        if (task.id() == id) {
            return &task;
        }
    }
    return nullptr;
}

const Task* TaskManager::findTask(int id) const {
    for (const Task& task : m_tasks) {
        if (task.id() == id) {
            return &task;
        }
    }
    return nullptr;
}

const QVector<Task>& TaskManager::tasks() const {
    return m_tasks;
}

int TaskManager::activeTaskId() const {
    for (const Task& task : m_tasks) {
        if (task.isRunning()) {
            return task.id();
        }
    }
    return -1;
}

qint64 TaskManager::totalSpentSeconds() const {
    qint64 total = 0;
    for (const Task& task : m_tasks) {
        total += task.spentSeconds();
    }
    return total;
}

int TaskManager::completedCount() const {
    int count = 0;
    for (const Task& task : m_tasks) {
        if (task.isCompleted()) {
            ++count;
        }
    }
    return count;
}

bool TaskManager::save() const {
    QFile file(m_storageFile);
    const QFileInfo fileInfo(file);
    if (!fileInfo.absolutePath().isEmpty()) {
        QDir().mkpath(fileInfo.absolutePath());
    }
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }
    QJsonArray array;
    for (const Task& task : m_tasks) {
        array.push_back(task.toJson());
    }
    file.write(QJsonDocument(array).toJson(QJsonDocument::Indented));
    return true;
}

bool TaskManager::load() {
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
    QVector<Task> loaded;
    for (const QJsonValue& value : document.array()) {
        if (value.isObject()) {
            loaded.push_back(Task::fromJson(value.toObject()));
        }
    }
    m_tasks = std::move(loaded);
    notifyObservers("Список задач загружен");
    return true;
}

void TaskManager::clear() {
    m_tasks.clear();
    notifyObservers("Список задач очищен");
}

void TaskManager::addObserver(Observer* observer) {
    if (!observer || m_observers.contains(observer)) {
        return;
    }
    m_observers.push_back(observer);
}

void TaskManager::removeObserver(Observer* observer) {
    m_observers.removeAll(observer);
}

void TaskManager::notifyObservers(const QString& message) {
    for (Observer* observer : m_observers) {
        if (observer) {
            observer->update(message);
        }
    }
}
