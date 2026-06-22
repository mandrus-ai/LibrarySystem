#ifndef USERCONTROLLER_H
#define USERCONTROLLER_H

#include <QVector>
#include <QString>

#include "../models/User.h"
#include "../models/Role.h"
#include "../repositories/UserRepository.h"

class UserController
{
public:
    QVector<User> loadUsers();
    QVector<Role> loadRoles();

    bool updateUser(int idUser, const QString& login, const QString& passwordHash, QString* error = nullptr);
    bool updateUserRole(int idUser, int idRole, QString* error = nullptr);
    bool deleteUser(int idUser, QString* error = nullptr);

private:
    UserRepository repo;
};

#endif
