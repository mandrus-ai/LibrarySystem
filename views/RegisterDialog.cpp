#include "RegisterDialog.h"

#include <QVBoxLayout>
#include <QFormLayout>
#include <QMessageBox>

RegisterDialog::RegisterDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle("Регистрация");
    setFixedSize(380, 240);

    m_loginEdit = new QLineEdit(this);
    m_passwordEdit = new QLineEdit(this);
    m_repeatEdit = new QLineEdit(this);
    m_errorLabel = new QLabel(this);
    m_registerButton = new QPushButton("Зарегистрироваться", this);

    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_repeatEdit->setEchoMode(QLineEdit::Password);
    m_errorLabel->setStyleSheet("color: red;");
    m_errorLabel->setWordWrap(true);

    QFormLayout* form = new QFormLayout();
    form->addRow("Логин:", m_loginEdit);
    form->addRow("Пароль:", m_passwordEdit);
    form->addRow("Повтор пароля:", m_repeatEdit);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(m_errorLabel);
    layout->addWidget(m_registerButton);

    connect(m_registerButton, &QPushButton::clicked, this, &RegisterDialog::handleRegister);
}

void RegisterDialog::handleRegister()
{
    if (!m_authController.registerUser(m_loginEdit->text(), m_passwordEdit->text(), m_repeatEdit->text())) {
        m_errorLabel->setText(m_authController.lastError());
        return;
    }

    QMessageBox::information(this, "Регистрация", "Пользователь создан. По умолчанию назначена роль librarian.");
    accept();
}
