#pragma once

#include "Observer.h"
#include "Task.h"

#include <QVector>
#include <QString>

class TaskManager {
public:
    TaskManager(const TaskManager&) = delete;
    TaskManager& operator=(const TaskManager&) = delete;

    static TaskManager& instance();

    void setStorageFile(const QString& filePath);
    QString storageFile() const;

    int addTask(const QString& title, const QString& description = QString());
    bool addTask(const Task& task);
    bool editTask(int id, const QString& title, const QString& description);
    bool deleteTask(int id);
    bool markCompleted(int id);
    bool startTimer(int id);
    bool stopTimer(int id);

    Task* findTask(int id);
    const Task* findTask(int id) const;
    const QVector<Task>& tasks() const;

    int activeTaskId() const;
    qint64 totalSpentSeconds() const;
    int completedCount() const;

    bool save() const;
    bool load();
    void clear();

    void addObserver(Observer* observer);
    void removeObserver(Observer* observer);
    void notifyObservers(const QString& message);

private:
    TaskManager();
    int nextId() const;

    QVector<Task> m_tasks;
    QVector<Observer*> m_observers;
    QString m_storageFile;
};
