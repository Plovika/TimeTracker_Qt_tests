#include "Reports.h"

#include <QDate>
#include <QDir>
#include <QFileInfo>
#include <QPainter>
#include <QPageSize>
#include <QPdfWriter>
#include <QStringList>

namespace {
QString taskLine(const Task& task) {
    return QString("• %1 | %2 | %3")
        .arg(task.title())
        .arg(task.formattedTime())
        .arg(task.isCompleted() ? "выполнена" : "не выполнена");
}

QString buildReport(const QString& heading, const QVector<Task>& tasks, bool onlyCurrentWeek, bool onlyToday) {
    QStringList lines;
    lines << heading;
    lines << QString("Дата формирования: %1").arg(QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm"));
    lines << "";

    qint64 totalSeconds = 0;
    int completed = 0;
    int added = 0;
    const QDate today = QDate::currentDate();
    const QDate weekStart = today.addDays(1 - today.dayOfWeek());

    for (const Task& task : tasks) {
        const QDate taskDate = task.createdAt().date();
        if (onlyToday && taskDate != today) {
            continue;
        }
        if (onlyCurrentWeek && (taskDate < weekStart || taskDate > today)) {
            continue;
        }
        lines << taskLine(task);
        totalSeconds += task.spentSeconds();
        completed += task.isCompleted() ? 1 : 0;
        ++added;
    }

    if (added == 0) {
        lines << "За выбранный период задач нет.";
    }

    lines << "";
    lines << QString("Всего задач в отчёте: %1").arg(added);
    lines << QString("Выполнено задач: %1").arg(completed);
    lines << QString("Общее время: %1 минут %2 секунд").arg(totalSeconds / 60).arg(totalSeconds % 60);
    return lines.join("\n");
}
}

bool Report::exportPdf(const QString& filePath, const QVector<Task>& tasks) const {
    if (filePath.trimmed().isEmpty()) {
        return false;
    }

    const QFileInfo info(filePath);
    if (!info.absolutePath().isEmpty() && !QDir().mkpath(info.absolutePath())) {
        return false;
    }

    QPdfWriter writer(filePath);
    writer.setPageSize(QPageSize(QPageSize::A4));
    writer.setResolution(120);
    writer.setTitle(reportName());

    QPainter painter(&writer);
    if (!painter.isActive()) {
        return false;
    }

    QFont font("Arial", 11);
    painter.setFont(font);
    const QRect pageRect = writer.pageLayout().paintRectPixels(writer.resolution());
    const int margin = 40;
    int y = margin;
    const int lineHeight = 24;

    const QStringList lines = generateText(tasks).split('\n');
    for (const QString& line : lines) {
        if (y + lineHeight > pageRect.height() - margin) {
            writer.newPage();
            y = margin;
        }
        painter.drawText(margin, y, pageRect.width() - margin * 2, lineHeight,
                         Qt::AlignLeft | Qt::AlignVCenter, line);
        y += lineHeight;
    }
    painter.end();
    return true;
}

QString DayReport::reportName() const {
    return "Отчёт за день";
}

QString DayReport::generateText(const QVector<Task>& tasks) const {
    return buildReport(reportName(), tasks, false, true);
}

QString WeekReport::reportName() const {
    return "Отчёт за неделю";
}

QString WeekReport::generateText(const QVector<Task>& tasks) const {
    return buildReport(reportName(), tasks, true, false);
}

std::unique_ptr<Report> ReportFactory::createReport(const QString& type) {
    const QString normalized = type.trimmed().toLower();
    if (normalized == "day" || normalized == "день") {
        return std::make_unique<DayReport>();
    }
    if (normalized == "week" || normalized == "неделя") {
        return std::make_unique<WeekReport>();
    }
    return nullptr;
}
