#ifndef BOOK_H
#define BOOK_H

#include <QString>

class Book
{
public:
    Book();

    int idBook;
    int idTariff;
    QString title;
    QString author;
    QString genre;
    QString tariffName;
    QString valueCategory;
    double depositAmount;
    double minCost;
    double costPerDay;
};

#endif // BOOK_H
