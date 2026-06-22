#ifndef USER_H
#define USER_H

#include <QString>

class User
{
public:
    User();

    int idUser;
    int idRole;
    QString login;
    QString passwordHash;
    QString roleName;
    QString permissions;
};

#endif // USER_H
