#include "Reports.h"

#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QGuiApplication>
#include <QTemporaryDir>
#include <gtest/gtest.h>

class QtGuiAppEnvironment final : public ::testing::Environment {
public:
    void SetUp() override {
        if (QCoreApplication::instance() == nullptr) {
            static int argc = 1;
            static char arg0[] = "test_reports";
            static char* argv[] = {arg0, nullptr};
            app = new QGuiApplication(argc, argv);
        }
    }

private:
    QGuiApplication* app = nullptr;
};

const bool qtGuiAppRegistered = [] {
    ::testing::AddGlobalTestEnvironment(new QtGuiAppEnvironment);
    return true;
}();

// ReportFactory::createReport() — 5 тестов
TEST(ReportFactoryTests, CreatesDayReportByEnglishName) {
    auto report = ReportFactory::createReport("day");
    ASSERT_NE(report, nullptr);
    EXPECT_EQ(report->reportName(), "Отчёт за день");
}

TEST(ReportFactoryTests, CreatesWeekReportByEnglishName) {
    auto report = ReportFactory::createReport("week");
    ASSERT_NE(report, nullptr);
    EXPECT_EQ(report->reportName(), "Отчёт за неделю");
}

TEST(ReportFactoryTests, CreatesDayReportByRussianName) {
    auto report = ReportFactory::createReport("день");
    ASSERT_NE(report, nullptr);
    EXPECT_EQ(report->reportName(), "Отчёт за день");
}

TEST(ReportFactoryTests, TrimsAndIgnoresCase) {
    auto report = ReportFactory::createReport("   WEEK   ");
    ASSERT_NE(report, nullptr);
    EXPECT_EQ(report->reportName(), "Отчёт за неделю");
}

TEST(ReportFactoryTests, UnknownTypeReturnsNullptr) {
    EXPECT_EQ(ReportFactory::createReport("month"), nullptr);
    EXPECT_EQ(ReportFactory::createReport(""), nullptr);
}

// DayReport::generateText() — 5 тестов
TEST(DayReportTests, ContainsHeading) {
    DayReport report;
    QVector<Task> tasks;
    EXPECT_TRUE(report.generateText(tasks).contains("Отчёт за день"));
}

TEST(DayReportTests, ContainsTodayTask) {
    QVector<Task> tasks{Task(1, "Сегодня", "")};
    DayReport report;
    EXPECT_TRUE(report.generateText(tasks).contains("Сегодня"));
}

TEST(DayReportTests, SkipsOldTask) {
    Task oldTask(1, "Вчера", "");
    oldTask.setCreatedAt(QDateTime::currentDateTime().addDays(-1));
    DayReport report;
    EXPECT_FALSE(report.generateText({oldTask}).contains("• Вчера"));
}

TEST(DayReportTests, EmptyPeriodWritesNoTasksMessage) {
    Task oldTask(1, "Старая", "");
    oldTask.setCreatedAt(QDateTime::currentDateTime().addDays(-3));
    DayReport report;
    EXPECT_TRUE(report.generateText({oldTask}).contains("За выбранный период задач нет."));
}

TEST(DayReportTests, CountsCompletedTasksAndTotalTime) {
    Task first(1, "Первая", "");
    Task second(2, "Вторая", "");
    first.setSpentSeconds(60);
    second.setSpentSeconds(125);
    second.setCompleted(true);

    DayReport report;
    const QString text = report.generateText({first, second});
    EXPECT_TRUE(text.contains("Всего задач в отчёте: 2"));
    EXPECT_TRUE(text.contains("Выполнено задач: 1"));
    EXPECT_TRUE(text.contains("Общее время: 3 минут 5 секунд"));
}

// WeekReport::generateText() — 5 тестов
TEST(WeekReportTests, ContainsHeading) {
    WeekReport report;
    QVector<Task> tasks;
    EXPECT_TRUE(report.generateText(tasks).contains("Отчёт за неделю"));
}

TEST(WeekReportTests, ContainsCurrentWeekTask) {
    QVector<Task> tasks{Task(1, "Неделя", "")};
    WeekReport report;
    EXPECT_TRUE(report.generateText(tasks).contains("Неделя"));
}

TEST(WeekReportTests, SkipsTaskFromEarlierPeriod) {
    Task oldTask(1, "Старая неделя", "");
    oldTask.setCreatedAt(QDateTime::currentDateTime().addDays(-10));
    WeekReport report;
    EXPECT_FALSE(report.generateText({oldTask}).contains("• Старая неделя"));
}

TEST(WeekReportTests, EmptyPeriodWritesNoTasksMessage) {
    Task oldTask(1, "Старая", "");
    oldTask.setCreatedAt(QDateTime::currentDateTime().addDays(-20));
    WeekReport report;
    EXPECT_TRUE(report.generateText({oldTask}).contains("За выбранный период задач нет."));
}

TEST(WeekReportTests, CountsTasksCompletedTasksAndTotalTime) {
    Task first(1, "Первая", "");
    Task second(2, "Вторая", "");
    first.setSpentSeconds(120);
    second.setSpentSeconds(60);
    first.setCompleted(true);
    second.setCompleted(true);

    WeekReport report;
    const QString text = report.generateText({first, second});
    EXPECT_TRUE(text.contains("Всего задач в отчёте: 2"));
    EXPECT_TRUE(text.contains("Выполнено задач: 2"));
    EXPECT_TRUE(text.contains("Общее время: 3 минут 0 секунд"));
}

// Report::exportPdf() — 5 тестов
TEST(ReportExportPdfTests, EmptyPathReturnsFalse) {
    DayReport report;
    QVector<Task> tasks{Task(1, "PDF", "")};
    EXPECT_FALSE(report.exportPdf("", tasks));
    EXPECT_FALSE(report.exportPdf("     ", tasks));
}

TEST(ReportExportPdfTests, DayReportCreatesNonEmptyPdfFile) {
    QTemporaryDir dir;
    const QString path = dir.path() + QDir::separator() + "day_report.pdf";
    DayReport report;
    QVector<Task> tasks{Task(1, "PDF", "")};

    EXPECT_TRUE(report.exportPdf(path, tasks));
    EXPECT_TRUE(QFile::exists(path));
    EXPECT_GT(QFile(path).size(), 0);
}

TEST(ReportExportPdfTests, WeekReportCreatesNonEmptyPdfFile) {
    QTemporaryDir dir;
    const QString path = dir.path() + QDir::separator() + "week_report.pdf";
    WeekReport report;
    QVector<Task> tasks{Task(1, "PDF неделя", "")};

    EXPECT_TRUE(report.exportPdf(path, tasks));
    EXPECT_TRUE(QFile::exists(path));
    EXPECT_GT(QFile(path).size(), 0);
}

TEST(ReportExportPdfTests, PdfExportWorksForEmptyTaskList) {
    QTemporaryDir dir;
    const QString path = dir.path() + QDir::separator() + "empty_report.pdf";
    DayReport report;
    QVector<Task> tasks;

    EXPECT_TRUE(report.exportPdf(path, tasks));
    EXPECT_TRUE(QFile::exists(path));
}

TEST(ReportExportPdfTests, PdfExportWorksForSeveralTasks) {
    QTemporaryDir dir;
    const QString path = dir.path() + QDir::separator() + "many_tasks_report.pdf";
    WeekReport report;

    QVector<Task> tasks{Task(1, "A", ""), Task(2, "B", ""), Task(3, "C", "")};
    tasks[0].setSpentSeconds(30);
    tasks[1].setSpentSeconds(60);
    tasks[2].setCompleted(true);

    EXPECT_TRUE(report.exportPdf(path, tasks));
    EXPECT_TRUE(QFile::exists(path));
    EXPECT_GT(QFile(path).size(), 0);
}
