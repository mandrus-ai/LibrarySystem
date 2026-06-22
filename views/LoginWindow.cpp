#include "LoginWindow.h"
#include "RegisterDialog.h"

#include <QVBoxLayout>
#include <QFormLayout>

LoginWindow::LoginWindow(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle("Авторизация");
    setFixedSize(380, 230);

    m_loginEdit = new QLineEdit(this);
    m_passwordEdit = new QLineEdit(this);
    m_loginButton = new QPushButton("Войти", this);
    m_registerButton = new QPushButton("Регистрация", this);
    m_errorLabel = new QLabel(this);

    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_errorLabel->setStyleSheet("color: red;");
    m_errorLabel->setWordWrap(true);

    QFormLayout* form = new QFormLayout();
    form->addRow("Логин:", m_loginEdit);
    form->addRow("Пароль:", m_passwordEdit);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(m_errorLabel);
    layout->addWidget(m_loginButton);
    layout->addWidget(m_registerButton);

    connect(m_loginButton, &QPushButton::clicked, this, &LoginWindow::handleLogin);
    connect(m_registerButton, &QPushButton::clicked, this, &LoginWindow::openRegisterDialog);
    connect(m_passwordEdit, &QLineEdit::returnPressed, this, &LoginWindow::handleLogin);
}

void LoginWindow::handleLogin()
{
    if (!m_authController.login(m_loginEdit->text(), m_passwordEdit->text())) {
        m_errorLabel->setText(m_authController.lastError());
        return;
    }
    accept();
}

void LoginWindow::openRegisterDialog()
{
    RegisterDialog dialog(this);
    dialog.exec();
}

User LoginWindow::currentUser() const
{
    return m_authController.currentUser();
}
