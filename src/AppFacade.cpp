#include "AppFacade.h"

#include "Statistics.h"

AppFacade::AppFacade() : m_manager(TaskManager::instance()) {}

int AppFacade::addTask(const QString& title, const QString& description) {
    return m_manager.addTask(title, description);
}

bool AppFacade::editTask(int id, const QString& title, const QString& description) {
    return m_manager.editTask(id, title, description);
}

bool AppFacade::deleteTask(int id) {
    return m_manager.deleteTask(id);
}

bool AppFacade::markCompleted(int id) {
    return m_manager.markCompleted(id);
}

bool AppFacade::startTimer(int id) {
    return m_manager.startTimer(id);
}

bool AppFacade::stopTimer(int id) {
    return m_manager.stopTimer(id);
}

const QVector<Task>& AppFacade::tasks() const {
    return m_manager.tasks();
}

QString AppFacade::statisticsText() const {
    TotalTimeStrategy totalTime;
    CompletedTasksStrategy completed;
    return totalTime.calculate(m_manager.tasks()) + "\n" + completed.calculate(m_manager.tasks());
}

QString AppFacade::reportText(const QString& type) const {
    auto report = ReportFactory::createReport(type);
    return report ? report->generateText(m_manager.tasks()) : "Неизвестный тип отчёта";
}

bool AppFacade::exportReportPdf(const QString& type, const QString& filePath) const {
    auto report = ReportFactory::createReport(type);
    return report ? report->exportPdf(filePath, m_manager.tasks()) : false;
}

bool AppFacade::save() const {
    return m_manager.save();
}

bool AppFacade::load() {
    return m_manager.load();
}

void AppFacade::clear() {
    m_manager.clear();
}
