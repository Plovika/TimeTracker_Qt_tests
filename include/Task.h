#pragma once

#include <QDateTime>
#include <QJsonObject>
#include <QString>

class Task {
public:
    Task();
    Task(int id, QString title, QString description = QString());

    int id() const;
    QString title() const;
    QString description() const;
    qint64 spentSeconds() const;
    bool isCompleted() const;
    bool isRunning() const;
    QDateTime createdAt() const;
    QDateTime startedAt() const;

    bool setTitle(const QString& title);
    void setDescription(const QString& description);
    void setSpentSeconds(qint64 seconds);
    void setCompleted(bool completed);
    void setCreatedAt(const QDateTime& dateTime);

    bool start(const QDateTime& now = QDateTime::currentDateTime());
    qint64 stop(const QDateTime& now = QDateTime::currentDateTime());
    bool markCompleted(const QDateTime& now = QDateTime::currentDateTime());

    QString formattedTime() const;

    QJsonObject toJson() const;
    static Task fromJson(const QJsonObject& object);

private:
    int m_id = 0;
    QString m_title;
    QString m_description;
    qint64 m_spentSeconds = 0;
    bool m_completed = false;
    bool m_running = false;
    QDateTime m_createdAt;
    QDateTime m_startedAt;
};
