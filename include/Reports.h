#pragma once

#include "Task.h"

#include <memory>
#include <QString>
#include <QVector>

class Report {
public:
    virtual ~Report() = default;
    virtual QString reportName() const = 0;
    virtual QString generateText(const QVector<Task>& tasks) const = 0;
    bool exportPdf(const QString& filePath, const QVector<Task>& tasks) const;
};

class DayReport final : public Report {
public:
    QString reportName() const override;
    QString generateText(const QVector<Task>& tasks) const override;
};

class WeekReport final : public Report {
public:
    QString reportName() const override;
    QString generateText(const QVector<Task>& tasks) const override;
};

class ReportFactory {
public:
    static std::unique_ptr<Report> createReport(const QString& type);
};
