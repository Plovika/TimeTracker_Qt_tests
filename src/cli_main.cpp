#include "AppFacade.h"
#include "TaskManager.h"

#include <QCommandLineParser>
#include <QDir>
#include <QFileInfo>
#include <QGuiApplication>
#include <QTextStream>

namespace {

QString normalizeToken(const QString& value) {
    return value.trimmed().toLower().replace(QLatin1Char('_'), QLatin1Char('-'));
}

void printLine(const QString& text = QString()) {
    QTextStream(stdout) << text << Qt::endl;
}

void printError(const QString& text) {
    QTextStream(stderr) << text << Qt::endl;
}

int runCreateAndComplete(AppFacade& tracker) {
    tracker.clear();
    const int id = tracker.addTask("Учёба", "Сделать практику");
    tracker.markCompleted(id);

    printLine("Сценарий 1: создание и выполнение задачи");
    printLine(tracker.statisticsText());
    return 0;
}

int runTimerConflict(AppFacade& tracker) {
    tracker.clear();
    const int study = tracker.addTask("Учёба", "Повторить тему");
    const int work = tracker.addTask("Работа", "Написать код");

    const bool firstStarted = tracker.startTimer(study);
    const bool secondStarted = tracker.startTimer(work);

    printLine("Сценарий 2: нельзя запустить два таймера одновременно");
    printLine(QString("Первый таймер запущен: %1").arg(firstStarted ? "true" : "false"));
    printLine(QString("Второй таймер запущен: %1").arg(secondStarted ? "true" : "false"));
    tracker.stopTimer(study);
    return secondStarted ? 1 : 0;
}

int runStatisticsAndReport(AppFacade& tracker) {
    tracker.clear();
    const int first = tracker.addTask("Лабораторная", "Выполнить задания");
    tracker.addTask("Конспект", "Подготовить ответы");
    tracker.markCompleted(first);

    printLine("Сценарий 3: статистика и дневной отчёт");
    printLine(tracker.statisticsText());
    printLine();
    printLine(tracker.reportText("day"));
    return 0;
}

int runSaveAndLoad(AppFacade& tracker) {
    tracker.clear();
    tracker.addTask("Сохранение", "Проверить JSON-файл");
    if (!tracker.save()) {
        printError("Не удалось сохранить задачи в JSON-файл.");
        return 1;
    }

    tracker.clear();
    if (!tracker.load()) {
        printError("Не удалось загрузить задачи из JSON-файла.");
        return 1;
    }

    printLine("Сценарий 4: локальное сохранение и загрузка");
    printLine(QString("Количество загруженных задач: %1").arg(tracker.tasks().size()));
    printLine(QString("Файл хранения: %1").arg(TaskManager::instance().storageFile()));
    return tracker.tasks().size() == 1 ? 0 : 1;
}

int runScenario(AppFacade& tracker, const QString& scenarioName) {
    const QString scenario = normalizeToken(scenarioName);
    if (scenario == "create-and-complete") {
        return runCreateAndComplete(tracker);
    }
    if (scenario == "timer-conflict") {
        return runTimerConflict(tracker);
    }
    if (scenario == "statistics-and-report" || scenario == "statistics-report") {
        return runStatisticsAndReport(tracker);
    }
    if (scenario == "save-and-load" || scenario == "save-load") {
        return runSaveAndLoad(tracker);
    }

    printError("Неизвестный сценарий. Доступно: create-and-complete, timer-conflict, statistics-and-report, save-and-load.");
    return 1;
}

int runDemo(AppFacade& tracker) {
    const QStringList scenarios{
        "create-and-complete",
        "timer-conflict",
        "statistics-and-report",
        "save-and-load"
    };

    for (const QString& scenario : scenarios) {
        const int result = runScenario(tracker, scenario);
        if (result != 0) {
            return result;
        }
        printLine();
    }
    return 0;
}

int runList(AppFacade& tracker) {
    if (!tracker.load()) {
        printError("Не удалось загрузить задачи.");
        return 1;
    }

    printLine(QString("Файл хранения: %1").arg(TaskManager::instance().storageFile()));
    if (tracker.tasks().isEmpty()) {
        printLine("Список задач пуст.");
        return 0;
    }

    printLine("ID | Название | Статус | Время");
    for (const Task& task : tracker.tasks()) {
        const QString status = task.isCompleted() ? "Выполнена" : (task.isRunning() ? "Таймер запущен" : "В работе");
        printLine(QString("%1 | %2 | %3 | %4")
            .arg(task.id())
            .arg(task.title())
            .arg(status)
            .arg(task.formattedTime()));
    }
    return 0;
}

int runStats(AppFacade& tracker) {
    if (!tracker.load()) {
        printError("Не удалось загрузить задачи.");
        return 1;
    }
    printLine(tracker.statisticsText());
    return 0;
}

int runReport(AppFacade& tracker, const QString& type) {
    if (!tracker.load()) {
        printError("Не удалось загрузить задачи.");
        return 1;
    }
    printLine(tracker.reportText(type));
    return 0;
}

int runPdfExport(AppFacade& tracker, const QString& type, const QString& outputPath) {
    if (outputPath.trimmed().isEmpty()) {
        printError("Укажите путь для PDF-файла.");
        return 1;
    }
    if (!tracker.load()) {
        printError("Не удалось загрузить задачи.");
        return 1;
    }
    if (!tracker.exportReportPdf(type, outputPath)) {
        printError("Не удалось создать PDF-отчёт.");
        return 1;
    }

    printLine(QString("PDF-отчёт сохранён: %1").arg(QFileInfo(outputPath).absoluteFilePath()));
    return 0;
}

}  // namespace

int main(int argc, char *argv[]) {
    QGuiApplication app(argc, argv);
    QGuiApplication::setApplicationName("TimeTrackerCli");
    QGuiApplication::setApplicationVersion("1.0");

    QCommandLineParser parser;
    parser.setApplicationDescription("Командный интерфейс для проекта TimeTrackerQt.");
    parser.addHelpOption();
    parser.addVersionOption();

    QCommandLineOption storageOption(
        {"s", "storage"},
        "Путь к JSON-файлу с задачами.",
        "path"
    );
    parser.addOption(storageOption);

    parser.addPositionalArgument("command", "Команда: demo, scenario, list, stats, report, export-pdf, gui.");
    parser.addPositionalArgument("arguments", "Аргументы команды.");
    parser.process(app);

    const QString storagePath = parser.value(storageOption).trimmed();
    if (!storagePath.isEmpty()) {
        TaskManager::instance().setStorageFile(storagePath);
    }

    AppFacade tracker;
    const QStringList args = parser.positionalArguments();
    const QString command = args.isEmpty() ? "demo" : normalizeToken(args.first());

    if (command == "demo") {
        if (storagePath.isEmpty()) {
            TaskManager::instance().setStorageFile(QDir::current().filePath("scenario_tasks.json"));
        }
        return runDemo(tracker);
    }
    if (command == "scenario") {
        if (storagePath.isEmpty()) {
            TaskManager::instance().setStorageFile(QDir::current().filePath("scenario_tasks.json"));
        }
        if (args.size() < 2) {
            printError("После команды scenario укажите имя сценария.");
            return 1;
        }
        return runScenario(tracker, args[1]);
    }
    if (command == "list") {
        return runList(tracker);
    }
    if (command == "stats") {
        return runStats(tracker);
    }
    if (command == "report") {
        if (args.size() < 2) {
            printError("После команды report укажите тип: day или week.");
            return 1;
        }
        return runReport(tracker, args[1]);
    }
    if (command == "export-pdf") {
        if (args.size() < 3) {
            printError("Использование: export-pdf <day|week> <path-to-pdf>.");
            return 1;
        }
        return runPdfExport(tracker, args[1], args[2]);
    }
    if (command == "gui") {
        printError("GUI-режим запускается отдельным бинарным файлом TimeTrackerQt.");
        return 1;
    }

    printError("Неизвестная команда. Используйте --help для списка доступных команд.");
    return 1;
}
