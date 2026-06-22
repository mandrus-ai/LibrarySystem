#ifndef USERREPOSITORY_H
#define USERREPOSITORY_H

#include <optional>
#include <QVector>
#include <QString>

#include "../models/User.h"
#include "../models/Role.h"

class UserRepository
{
public:
    UserRepository();

    std::optional<User> findByLogin(const QString& login);
    bool createUser(const QString& login, const QString& passwordHash, QString* error = nullptr);
    QVector<User> getAllUsers();
    QVector<Role> getAllRoles();
    bool updateUser(int idUser, const QString& login, const QString& passwordHash, QString* error = nullptr);
    bool updateUserRole(int idUser, int idRole, QString* error = nullptr);
    bool deleteUser(int idUser, QString* error = nullptr);
};

#endif // USERREPOSITORY_H
