#include "AppFacade.h"
#include <QCoreApplication>
#include <QDebug>

int main(int argc, char* argv[]) {
    QCoreApplication app(argc, argv);
    AppFacade tracker;
    tracker.clear();

    const int id = tracker.addTask("Учёба", "Сделать практику");
    tracker.markCompleted(id);

    qDebug().noquote() << "Сценарий 1: создание и выполнение задачи";
    qDebug().noquote() << tracker.statisticsText();
    return 0;
}
