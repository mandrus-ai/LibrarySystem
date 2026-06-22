#ifndef AUTHCONTROLLER_H
#define AUTHCONTROLLER_H

#include <optional>
#include <QString>

#include "../models/User.h"
#include "../repositories/UserRepository.h"

class AuthController
{
public:
    AuthController();

    bool login(const QString& login, const QString& password);
    bool registerUser(const QString& login, const QString& password, const QString& passwordRepeat);
    bool updateCurrentUserData(const QString& login, const QString& password);

    User currentUser() const;
    QString lastError() const;

private:
    QString hashPassword(const QString& password) const;
    bool isPasswordStrong(const QString& password) const;

private:
    UserRepository m_userRepository;
    std::optional<User> m_currentUser;
    QString m_lastError;
};

#endif // AUTHCONTROLLER_H
