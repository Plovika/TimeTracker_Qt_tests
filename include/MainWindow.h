#pragma once

#include "AppFacade.h"
#include "Observer.h"

#include <QMainWindow>

class QLabel;
class QTableWidget;
class QTextEdit;
class QTimer;

class MainWindow final : public QMainWindow, public Observer {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

    void update(const QString& message) override;

private slots:
    void addTask();
    void editTask();
    void deleteTask();
    void completeTask();
    void startTimer();
    void stopTimer();
    void showStatistics();
    void showDayReport();
    void showWeekReport();
    void exportPdf();
    void refreshTable();

private:
    int selectedTaskId() const;
    void showMessage(const QString& text);

    AppFacade m_app;
    QTableWidget* m_table = nullptr;
    QTextEdit* m_output = nullptr;
    QLabel* m_status = nullptr;
    QTimer* m_refreshTimer = nullptr;
};
