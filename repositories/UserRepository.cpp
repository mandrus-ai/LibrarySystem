#include "UserRepository.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>

#include "../database/DatabaseManager.h"

static void setError(QString* target, const QSqlQuery& query)
{
    if (target) {
        *target = query.lastError().text();
    }
}

UserRepository::UserRepository()
{
}

std::optional<User> UserRepository::findByLogin(const QString& login)
{
    QSqlQuery query(DatabaseManager::instance().database());

    query.prepare(
        "SELECT "
        "u.id_user, u.login, u.password_hash, "
        "r.id_role, r.role_name, r.permissions "
        "FROM users u "
        "JOIN roles r ON u.id_role = r.id_role "
        "WHERE u.login = :login"
    );

    query.bindValue(":login", login);

    if (!query.exec()) {
        qDebug() << "findByLogin error:" << query.lastError().text();
        return std::nullopt;
    }

    if (!query.next()) {
        return std::nullopt;
    }

    User user;
    user.idUser = query.value("id_user").toInt();
    user.login = query.value("login").toString();
    user.passwordHash = query.value("password_hash").toString();
    user.idRole = query.value("id_role").toInt();
    user.roleName = query.value("role_name").toString();
    user.permissions = query.value("permissions").toString();

    return user;
}

bool UserRepository::createUser(const QString& login, const QString& passwordHash, QString* error)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(
        "INSERT INTO users (id_role, login, password_hash) "
        "VALUES ((SELECT id_role FROM roles WHERE role_name = 'librarian'), :login, :password_hash)"
    );
    query.bindValue(":login", login);
    query.bindValue(":password_hash", passwordHash);

    if (!query.exec()) {
        setError(error, query);
        return false;
    }
    return true;
}

QVector<User> UserRepository::getAllUsers()
{
    QVector<User> users;
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(
        "SELECT u.id_user, u.login, u.password_hash, r.id_role, r.role_name, r.permissions "
        "FROM users u JOIN roles r ON u.id_role = r.id_role "
        "ORDER BY u.id_user"
    );

    if (!query.exec()) {
        qDebug() << "getAllUsers error:" << query.lastError().text();
        return users;
    }

    while (query.next()) {
        User user;
        user.idUser = query.value("id_user").toInt();
        user.login = query.value("login").toString();
        user.passwordHash = query.value("password_hash").toString();
        user.idRole = query.value("id_role").toInt();
        user.roleName = query.value("role_name").toString();
        user.permissions = query.value("permissions").toString();
        users.append(user);
    }

    return users;
}

QVector<Role> UserRepository::getAllRoles()
{
    QVector<Role> roles;
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare("SELECT id_role, role_name FROM roles ORDER BY id_role");

    if (!query.exec()) {
        qDebug() << "getAllRoles error:" << query.lastError().text();
        return roles;
    }

    while (query.next()) {
        Role role;
        role.idRole = query.value("id_role").toInt();
        role.roleName = query.value("role_name").toString();
        roles.append(role);
    }

    return roles;
}

bool UserRepository::updateUser(int idUser, const QString& login, const QString& passwordHash, QString* error)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(
        "UPDATE users SET login = :login, password_hash = :password_hash "
        "WHERE id_user = :id_user"
    );
    query.bindValue(":login", login);
    query.bindValue(":password_hash", passwordHash);
    query.bindValue(":id_user", idUser);

    if (!query.exec()) {
        setError(error, query);
        return false;
    }
    return true;
}

bool UserRepository::updateUserRole(int idUser, int idRole, QString* error)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare("UPDATE users SET id_role = :id_role WHERE id_user = :id_user");
    query.bindValue(":id_role", idRole);
    query.bindValue(":id_user", idUser);

    if (!query.exec()) {
        setError(error, query);
        return false;
    }
    return true;
}

bool UserRepository::deleteUser(int idUser, QString* error)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare("DELETE FROM users WHERE id_user = :id_user");
    query.bindValue(":id_user", idUser);

    if (!query.exec()) {
        setError(error, query);
        return false;
    }
    return true;
}
