#include "LoginDialog.h"

#include "AuthManager.h"

#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

LoginDialog::LoginDialog(QWidget* parent) : QDialog(parent) {
    setWindowTitle("Тайм-трекер — вход");
    setMinimumWidth(380);

    auto* title = new QLabel("Вход в тайм-трекер");
    QFont titleFont = title->font();
    titleFont.setPointSize(15);
    titleFont.setBold(true);
    title->setFont(titleFont);

    m_loginEdit = new QLineEdit;
    m_loginEdit->setPlaceholderText("Например, student");
    m_passwordEdit = new QLineEdit;
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_passwordEdit->setPlaceholderText("Пароль");

    auto* form = new QFormLayout;
    form->addRow("Логин:", m_loginEdit);
    form->addRow("Пароль:", m_passwordEdit);

    auto* loginButton = new QPushButton("Войти");
    auto* registerButton = new QPushButton("Зарегистрироваться");
    connect(loginButton, &QPushButton::clicked, this, &LoginDialog::handleLogin);
    connect(registerButton, &QPushButton::clicked, this, &LoginDialog::handleRegister);

    auto* buttons = new QHBoxLayout;
    buttons->addWidget(loginButton);
    buttons->addWidget(registerButton);

    m_statusLabel = new QLabel("Создайте пользователя или войдите в существующий аккаунт.");
    m_statusLabel->setWordWrap(true);

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(title);
    layout->addLayout(form);
    layout->addLayout(buttons);
    layout->addWidget(m_statusLabel);
}

void LoginDialog::handleLogin() {
    QString error;
    if (AuthManager::instance().loginUser(m_loginEdit->text(), m_passwordEdit->text(), &error)) {
        accept();
        return;
    }
    m_statusLabel->setText(error);
}

void LoginDialog::handleRegister() {
    QString error;
    if (AuthManager::instance().registerUser(m_loginEdit->text(), m_passwordEdit->text(), &error)) {
        m_statusLabel->setText("Регистрация выполнена. Теперь нажмите «Войти».");
        return;
    }
    m_statusLabel->setText(error);
}
