#include "AuthController.h"

#include <QCryptographicHash>
#include <QRegularExpression>

AuthController::AuthController()
{
}

bool AuthController::login(const QString& login, const QString& password)
{
    if (login.trimmed().isEmpty()) {
        m_lastError = "Введите логин.";
        return false;
    }
    if (password.isEmpty()) {
        m_lastError = "Введите пароль.";
        return false;
    }

    std::optional<User> user = m_userRepository.findByLogin(login.trimmed());
    if (!user.has_value()) {
        m_lastError = "Пользователь с таким логином не найден.";
        return false;
    }

    if (hashPassword(password) != user->passwordHash) {
        m_lastError = "Неверный пароль.";
        return false;
    }

    m_currentUser = user;
    m_lastError.clear();
    return true;
}

bool AuthController::registerUser(const QString& login, const QString& password, const QString& passwordRepeat)
{
    if (login.trimmed().isEmpty()) {
        m_lastError = "Введите логин.";
        return false;
    }
    if (password != passwordRepeat) {
        m_lastError = "Пароли не совпадают.";
        return false;
    }
    if (!isPasswordStrong(password)) {
        m_lastError = "Пароль должен содержать минимум 8 символов, цифру, заглавную букву и специальный символ.";
        return false;
    }
    if (m_userRepository.findByLogin(login.trimmed()).has_value()) {
        m_lastError = "Пользователь с таким логином уже существует.";
        return false;
    }

    QString error;
    if (!m_userRepository.createUser(login.trimmed(), hashPassword(password), &error)) {
        m_lastError = "Не удалось создать пользователя: " + error;
        return false;
    }

    m_lastError.clear();
    return true;
}

bool AuthController::updateCurrentUserData(const QString& login, const QString& password)
{
    if (!m_currentUser.has_value()) {
        m_lastError = "Текущий пользователь не задан.";
        return false;
    }
    if (login.trimmed().isEmpty()) {
        m_lastError = "Введите логин.";
        return false;
    }
    if (!isPasswordStrong(password)) {
        m_lastError = "Пароль должен содержать минимум 8 символов, цифру, заглавную букву и специальный символ.";
        return false;
    }

    QString error;
    if (!m_userRepository.updateUser(m_currentUser->idUser, login.trimmed(), hashPassword(password), &error)) {
        m_lastError = "Не удалось обновить данные пользователя: " + error;
        return false;
    }

    m_currentUser->login = login.trimmed();
    m_currentUser->passwordHash = hashPassword(password);
    m_lastError.clear();
    return true;
}

User AuthController::currentUser() const
{
    return m_currentUser.value_or(User());
}

QString AuthController::lastError() const
{
    return m_lastError;
}

QString AuthController::hashPassword(const QString& password) const
{
    QByteArray hash = QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256);
    return QString(hash.toHex());
}

bool AuthController::isPasswordStrong(const QString& password) const
{
    QRegularExpression re("^(?=.*[A-Z])(?=.*[0-9])(?=.*[^A-Za-z0-9]).{8,}$");
    return re.match(password).hasMatch();
}
