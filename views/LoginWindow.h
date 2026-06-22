#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>

#include "../controllers/AuthController.h"
#include "../models/User.h"

class LoginWindow : public QDialog
{
    Q_OBJECT
public:
    explicit LoginWindow(QWidget* parent = nullptr);
    User currentUser() const;

private slots:
    void handleLogin();
    void openRegisterDialog();

private:
    QLineEdit* m_loginEdit;
    QLineEdit* m_passwordEdit;
    QPushButton* m_loginButton;
    QPushButton* m_registerButton;
    QLabel* m_errorLabel;
    AuthController m_authController;
};

#endif // LOGINWINDOW_H
