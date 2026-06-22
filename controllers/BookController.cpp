#include "BookController.h"

QVector<Tariff> BookController::loadTariffs()
{
    return repo.getTariffs();
}

bool BookController::addTariff(const Tariff& tariff, QString* error)
{
    return repo.addTariff(tariff, error);
}

bool BookController::updateTariff(const Tariff& tariff, QString* error)
{
    return repo.updateTariff(tariff, error);
}

bool BookController::deleteTariff(int idTariff, QString* error)
{
    return repo.deleteTariff(idTariff, error);
}

QVector<Book> BookController::loadBooks()
{
    return repo.getBooks();
}

bool BookController::addBook(const Book& book, QString* error)
{
    return repo.addBook(book, error);
}

bool BookController::deleteBook(int idBook, QString* error)
{
    return repo.deleteBook(idBook, error);
}

bool BookController::updateBookTariff(int idBook, int idTariff, QString* error)
{
    return repo.updateBookTariff(idBook, idTariff, error);
}

QVector<BookCopy> BookController::loadCopiesByBook(int idBook)
{
    return repo.getCopiesByBook(idBook);
}

bool BookController::addCopy(const BookCopy& copy, QString* error)
{
    return repo.addCopy(copy, error);
}

bool BookController::updateCopy(const BookCopy& copy, QString* error)
{
    return repo.updateCopy(copy, error);
}

bool BookController::deleteCopy(int idCopy, QString* error)
{
    return repo.deleteCopy(idCopy, error);
}

QVector<AvailableCopyInfo> BookController::loadAvailableCopies(const QString& searchText)
{
    return repo.getAvailableCopies(searchText);
}
