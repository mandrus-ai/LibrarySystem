#ifndef BOOKCOPY_H
#define BOOKCOPY_H

#include <QString>

class BookCopy
{
public:
    BookCopy();

    int idCopy;
    int idBook;
    QString inventoryNumber;
    QString copyStatus;
    QString copyCondition;
};

#endif // BOOKCOPY_H
