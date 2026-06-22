#ifndef REGISTERDIALOG_H
#define REGISTERDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>

#include "../controllers/AuthController.h"

class RegisterDialog : public QDialog
{
    Q_OBJECT
public:
    explicit RegisterDialog(QWidget* parent = nullptr);

private slots:
    void handleRegister();

private:
    QLineEdit* m_loginEdit;
    QLineEdit* m_passwordEdit;
    QLineEdit* m_repeatEdit;
    QLabel* m_errorLabel;
    QPushButton* m_registerButton;
    AuthController m_authController;
};

#endif // REGISTERDIALOG_H
