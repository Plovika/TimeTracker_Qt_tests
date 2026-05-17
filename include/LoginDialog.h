#pragma once

#include <QDialog>

class QLineEdit;
class QLabel;
class QPushButton;

class LoginDialog final : public QDialog {
    Q_OBJECT
public:
    explicit LoginDialog(QWidget* parent = nullptr);

private slots:
    void handleLogin();
    void handleRegister();

private:
    QLineEdit* m_loginEdit = nullptr;
    QLineEdit* m_passwordEdit = nullptr;
    QLabel* m_statusLabel = nullptr;
};
