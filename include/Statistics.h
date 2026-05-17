#pragma once

#include "Task.h"

#include <QString>
#include <QVector>

class StatisticsStrategy {
public:
    virtual ~StatisticsStrategy() = default;
    virtual QString calculate(const QVector<Task>& tasks) const = 0;
};

class TotalTimeStrategy final : public StatisticsStrategy {
public:
    QString calculate(const QVector<Task>& tasks) const override;
    static qint64 totalSeconds(const QVector<Task>& tasks);
};

class CompletedTasksStrategy final : public StatisticsStrategy {
public:
    QString calculate(const QVector<Task>& tasks) const override;
    static int completedCount(const QVector<Task>& tasks);
};
