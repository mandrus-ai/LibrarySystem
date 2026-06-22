#ifndef BOOKCONTROLLER_H
#define BOOKCONTROLLER_H

#include <QVector>
#include <QString>

#include "../models/Tariff.h"
#include "../models/Book.h"
#include "../models/BookCopy.h"
#include "../models/InfoModels.h"
#include "../repositories/BookRepository.h"

class BookController
{
public:
    QVector<Tariff> loadTariffs();
    bool addTariff(const Tariff& tariff, QString* error = nullptr);
    bool updateTariff(const Tariff& tariff, QString* error = nullptr);
    bool deleteTariff(int idTariff, QString* error = nullptr);

    QVector<Book> loadBooks();
    bool addBook(const Book& book, QString* error = nullptr);
    bool deleteBook(int idBook, QString* error = nullptr);
    bool updateBookTariff(int idBook, int idTariff, QString* error = nullptr);

    QVector<BookCopy> loadCopiesByBook(int idBook);
    bool addCopy(const BookCopy& copy, QString* error = nullptr);
    bool updateCopy(const BookCopy& copy, QString* error = nullptr);
    bool deleteCopy(int idCopy, QString* error = nullptr);

    QVector<AvailableCopyInfo> loadAvailableCopies(const QString& searchText = QString());

private:
    BookRepository repo;
};

#endif
