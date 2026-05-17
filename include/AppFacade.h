#pragma once

#include "Reports.h"
#include "TaskManager.h"

#include <QString>
#include <QVector>

class AppFacade {
public:
    AppFacade();

    int addTask(const QString& title, const QString& description = QString());
    bool editTask(int id, const QString& title, const QString& description);
    bool deleteTask(int id);
    bool markCompleted(int id);
    bool startTimer(int id);
    bool stopTimer(int id);

    const QVector<Task>& tasks() const;
    QString statisticsText() const;
    QString reportText(const QString& type) const;
    bool exportReportPdf(const QString& type, const QString& filePath) const;

    bool save() const;
    bool load();
    void clear();

private:
    TaskManager& m_manager;
};
