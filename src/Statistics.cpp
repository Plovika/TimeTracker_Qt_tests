#include "Statistics.h"

QString TotalTimeStrategy::calculate(const QVector<Task>& tasks) const {
    const qint64 seconds = totalSeconds(tasks);
    return QString("Общее затраченное время: %1 минут %2 секунд")
        .arg(seconds / 60)
        .arg(seconds % 60);
}

qint64 TotalTimeStrategy::totalSeconds(const QVector<Task>& tasks) {
    qint64 total = 0;
    for (const Task& task : tasks) {
        total += task.spentSeconds();
    }
    return total;
}

QString CompletedTasksStrategy::calculate(const QVector<Task>& tasks) const {
    return QString("Количество выполненных задач: %1").arg(completedCount(tasks));
}

int CompletedTasksStrategy::completedCount(const QVector<Task>& tasks) {
    int count = 0;
    for (const Task& task : tasks) {
        if (task.isCompleted()) {
            ++count;
        }
    }
    return count;
}
