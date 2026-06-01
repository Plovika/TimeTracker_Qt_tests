#include "AuthManager.h"
#include "test_environment.h"

#include <QDir>
#include <QFile>
#include <gtest/gtest.h>

const bool qtTestEnvironmentRegistered = tt::test::registerQtTestEnvironment();

class AuthManagerTests : public ::testing::Test {
protected:
    AuthManager& auth = AuthManager::instance();
    QString sandboxPath;

    void SetUp() override {
        sandboxPath = tt::test::createSandbox();
        auth.clear();
        auth.setStorageFile(sandboxPath + QDir::separator() + "users.json");
    }

    void TearDown() override {
        auth.clear();
        QDir(sandboxPath).removeRecursively();
    }
};

// AuthManager::registerUser() — 5 тестов
TEST_F(AuthManagerTests, RegisterValidUser) {
    QString error;
    EXPECT_TRUE(auth.registerUser("student", "1234", &error));
    EXPECT_TRUE(error.isEmpty());
    EXPECT_EQ(auth.userCount(), 1);
}

TEST_F(AuthManagerTests, RegisterTrimsLoginBeforeSaving) {
    QString error;
    EXPECT_TRUE(auth.registerUser("   student   ", "1234", &error));
    EXPECT_TRUE(auth.userExists("student"));
    EXPECT_EQ(auth.userCount(), 1);
}

TEST_F(AuthManagerTests, RegisterRejectsEmptyLogin) {
    QString error;
    EXPECT_FALSE(auth.registerUser("", "1234", &error));
    EXPECT_FALSE(error.isEmpty());
    EXPECT_EQ(auth.userCount(), 0);
}

TEST_F(AuthManagerTests, RegisterRejectsEmptyPassword) {
    QString error;
    EXPECT_FALSE(auth.registerUser("student", "", &error));
    EXPECT_FALSE(error.isEmpty());
    EXPECT_EQ(auth.userCount(), 0);
}

TEST_F(AuthManagerTests, RegisterRejectsDuplicateLogin) {
    ASSERT_TRUE(auth.registerUser("student", "1234"));
    EXPECT_FALSE(auth.registerUser("student", "5678"));
    EXPECT_EQ(auth.userCount(), 1);
}

// AuthManager::loginUser() — 5 тестов
TEST_F(AuthManagerTests, LoginSucceedsWithCorrectData) {
    ASSERT_TRUE(auth.registerUser("student", "1234"));
    EXPECT_TRUE(auth.loginUser("student", "1234"));
}

TEST_F(AuthManagerTests, LoginTrimsSpacesAroundLogin) {
    ASSERT_TRUE(auth.registerUser("student", "1234"));
    EXPECT_TRUE(auth.loginUser("   student   ", "1234"));
}

TEST_F(AuthManagerTests, LoginFailsWithWrongPassword) {
    ASSERT_TRUE(auth.registerUser("student", "1234"));
    EXPECT_FALSE(auth.loginUser("student", "wrong"));
}

TEST_F(AuthManagerTests, LoginFailsWithUnknownUser) {
    EXPECT_FALSE(auth.loginUser("unknown", "1234"));
}

TEST_F(AuthManagerTests, LoginFailsWithEmptyLogin) {
    ASSERT_TRUE(auth.registerUser("student", "1234"));
    EXPECT_FALSE(auth.loginUser("", "1234"));
}

// AuthManager::save()/load() — 5 тестов
TEST_F(AuthManagerTests, SaveCreatesUsersFile) {
    ASSERT_TRUE(auth.registerUser("student", "1234"));
    EXPECT_TRUE(auth.save());
    EXPECT_TRUE(QFile::exists(auth.storageFile()));
}

TEST_F(AuthManagerTests, SaveAndLoadRestoresUsers) {
    ASSERT_TRUE(auth.registerUser("student", "1234"));
    ASSERT_TRUE(auth.save());

    auth.clear();
    ASSERT_TRUE(auth.load());

    EXPECT_TRUE(auth.userExists("student"));
    EXPECT_EQ(auth.userCount(), 1);
}

TEST_F(AuthManagerTests, LoadReturnsTrueWhenFileDoesNotExist) {
    auth.setStorageFile(sandboxPath + QDir::separator() + "missing_users.json");
    EXPECT_TRUE(auth.load());
    EXPECT_EQ(auth.userCount(), 0);
}

TEST_F(AuthManagerTests, LoadRejectsInvalidJson) {
    QFile file(auth.storageFile());
    ASSERT_TRUE(file.open(QIODevice::WriteOnly | QIODevice::Text));
    file.write("not valid json");
    file.close();

    EXPECT_FALSE(auth.load());
}

TEST_F(AuthManagerTests, LoadSkipsUsersWithEmptyLoginOrPassword) {
    QFile file(auth.storageFile());
    ASSERT_TRUE(file.open(QIODevice::WriteOnly | QIODevice::Text));
    file.write(R"([
        {"login": "", "password": "1234"},
        {"login": "valid", "password": "ok"},
        {"login": "empty_password", "password": ""}
    ])");
    file.close();

    ASSERT_TRUE(auth.load());
    EXPECT_EQ(auth.userCount(), 1);
    EXPECT_TRUE(auth.userExists("valid"));
}
