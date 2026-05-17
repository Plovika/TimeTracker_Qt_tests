#include "AppFacade.h"
#include "TaskManager.h"
#include <QCoreApplication>
#include <QDebug>
#include <QDir>

int main(int argc, char* argv[]) {
    QCoreApplication app(argc, argv);
    TaskManager::instance().setStorageFile(QDir::currentPath() + QDir::separator() + "scenario_tasks.json");
    AppFacade tracker;
    tracker.clear();
    tracker.addTask("Сохранение", "Проверить JSON-файл");
    tracker.save();
    tracker.clear();
    tracker.load();

    qDebug().noquote() << "Сценарий 4: локальное сохранение и загрузка";
    qDebug() << "Количество загруженных задач:" << tracker.tasks().size();
    return 0;
}
