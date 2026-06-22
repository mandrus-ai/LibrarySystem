#include "UserController.h"

QVector<User> UserController::loadUsers()
{
    return repo.getAllUsers();
}

QVector<Role> UserController::loadRoles()
{
    return repo.getAllRoles();
}

bool UserController::updateUser(int idUser, const QString& login, const QString& passwordHash, QString* error)
{
    return repo.updateUser(idUser, login, passwordHash, error);
}

bool UserController::updateUserRole(int idUser, int idRole, QString* error)
{
    return repo.updateUserRole(idUser, idRole, error);
}

bool UserController::deleteUser(int idUser, QString* error)
{
    return repo.deleteUser(idUser, error);
}
