#ifndef READER_H
#define READER_H

#include <QString>

class Reader
{
public:
    Reader();

    int idReader;
    QString lastName;
    QString firstName;
    QString middleName;
    QString address;
    QString phone;
};

#endif // READER_H
