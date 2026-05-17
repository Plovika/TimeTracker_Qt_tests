#include "MainWindow.h"

#include "TaskManager.h"

#include <QFileDialog>
#include <QGridLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QTextEdit>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("Тайм-трекер");
    resize(1060, 680);

    auto* central = new QWidget;
    auto* mainLayout = new QVBoxLayout(central);

    auto* title = new QLabel("Тайм-трекер: задачи, таймер и отчёты");
    QFont font = title->font();
    font.setPointSize(16);
    font.setBold(true);
    title->setFont(font);
    mainLayout->addWidget(title);

    m_table = new QTableWidget(0, 6);
    m_table->setHorizontalHeaderLabels({"ID", "Название", "Описание", "Время", "Статус", "Таймер"});
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    m_table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    m_table->horizontalHeader()->setSectionResizeMode(4, QHeaderView::ResizeToContents);
    mainLayout->addWidget(m_table, 4);

    auto* buttonsLayout = new QGridLayout;
    auto addButton = [buttonsLayout](const QString& text, int row, int col) {
        auto* button = new QPushButton(text);
        buttonsLayout->addWidget(button, row, col);
        return button;
    };

    QPushButton* add = addButton("Добавить", 0, 0);
    QPushButton* edit = addButton("Изменить", 0, 1);
    QPushButton* remove = addButton("Удалить", 0, 2);
    QPushButton* complete = addButton("Отметить выполненной", 0, 3);
    QPushButton* start = addButton("Запустить таймер", 1, 0);
    QPushButton* stop = addButton("Остановить таймер", 1, 1);
    QPushButton* stats = addButton("Статистика", 1, 2);
    QPushButton* day = addButton("Отчёт за день", 1, 3);
    QPushButton* week = addButton("Отчёт за неделю", 2, 2);
    QPushButton* pdf = addButton("Экспорт PDF", 2, 3);

    connect(add, &QPushButton::clicked, this, &MainWindow::addTask);
    connect(edit, &QPushButton::clicked, this, &MainWindow::editTask);
    connect(remove, &QPushButton::clicked, this, &MainWindow::deleteTask);
    connect(complete, &QPushButton::clicked, this, &MainWindow::completeTask);
    connect(start, &QPushButton::clicked, this, &MainWindow::startTimer);
    connect(stop, &QPushButton::clicked, this, &MainWindow::stopTimer);
    connect(stats, &QPushButton::clicked, this, &MainWindow::showStatistics);
    connect(day, &QPushButton::clicked, this, &MainWindow::showDayReport);
    connect(week, &QPushButton::clicked, this, &MainWindow::showWeekReport);
    connect(pdf, &QPushButton::clicked, this, &MainWindow::exportPdf);
    mainLayout->addLayout(buttonsLayout);

    m_output = new QTextEdit;
    m_output->setReadOnly(true);
    m_output->setPlaceholderText("Здесь отображаются статистика, отчёты и сообщения приложения.");
    mainLayout->addWidget(m_output, 2);

    m_status = new QLabel("Приложение готово к работе.");
    mainLayout->addWidget(m_status);

    setCentralWidget(central);

    // Подключаем наблюдателя и загружаем задачи только после создания всех элементов окна.
    // Иначе при загрузке списка задач приходило уведомление,
    // а m_status и m_table ещё не существовали, из-за чего приложение падало.
    TaskManager::instance().addObserver(this);
    m_app.load();

    refreshTable();

    m_refreshTimer = new QTimer(this);
    connect(m_refreshTimer, &QTimer::timeout, this, &MainWindow::refreshTable);
    m_refreshTimer->start(1000);
}

MainWindow::~MainWindow() {
    TaskManager::instance().removeObserver(this);
}

void MainWindow::update(const QString& message) {
    if (m_status) {
        showMessage(message);
    }
    if (m_table) {
        refreshTable();
    }
}

int MainWindow::selectedTaskId() const {
    const int row = m_table->currentRow();
    if (row < 0) {
        return -1;
    }
    const QTableWidgetItem* idItem = m_table->item(row, 0);
    return idItem ? idItem->text().toInt() : -1;
}

void MainWindow::showMessage(const QString& text) {
    m_status->setText(text);
}

void MainWindow::addTask() {
    bool ok = false;
    const QString title = QInputDialog::getText(this, "Новая задача", "Название:", QLineEdit::Normal, {}, &ok);
    if (!ok) return;
    const QString description = QInputDialog::getText(this, "Новая задача", "Описание:", QLineEdit::Normal, {}, &ok);
    if (!ok) return;
    const int id = m_app.addTask(title, description);
    if (id == -1) {
        QMessageBox::warning(this, "Ошибка", "Название задачи не может быть пустым.");
    }
}

void MainWindow::editTask() {
    const int id = selectedTaskId();
    const Task* task = TaskManager::instance().findTask(id);
    if (!task) {
        QMessageBox::information(this, "Выбор задачи", "Сначала выберите задачу.");
        return;
    }
    bool ok = false;
    const QString title = QInputDialog::getText(this, "Изменение задачи", "Название:", QLineEdit::Normal, task->title(), &ok);
    if (!ok) return;
    const QString description = QInputDialog::getText(this, "Изменение задачи", "Описание:", QLineEdit::Normal, task->description(), &ok);
    if (!ok) return;
    if (!m_app.editTask(id, title, description)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось изменить задачу.");
    }
}

void MainWindow::deleteTask() {
    const int id = selectedTaskId();
    if (id == -1) {
        QMessageBox::information(this, "Выбор задачи", "Сначала выберите задачу.");
        return;
    }
    if (QMessageBox::question(this, "Удаление", "Удалить выбранную задачу?") == QMessageBox::Yes) {
        m_app.deleteTask(id);
    }
}

void MainWindow::completeTask() {
    const int id = selectedTaskId();
    if (!m_app.markCompleted(id)) {
        QMessageBox::information(this, "Отметка задачи", "Выберите невыполненную задачу.");
    }
}

void MainWindow::startTimer() {
    const int id = selectedTaskId();
    if (!m_app.startTimer(id)) {
        QMessageBox::information(this, "Таймер", "Таймер не запущен. Возможно, уже работает другой таймер или задача не выбрана.");
    }
}

void MainWindow::stopTimer() {
    const int id = selectedTaskId();
    if (!m_app.stopTimer(id)) {
        QMessageBox::information(this, "Таймер", "Выберите задачу с запущенным таймером.");
    }
}

void MainWindow::showStatistics() {
    m_output->setPlainText(m_app.statisticsText());
}

void MainWindow::showDayReport() {
    m_output->setPlainText(m_app.reportText("day"));
}

void MainWindow::showWeekReport() {
    m_output->setPlainText(m_app.reportText("week"));
}

void MainWindow::exportPdf() {
    const QString type = QMessageBox::question(this, "Тип отчёта", "Экспортировать отчёт за день?\nНажмите «Нет» для недельного отчёта.") == QMessageBox::Yes ? "day" : "week";
    QString fileName = QFileDialog::getSaveFileName(this, "Сохранить PDF", "report.pdf", "PDF (*.pdf)");
    if (fileName.isEmpty()) {
        return;
    }
    if (!fileName.endsWith(".pdf", Qt::CaseInsensitive)) {
        fileName += ".pdf";
    }
    if (m_app.exportReportPdf(type, fileName)) {
        QMessageBox::information(this, "Экспорт", "PDF-отчёт сохранён.");
    } else {
        QMessageBox::warning(this, "Экспорт", "Не удалось сохранить PDF-отчёт.");
    }
}

void MainWindow::refreshTable() {
    const int selectedId = selectedTaskId();
    const QVector<Task>& tasks = m_app.tasks();
    m_table->setRowCount(tasks.size());
    int rowToSelect = -1;
    for (int row = 0; row < tasks.size(); ++row) {
        const Task& task = tasks[row];
        m_table->setItem(row, 0, new QTableWidgetItem(QString::number(task.id())));
        m_table->setItem(row, 1, new QTableWidgetItem(task.title()));
        m_table->setItem(row, 2, new QTableWidgetItem(task.description()));
        m_table->setItem(row, 3, new QTableWidgetItem(task.formattedTime()));
        m_table->setItem(row, 4, new QTableWidgetItem(task.isCompleted() ? "Выполнена" : "В работе"));
        m_table->setItem(row, 5, new QTableWidgetItem(task.isRunning() ? "Запущен" : "Остановлен"));
        if (task.id() == selectedId) {
            rowToSelect = row;
        }
    }
    if (rowToSelect >= 0) {
        m_table->selectRow(rowToSelect);
    }
}
