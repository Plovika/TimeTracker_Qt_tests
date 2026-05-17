#include "AppFacade.h"
#include <QCoreApplication>
#include <QDebug>

int main(int argc, char* argv[]) {
    QCoreApplication app(argc, argv);
    AppFacade tracker;
    tracker.clear();

    const int first = tracker.addTask("Лабораторная", "Выполнить задания");
    const int second = tracker.addTask("Конспект", "Подготовить ответы");
    tracker.markCompleted(first);
    Q_UNUSED(second);

    qDebug().noquote() << "Сценарий 3: статистика и дневной отчёт";
    qDebug().noquote() << tracker.statisticsText();
    qDebug().noquote() << tracker.reportText("day");
    return 0;
}
