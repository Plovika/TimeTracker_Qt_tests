#include "Statistics.h"
#include <gtest/gtest.h>

// TotalTimeStrategy::calculate() — 5 тестов
TEST(StatisticsTotalTextTests, EmptyListTextContainsZeroMinutesAndSeconds) {
    QVector<Task> tasks;
    TotalTimeStrategy strategy;
    const QString text = strategy.calculate(tasks);
    EXPECT_TRUE(text.contains("0 минут 0 секунд"));
}

TEST(StatisticsTotalTextTests, TextFormatsSecondsIntoMinutesAndSeconds) {
    QVector<Task> tasks{Task(1, "A")};
    tasks[0].setSpentSeconds(125);
    TotalTimeStrategy strategy;
    EXPECT_TRUE(strategy.calculate(tasks).contains("2 минут 5 секунд"));
}

TEST(StatisticsTotalTextTests, TextContainsRequiredHeading) {
    QVector<Task> tasks{Task(1, "A")};
    TotalTimeStrategy strategy;
    EXPECT_TRUE(strategy.calculate(tasks).contains("Общее затраченное время"));
}

TEST(StatisticsTotalTextTests, TextReflectsSumOfSeveralTasks) {
    QVector<Task> tasks{Task(1, "A"), Task(2, "B")};
    tasks[0].setSpentSeconds(60);
    tasks[1].setSpentSeconds(90);
    TotalTimeStrategy strategy;
    EXPECT_TRUE(strategy.calculate(tasks).contains("2 минут 30 секунд"));
}

TEST(StatisticsTotalTextTests, TextWorksWhenTasksHaveZeroTime) {
    QVector<Task> tasks{Task(1, "A"), Task(2, "B")};
    TotalTimeStrategy strategy;
    EXPECT_TRUE(strategy.calculate(tasks).contains("0 минут 0 секунд"));
}

// CompletedTasksStrategy::calculate() — 5 тестов
TEST(StatisticsCompletedTextTests, EmptyListTextShowsZero) {
    QVector<Task> tasks;
    CompletedTasksStrategy strategy;
    EXPECT_TRUE(strategy.calculate(tasks).contains("Количество выполненных задач: 0"));
}

TEST(StatisticsCompletedTextTests, TextShowsOneCompletedTask) {
    QVector<Task> tasks{Task(1, "A"), Task(2, "B")};
    tasks[1].setCompleted(true);
    CompletedTasksStrategy strategy;
    EXPECT_TRUE(strategy.calculate(tasks).contains("Количество выполненных задач: 1"));
}

TEST(StatisticsCompletedTextTests, TextShowsSeveralCompletedTasks) {
    QVector<Task> tasks{Task(1, "A"), Task(2, "B"), Task(3, "C")};
    tasks[0].setCompleted(true);
    tasks[1].setCompleted(true);
    CompletedTasksStrategy strategy;
    EXPECT_TRUE(strategy.calculate(tasks).contains("Количество выполненных задач: 2"));
}

TEST(StatisticsCompletedTextTests, TextContainsRequiredHeading) {
    QVector<Task> tasks;
    CompletedTasksStrategy strategy;
    EXPECT_TRUE(strategy.calculate(tasks).contains("Количество выполненных задач"));
}

TEST(StatisticsCompletedTextTests, IncompleteTasksAreNotCountedInText) {
    QVector<Task> tasks{Task(1, "A"), Task(2, "B")};
    CompletedTasksStrategy strategy;
    EXPECT_TRUE(strategy.calculate(tasks).contains("Количество выполненных задач: 0"));
}
