#pragma once

#include <QDir>
#include <QGuiApplication>

#include <gtest/gtest.h>

namespace tt::test {

inline QString sanitizeName(QString value) {
    for (QChar& ch : value) {
        if (!ch.isLetterOrNumber()) {
            ch = QLatin1Char('_');
        }
    }
    return value;
}

inline QString sandboxRoot() {
    const QString root = QDir::current().filePath("test_sandbox");
    QDir().mkpath(root);
    return root;
}

inline QString currentTestKey() {
    const ::testing::TestInfo* info = ::testing::UnitTest::GetInstance()->current_test_info();
    if (info == nullptr) {
        return "standalone";
    }
    return sanitizeName(QString::fromLatin1(info->test_suite_name()))
        + QLatin1Char('_')
        + sanitizeName(QString::fromLatin1(info->name()));
}

inline QString createSandbox() {
    const QString path = QDir(sandboxRoot()).filePath(currentTestKey());
    QDir dir(path);
    if (dir.exists()) {
        dir.removeRecursively();
    }
    QDir().mkpath(path);
    return path;
}

class QtTestEnvironment final : public ::testing::Environment {
public:
    void SetUp() override {
        const QByteArray tempPath = QDir::toNativeSeparators(sandboxRoot()).toUtf8();
        qputenv("TMPDIR", tempPath);
        qputenv("TEMP", tempPath);
        qputenv("TMP", tempPath);

        if (QCoreApplication::instance() == nullptr) {
            static int argc = 1;
            static char arg0[] = "timetracker_tests";
            static char* argv[] = {arg0, nullptr};
            m_app = new QGuiApplication(argc, argv);
        }
    }

private:
    QGuiApplication* m_app = nullptr;
};

inline bool registerQtTestEnvironment() {
    static const bool registered = [] {
        ::testing::AddGlobalTestEnvironment(new QtTestEnvironment);
        return true;
    }();
    return registered;
}

}  // namespace tt::test
