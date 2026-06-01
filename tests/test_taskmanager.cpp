#include "TaskManager.h"
#include "test_environment.h"

#include <QDir>
#include <QFile>
#include <gtest/gtest.h>

const bool qtTestEnvironmentRegistered = tt::test::registerQtTestEnvironment();

class TaskManagerTests : public ::testing::Test {
protected:
    TaskManager& manager = TaskManager::instance();
    QString sandboxPath;

    void SetUp() override {
        sandboxPath = tt::test::createSandbox();
        manager.clear();
        manager.setStorageFile(sandboxPath + QDir::separator() + "tasks.json");
    }

    void TearDown() override {
        manager.clear();
        QDir(sandboxPath).removeRecursively();
    }
};

// TaskManager::addTask(QString, QString) — 5 тестов
TEST_F(TaskManagerTests, AddTaskReturnsFirstIdAndStoresTask) {
    const int id = manager.addTask("Учёба", "Лабораторная");
    ASSERT_EQ(id, 1);
    ASSERT_EQ(manager.tasks().size(), 1);
    EXPECT_EQ(manager.findTask(id)->title(), "Учёба");
}

TEST_F(TaskManagerTests, AddTaskTrimsTitleAndDescription) {
    const int id = manager.addTask("   Работа   ", "   Написать код   ");
    ASSERT_NE(id, -1);
    ASSERT_NE(manager.findTask(id), nullptr);
    EXPECT_EQ(manager.findTask(id)->title(), "Работа");
    EXPECT_EQ(manager.findTask(id)->description(), "Написать код");
}

TEST_F(TaskManagerTests, AddTaskRejectsEmptyTitle) {
    EXPECT_EQ(manager.addTask("", "Описание"), -1);
    EXPECT_TRUE(manager.tasks().isEmpty());
}

TEST_F(TaskManagerTests, AddTaskRejectsOnlySpacesTitle) {
    EXPECT_EQ(manager.addTask("      ", "Описание"), -1);
    EXPECT_TRUE(manager.tasks().isEmpty());
}

TEST_F(TaskManagerTests, AddTaskAssignsUniqueIncreasingIds) {
    const int first = manager.addTask("Первая", "");
    const int second = manager.addTask("Вторая", "");
    const int third = manager.addTask("Третья", "");
    EXPECT_EQ(first, 1);
    EXPECT_EQ(second, 2);
    EXPECT_EQ(third, 3);
}

// TaskManager::editTask() — 5 тестов
TEST_F(TaskManagerTests, EditTaskChangesTitleAndDescription) {
    const int id = manager.addTask("Старое", "Описание");
    EXPECT_TRUE(manager.editTask(id, "Новое", "Новое описание"));
    EXPECT_EQ(manager.findTask(id)->title(), "Новое");
    EXPECT_EQ(manager.findTask(id)->description(), "Новое описание");
}

TEST_F(TaskManagerTests, EditTaskTrimsNewValues) {
    const int id = manager.addTask("Старое", "Описание");
    EXPECT_TRUE(manager.editTask(id, "   Новое   ", "   Обрезанное описание   "));
    EXPECT_EQ(manager.findTask(id)->title(), "Новое");
    EXPECT_EQ(manager.findTask(id)->description(), "Обрезанное описание");
}

TEST_F(TaskManagerTests, EditTaskRejectsEmptyTitleAndKeepsOldData) {
    const int id = manager.addTask("Исходное", "Старое описание");
    EXPECT_FALSE(manager.editTask(id, "", "Новое описание"));
    EXPECT_EQ(manager.findTask(id)->title(), "Исходное");
    EXPECT_EQ(manager.findTask(id)->description(), "Старое описание");
}

TEST_F(TaskManagerTests, EditTaskRejectsOnlySpacesTitleAndKeepsOldData) {
    const int id = manager.addTask("Исходное", "Описание");
    EXPECT_FALSE(manager.editTask(id, "     ", "Другое описание"));
    EXPECT_EQ(manager.findTask(id)->title(), "Исходное");
    EXPECT_EQ(manager.findTask(id)->description(), "Описание");
}

TEST_F(TaskManagerTests, EditMissingTaskReturnsFalse) {
    EXPECT_FALSE(manager.editTask(100, "Нет", "Нет"));
}

// TaskManager::deleteTask() — 5 тестов
TEST_F(TaskManagerTests, DeleteTaskRemovesExistingTask) {
    const int id = manager.addTask("Удалить", "");
    EXPECT_TRUE(manager.deleteTask(id));
    EXPECT_EQ(manager.findTask(id), nullptr);
}

TEST_F(TaskManagerTests, DeleteMissingTaskReturnsFalse) {
    EXPECT_FALSE(manager.deleteTask(999));
}

TEST_F(TaskManagerTests, DeleteFirstTaskKeepsOtherTasks) {
    const int first = manager.addTask("Первая", "");
    const int second = manager.addTask("Вторая", "");
    EXPECT_TRUE(manager.deleteTask(first));
    EXPECT_EQ(manager.findTask(first), nullptr);
    ASSERT_NE(manager.findTask(second), nullptr);
    EXPECT_EQ(manager.tasks().size(), 1);
}

TEST_F(TaskManagerTests, DeleteCompletedTaskWorks) {
    const int id = manager.addTask("Выполненная", "");
    ASSERT_TRUE(manager.markCompleted(id));
    EXPECT_TRUE(manager.deleteTask(id));
    EXPECT_EQ(manager.completedCount(), 0);
}

TEST_F(TaskManagerTests, DeleteRunningTaskRemovesActiveTimerFromManager) {
    const int id = manager.addTask("С таймером", "");
    ASSERT_TRUE(manager.startTimer(id));
    EXPECT_TRUE(manager.deleteTask(id));
    EXPECT_EQ(manager.activeTaskId(), -1);
    EXPECT_EQ(manager.findTask(id), nullptr);
}

// TaskManager::startTimer() — 5 тестов
TEST_F(TaskManagerTests, StartTimerStartsExistingTask) {
    const int id = manager.addTask("Таймер", "");
    EXPECT_TRUE(manager.startTimer(id));
    EXPECT_EQ(manager.activeTaskId(), id);
    EXPECT_TRUE(manager.findTask(id)->isRunning());
}

TEST_F(TaskManagerTests, StartTimerRejectsMissingTask) {
    EXPECT_FALSE(manager.startTimer(404));
    EXPECT_EQ(manager.activeTaskId(), -1);
}

TEST_F(TaskManagerTests, StartTimerRejectsSecondTimerForAnotherTask) {
    const int first = manager.addTask("Первая", "");
    const int second = manager.addTask("Вторая", "");
    ASSERT_TRUE(manager.startTimer(first));
    EXPECT_FALSE(manager.startTimer(second));
    EXPECT_EQ(manager.activeTaskId(), first);
}

TEST_F(TaskManagerTests, StartTimerRejectsRepeatedStartOfSameTask) {
    const int id = manager.addTask("Одна задача", "");
    ASSERT_TRUE(manager.startTimer(id));
    EXPECT_FALSE(manager.startTimer(id));
    EXPECT_EQ(manager.activeTaskId(), id);
}

TEST_F(TaskManagerTests, StartTimerRejectsCompletedTask) {
    const int id = manager.addTask("Готовая", "");
    ASSERT_TRUE(manager.markCompleted(id));
    EXPECT_FALSE(manager.startTimer(id));
    EXPECT_EQ(manager.activeTaskId(), -1);
}

// TaskManager::stopTimer() — 5 тестов
TEST_F(TaskManagerTests, StopTimerStopsActiveTask) {
    const int id = manager.addTask("Активная", "");
    ASSERT_TRUE(manager.startTimer(id));
    EXPECT_TRUE(manager.stopTimer(id));
    EXPECT_FALSE(manager.findTask(id)->isRunning());
    EXPECT_EQ(manager.activeTaskId(), -1);
}

TEST_F(TaskManagerTests, StopTimerFailsForTaskWithoutTimer) {
    const int id = manager.addTask("Без таймера", "");
    EXPECT_FALSE(manager.stopTimer(id));
}

TEST_F(TaskManagerTests, StopTimerFailsForMissingTask) {
    EXPECT_FALSE(manager.stopTimer(555));
}

TEST_F(TaskManagerTests, StopTimerCannotStopAnotherNonRunningTask) {
    const int first = manager.addTask("Первая", "");
    const int second = manager.addTask("Вторая", "");
    ASSERT_TRUE(manager.startTimer(first));
    EXPECT_FALSE(manager.stopTimer(second));
    EXPECT_EQ(manager.activeTaskId(), first);
}

TEST_F(TaskManagerTests, StopTimerCanBeCalledOnlyOnce) {
    const int id = manager.addTask("Остановить", "");
    ASSERT_TRUE(manager.startTimer(id));
    EXPECT_TRUE(manager.stopTimer(id));
    EXPECT_FALSE(manager.stopTimer(id));
}

// TaskManager::markCompleted() — 5 тестов
TEST_F(TaskManagerTests, MarkCompletedChangesCounter) {
    const int id = manager.addTask("Сдать", "");
    EXPECT_TRUE(manager.markCompleted(id));
    EXPECT_EQ(manager.completedCount(), 1);
}

TEST_F(TaskManagerTests, MarkCompletedRejectsMissingTask) {
    EXPECT_FALSE(manager.markCompleted(1000));
    EXPECT_EQ(manager.completedCount(), 0);
}

TEST_F(TaskManagerTests, MarkCompletedRejectsSecondCompletion) {
    const int id = manager.addTask("Сдать", "");
    ASSERT_TRUE(manager.markCompleted(id));
    EXPECT_FALSE(manager.markCompleted(id));
    EXPECT_EQ(manager.completedCount(), 1);
}

TEST_F(TaskManagerTests, MarkCompletedStopsRunningTimer) {
    const int id = manager.addTask("С таймером", "");
    ASSERT_TRUE(manager.startTimer(id));
    EXPECT_TRUE(manager.markCompleted(id));
    EXPECT_TRUE(manager.findTask(id)->isCompleted());
    EXPECT_FALSE(manager.findTask(id)->isRunning());
    EXPECT_EQ(manager.activeTaskId(), -1);
}

TEST_F(TaskManagerTests, MarkCompletedChangesOnlySelectedTask) {
    const int first = manager.addTask("Первая", "");
    const int second = manager.addTask("Вторая", "");
    ASSERT_TRUE(manager.markCompleted(first));
    EXPECT_TRUE(manager.findTask(first)->isCompleted());
    EXPECT_FALSE(manager.findTask(second)->isCompleted());
}

// TaskManager::save()/load() — 5 тестов
TEST_F(TaskManagerTests, SaveCreatesJsonFile) {
    manager.addTask("Сохранить", "Файл");
    ASSERT_TRUE(manager.save());
    EXPECT_TRUE(QFile::exists(manager.storageFile()));
}

TEST_F(TaskManagerTests, SaveAndLoadRestoresTasks) {
    manager.addTask("Сохранить", "Файл");
    ASSERT_TRUE(manager.save());
    manager.clear();
    ASSERT_TRUE(manager.load());
    ASSERT_EQ(manager.tasks().size(), 1);
    EXPECT_EQ(manager.tasks().front().title(), "Сохранить");
}

TEST_F(TaskManagerTests, SaveAndLoadRestoresCompletedStateAndTime) {
    Task task(7, "Восстановить", "Данные");
    task.setSpentSeconds(180);
    task.setCompleted(true);
    ASSERT_TRUE(manager.addTask(task));
    ASSERT_TRUE(manager.save());

    manager.clear();
    ASSERT_TRUE(manager.load());

    ASSERT_NE(manager.findTask(7), nullptr);
    EXPECT_EQ(manager.findTask(7)->spentSeconds(), 180);
    EXPECT_TRUE(manager.findTask(7)->isCompleted());
}

TEST_F(TaskManagerTests, LoadReturnsTrueWhenStorageFileDoesNotExist) {
    manager.setStorageFile(sandboxPath + QDir::separator() + "missing.json");
    EXPECT_TRUE(manager.load());
    EXPECT_TRUE(manager.tasks().isEmpty());
}

TEST_F(TaskManagerTests, LoadRejectsInvalidJson) {
    QFile file(manager.storageFile());
    ASSERT_TRUE(file.open(QIODevice::WriteOnly | QIODevice::Text));
    file.write("not valid json");
    file.close();

    EXPECT_FALSE(manager.load());
}
