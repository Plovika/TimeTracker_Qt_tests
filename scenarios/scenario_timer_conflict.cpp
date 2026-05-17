#include "AppFacade.h"
#include <QCoreApplication>
#include <QDebug>

int main(int argc, char* argv[]) {
    QCoreApplication app(argc, argv);
    AppFacade tracker;
    tracker.clear();

    const int study = tracker.addTask("Учёба", "Повторить тему");
    const int work = tracker.addTask("Работа", "Написать код");

    const bool firstStarted = tracker.startTimer(study);
    const bool secondStarted = tracker.startTimer(work);

    qDebug().noquote() << "Сценарий 2: нельзя запустить два таймера одновременно";
    qDebug() << "Первый таймер запущен:" << firstStarted;
    qDebug() << "Второй таймер запущен:" << secondStarted;
    tracker.stopTimer(study);
    return 0;
}
