#ifndef BOOKREPOSITORY_H
#define BOOKREPOSITORY_H

#include <QVector>
#include <QString>

#include "../models/Tariff.h"
#include "../models/Book.h"
#include "../models/BookCopy.h"
#include "../models/InfoModels.h"

class BookRepository
{
public:
    BookRepository();

    QVector<Tariff> getTariffs();
    bool addTariff(const Tariff& tariff, QString* error = nullptr);
    bool updateTariff(const Tariff& tariff, QString* error = nullptr);
    bool deleteTariff(int idTariff, QString* error = nullptr);

    QVector<Book> getBooks();
    bool addBook(const Book& book, QString* error = nullptr);
    bool deleteBook(int idBook, QString* error = nullptr);
    bool updateBookTariff(int idBook, int idTariff, QString* error = nullptr);

    QVector<BookCopy> getCopiesByBook(int idBook);
    bool addCopy(const BookCopy& copy, QString* error = nullptr);
    bool updateCopy(const BookCopy& copy, QString* error = nullptr);
    bool deleteCopy(int idCopy, QString* error = nullptr);

    QVector<AvailableCopyInfo> getAvailableCopies(const QString& searchText = QString());
};

#endif // BOOKREPOSITORY_H
