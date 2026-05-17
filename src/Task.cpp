#include "Task.h"

#include <QJsonValue>

#include <utility>
Task::Task() : m_createdAt(QDateTime::currentDateTime()) {}

Task::Task(int id, QString title, QString description)
    : m_id(id),
      m_title(std::move(title)),
      m_description(std::move(description)),
      m_createdAt(QDateTime::currentDateTime()) {}

int Task::id() const { return m_id; }
QString Task::title() const { return m_title; }
QString Task::description() const { return m_description; }
qint64 Task::spentSeconds() const { return m_spentSeconds; }
bool Task::isCompleted() const { return m_completed; }
bool Task::isRunning() const { return m_running; }
QDateTime Task::createdAt() const { return m_createdAt; }
QDateTime Task::startedAt() const { return m_startedAt; }

bool Task::setTitle(const QString& title) {
    const QString trimmed = title.trimmed();
    if (trimmed.isEmpty()) {
        return false;
    }
    m_title = trimmed;
    return true;
}

void Task::setDescription(const QString& description) {
    m_description = description.trimmed();
}

void Task::setSpentSeconds(qint64 seconds) {
    m_spentSeconds = seconds < 0 ? 0 : seconds;
}

void Task::setCompleted(bool completed) {
    m_completed = completed;
    if (completed) {
        m_running = false;
        m_startedAt = QDateTime();
    }
}

void Task::setCreatedAt(const QDateTime& dateTime) {
    if (dateTime.isValid()) {
        m_createdAt = dateTime;
    }
}

bool Task::start(const QDateTime& now) {
    if (m_running || m_completed || !now.isValid()) {
        return false;
    }
    m_running = true;
    m_startedAt = now;
    return true;
}

qint64 Task::stop(const QDateTime& now) {
    if (!m_running || !now.isValid() || !m_startedAt.isValid()) {
        return 0;
    }
    qint64 elapsed = m_startedAt.secsTo(now);
    if (elapsed < 0) {
        elapsed = 0;
    }
    m_spentSeconds += elapsed;
    m_running = false;
    m_startedAt = QDateTime();
    return elapsed;
}

bool Task::markCompleted(const QDateTime& now) {
    if (m_completed) {
        return false;
    }
    if (m_running) {
        stop(now);
    }
    m_completed = true;
    return true;
}

QString Task::formattedTime() const {
    qint64 seconds = m_spentSeconds;
    if (m_running && m_startedAt.isValid()) {
        qint64 current = m_startedAt.secsTo(QDateTime::currentDateTime());
        if (current > 0) {
            seconds += current;
        }
    }
    const qint64 hours = seconds / 3600;
    const qint64 minutes = (seconds % 3600) / 60;
    const qint64 sec = seconds % 60;
    return QString("%1:%2:%3")
        .arg(hours, 2, 10, QLatin1Char('0'))
        .arg(minutes, 2, 10, QLatin1Char('0'))
        .arg(sec, 2, 10, QLatin1Char('0'));
}

QJsonObject Task::toJson() const {
    QJsonObject object;
    object["id"] = m_id;
    object["title"] = m_title;
    object["description"] = m_description;
    object["spentSeconds"] = static_cast<double>(m_spentSeconds);
    object["completed"] = m_completed;
    object["running"] = m_running;
    object["createdAt"] = m_createdAt.toString(Qt::ISODate);
    object["startedAt"] = m_startedAt.toString(Qt::ISODate);
    return object;
}

Task Task::fromJson(const QJsonObject& object) {
    Task task(object.value("id").toInt(),
              object.value("title").toString(),
              object.value("description").toString());
    task.m_spentSeconds = qMax<qint64>(0, static_cast<qint64>(object.value("spentSeconds").toDouble()));
    task.m_completed = object.value("completed").toBool(false);
    task.m_running = object.value("running").toBool(false);
    task.m_createdAt = QDateTime::fromString(object.value("createdAt").toString(), Qt::ISODate);
    task.m_startedAt = QDateTime::fromString(object.value("startedAt").toString(), Qt::ISODate);
    if (!task.m_createdAt.isValid()) {
        task.m_createdAt = QDateTime::currentDateTime();
    }
    if (task.m_completed) {
        task.m_running = false;
        task.m_startedAt = QDateTime();
    }
    return task;
}
