#include "Task.h"
#include <gtest/gtest.h>

// Task::setTitle() — 5 тестов
TEST(TaskSetTitleTests, AcceptsNormalTitle) {
    Task task(2, "Старое");
    EXPECT_TRUE(task.setTitle("Новое название"));
    EXPECT_EQ(task.title(), "Новое название");
}

TEST(TaskSetTitleTests, TrimsSpacesAroundTitle) {
    Task task(3, "Старое");
    EXPECT_TRUE(task.setTitle("   Новая задача   "));
    EXPECT_EQ(task.title(), "Новая задача");
}

TEST(TaskSetTitleTests, RejectsEmptyTitle) {
    Task task(4, "Исходное");
    EXPECT_FALSE(task.setTitle(""));
    EXPECT_EQ(task.title(), "Исходное");
}

TEST(TaskSetTitleTests, RejectsOnlySpacesAndKeepsPreviousValue) {
    Task task(5, "Исходное");
    EXPECT_FALSE(task.setTitle("      "));
    EXPECT_EQ(task.title(), "Исходное");
}

TEST(TaskSetTitleTests, AcceptsLongUnicodeTitle) {
    Task task(6, "Исходное");
    const QString title = "Подготовить большой отчёт по тестированию приложения «Тайм-трекер»";
    EXPECT_TRUE(task.setTitle(title));
    EXPECT_EQ(task.title(), title);
}

// Task::start() — 5 тестов
TEST(TaskStartTests, StartsTaskWithValidTime) {
    Task task(7, "Код");
    const QDateTime start(QDate(2026, 5, 17), QTime(10, 0));
    EXPECT_TRUE(task.start(start));
    EXPECT_TRUE(task.isRunning());
}

TEST(TaskStartTests, SavesStartMoment) {
    Task task(8, "Лабораторная");
    const QDateTime start(QDate(2026, 5, 17), QTime(11, 30));
    ASSERT_TRUE(task.start(start));
    EXPECT_EQ(task.startedAt(), start);
}

TEST(TaskStartTests, DoesNotStartTwice) {
    Task task(9, "Повторный запуск");
    const QDateTime start(QDate(2026, 5, 17), QTime(12, 0));
    ASSERT_TRUE(task.start(start));
    EXPECT_FALSE(task.start(start.addSecs(1)));
    EXPECT_TRUE(task.isRunning());
}

TEST(TaskStartTests, CompletedTaskCannotStart) {
    Task task(10, "Завершённая");
    task.setCompleted(true);
    EXPECT_FALSE(task.start());
    EXPECT_FALSE(task.isRunning());
}

TEST(TaskStartTests, InvalidDateTimeDoesNotStartTimer) {
    Task task(11, "Некорректная дата");
    EXPECT_FALSE(task.start(QDateTime()));
    EXPECT_FALSE(task.isRunning());
}

// Task::stop() — 5 тестов
TEST(TaskStopTests, AddsExactElapsedSeconds) {
    Task task(12, "Тест времени");
    const QDateTime start(QDate(2026, 5, 17), QTime(10, 0));
    ASSERT_TRUE(task.start(start));
    EXPECT_EQ(task.stop(start.addSecs(125)), 125);
    EXPECT_EQ(task.spentSeconds(), 125);
    EXPECT_FALSE(task.isRunning());
}

TEST(TaskStopTests, WithoutStartReturnsZero) {
    Task task(13, "Без старта");
    EXPECT_EQ(task.stop(), 0);
    EXPECT_EQ(task.spentSeconds(), 0);
}

TEST(TaskStopTests, EarlierStopMomentAddsZeroSeconds) {
    Task task(14, "Отрицательное время");
    const QDateTime start(QDate(2026, 5, 17), QTime(12, 0));
    ASSERT_TRUE(task.start(start));
    EXPECT_EQ(task.stop(start.addSecs(-15)), 0);
    EXPECT_EQ(task.spentSeconds(), 0);
    EXPECT_FALSE(task.isRunning());
}

TEST(TaskStopTests, InvalidStopTimeKeepsTimerRunning) {
    Task task(15, "Некорректная остановка");
    const QDateTime start(QDate(2026, 5, 17), QTime(13, 0));
    ASSERT_TRUE(task.start(start));
    EXPECT_EQ(task.stop(QDateTime()), 0);
    EXPECT_TRUE(task.isRunning());
    EXPECT_EQ(task.startedAt(), start);
}

TEST(TaskStopTests, SecondStopAfterSuccessfulStopReturnsZero) {
    Task task(16, "Повторная остановка");
    const QDateTime start(QDate(2026, 5, 17), QTime(14, 0));
    ASSERT_TRUE(task.start(start));
    EXPECT_EQ(task.stop(start.addSecs(30)), 30);
    EXPECT_EQ(task.stop(start.addSecs(60)), 0);
    EXPECT_EQ(task.spentSeconds(), 30);
}

// Task::markCompleted() — 5 тестов
TEST(TaskMarkCompletedTests, MarksFreshTaskAsCompleted) {
    Task task(17, "Сдать работу");
    EXPECT_TRUE(task.markCompleted());
    EXPECT_TRUE(task.isCompleted());
}

TEST(TaskMarkCompletedTests, SecondCompletionReturnsFalse) {
    Task task(18, "Уже завершена");
    ASSERT_TRUE(task.markCompleted());
    EXPECT_FALSE(task.markCompleted());
}

TEST(TaskMarkCompletedTests, RunningTaskIsStoppedAndTimeIsStored) {
    Task task(19, "Практика");
    const QDateTime start(QDate(2026, 5, 17), QTime(15, 0));
    ASSERT_TRUE(task.start(start));
    EXPECT_TRUE(task.markCompleted(start.addSecs(60)));
    EXPECT_TRUE(task.isCompleted());
    EXPECT_FALSE(task.isRunning());
    EXPECT_EQ(task.spentSeconds(), 60);
}

TEST(TaskMarkCompletedTests, CompletedTaskClearsRunningStateViaSetter) {
    Task task(20, "Статус");
    const QDateTime start(QDate(2026, 5, 17), QTime(16, 0));
    ASSERT_TRUE(task.start(start));
    task.setCompleted(true);
    EXPECT_TRUE(task.isCompleted());
    EXPECT_FALSE(task.isRunning());
    EXPECT_FALSE(task.startedAt().isValid());
}

TEST(TaskMarkCompletedTests, CompletedTaskCannotBeStartedAgain) {
    Task task(21, "Повторный старт");
    ASSERT_TRUE(task.markCompleted());
    EXPECT_FALSE(task.start());
    EXPECT_FALSE(task.isRunning());
}

// Task::toJson()/fromJson() — 5 тестов
TEST(TaskJsonTests, RoundTripPreservesMainFields) {
    Task original(27, "JSON", "Проверить сохранение");
    original.setSpentSeconds(360);
    original.setCompleted(true);

    const Task restored = Task::fromJson(original.toJson());
    EXPECT_EQ(restored.id(), 27);
    EXPECT_EQ(restored.title(), "JSON");
    EXPECT_EQ(restored.description(), "Проверить сохранение");
    EXPECT_EQ(restored.spentSeconds(), 360);
    EXPECT_TRUE(restored.isCompleted());
}

TEST(TaskJsonTests, CompletedTaskRestoresWithoutRunningTimer) {
    Task original(28, "Готово", "");
    original.setCompleted(true);

    const Task restored = Task::fromJson(original.toJson());
    EXPECT_TRUE(restored.isCompleted());
    EXPECT_FALSE(restored.isRunning());
    EXPECT_FALSE(restored.startedAt().isValid());
}

TEST(TaskJsonTests, NegativeStoredSecondsAreClampedToZero) {
    QJsonObject object;
    object["id"] = 29;
    object["title"] = "Неверное время";
    object["description"] = "";
    object["spentSeconds"] = -500;
    object["completed"] = false;
    object["running"] = false;

    const Task restored = Task::fromJson(object);
    EXPECT_EQ(restored.spentSeconds(), 0);
}

TEST(TaskJsonTests, InvalidCreatedDateIsReplacedWithValidCurrentDate) {
    QJsonObject object;
    object["id"] = 30;
    object["title"] = "Дата";
    object["description"] = "";
    object["spentSeconds"] = 0;
    object["completed"] = false;
    object["running"] = false;
    object["createdAt"] = "not-a-date";
    object["startedAt"] = "";

    const Task restored = Task::fromJson(object);
    EXPECT_TRUE(restored.createdAt().isValid());
}

TEST(TaskJsonTests, RunningTaskKeepsStartedAtWhenNotCompleted) {
    const QDateTime start(QDate(2026, 5, 17), QTime(17, 0));
    Task original(31, "Активная", "");
    ASSERT_TRUE(original.start(start));

    const Task restored = Task::fromJson(original.toJson());
    EXPECT_TRUE(restored.isRunning());
    EXPECT_EQ(restored.startedAt(), start);
}
