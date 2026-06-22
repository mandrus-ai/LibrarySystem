#include "BookRepository.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>

#include "../database/DatabaseManager.h"

static void setBookError(QString* target, const QSqlQuery& query)
{
    if (target) {
        *target = query.lastError().text();
    }
}

BookRepository::BookRepository()
{
}

QVector<Tariff> BookRepository::getTariffs()
{
    QVector<Tariff> tariffs;
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(
        "SELECT id_tariff, tariff_name, value_category, deposit_amount, min_cost, cost_per_day "
        "FROM tariffs ORDER BY id_tariff"
    );

    if (!query.exec()) {
        qDebug() << "getTariffs error:" << query.lastError().text();
        return tariffs;
    }

    while (query.next()) {
        Tariff t;
        t.idTariff = query.value("id_tariff").toInt();
        t.tariffName = query.value("tariff_name").toString();
        t.valueCategory = query.value("value_category").toString();
        t.depositAmount = query.value("deposit_amount").toDouble();
        t.minCost = query.value("min_cost").toDouble();
        t.costPerDay = query.value("cost_per_day").toDouble();
        tariffs.append(t);
    }
    return tariffs;
}

bool BookRepository::addTariff(const Tariff& tariff, QString* error)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(
        "INSERT INTO tariffs (tariff_name, deposit_amount, min_cost, cost_per_day, value_category) "
        "VALUES (:tariff_name, :deposit_amount, :min_cost, :cost_per_day, :value_category)"
    );
    query.bindValue(":tariff_name", tariff.tariffName);
    query.bindValue(":deposit_amount", tariff.depositAmount);
    query.bindValue(":min_cost", tariff.minCost);
    query.bindValue(":cost_per_day", tariff.costPerDay);
    query.bindValue(":value_category", tariff.valueCategory);

    if (!query.exec()) {
        setBookError(error, query);
        return false;
    }
    return true;
}

bool BookRepository::updateTariff(const Tariff& tariff, QString* error)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(
        "UPDATE tariffs SET tariff_name = :tariff_name, deposit_amount = :deposit_amount, "
        "min_cost = :min_cost, cost_per_day = :cost_per_day, value_category = :value_category "
        "WHERE id_tariff = :id_tariff"
    );
    query.bindValue(":tariff_name", tariff.tariffName);
    query.bindValue(":deposit_amount", tariff.depositAmount);
    query.bindValue(":min_cost", tariff.minCost);
    query.bindValue(":cost_per_day", tariff.costPerDay);
    query.bindValue(":value_category", tariff.valueCategory);
    query.bindValue(":id_tariff", tariff.idTariff);

    if (!query.exec()) {
        setBookError(error, query);
        return false;
    }
    return true;
}

bool BookRepository::deleteTariff(int idTariff, QString* error)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare("DELETE FROM tariffs WHERE id_tariff = :id_tariff");
    query.bindValue(":id_tariff", idTariff);

    if (!query.exec()) {
        setBookError(error, query);
        return false;
    }
    return true;
}

QVector<Book> BookRepository::getBooks()
{
    QVector<Book> books;
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(
        "SELECT b.id_book, b.id_tariff, b.title, b.author, b.genre, "
        "t.tariff_name, t.value_category, t.deposit_amount, t.min_cost, t.cost_per_day "
        "FROM books b JOIN tariffs t ON b.id_tariff = t.id_tariff "
        "ORDER BY b.title, b.author"
    );

    if (!query.exec()) {
        qDebug() << "getBooks error:" << query.lastError().text();
        return books;
    }

    while (query.next()) {
        Book b;
        b.idBook = query.value("id_book").toInt();
        b.idTariff = query.value("id_tariff").toInt();
        b.title = query.value("title").toString();
        b.author = query.value("author").toString();
        b.genre = query.value("genre").toString();
        b.tariffName = query.value("tariff_name").toString();
        b.valueCategory = query.value("value_category").toString();
        b.depositAmount = query.value("deposit_amount").toDouble();
        b.minCost = query.value("min_cost").toDouble();
        b.costPerDay = query.value("cost_per_day").toDouble();
        books.append(b);
    }
    return books;
}

bool BookRepository::addBook(const Book& book, QString* error)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(
        "INSERT INTO books (id_tariff, title, author, genre) "
        "VALUES (:id_tariff, :title, :author, :genre)"
    );
    query.bindValue(":id_tariff", book.idTariff);
    query.bindValue(":title", book.title);
    query.bindValue(":author", book.author);
    query.bindValue(":genre", book.genre);

    if (!query.exec()) {
        setBookError(error, query);
        return false;
    }
    return true;
}

bool BookRepository::deleteBook(int idBook, QString* error)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare("DELETE FROM books WHERE id_book = :id_book");
    query.bindValue(":id_book", idBook);

    if (!query.exec()) {
        setBookError(error, query);
        return false;
    }
    return true;
}

bool BookRepository::updateBookTariff(int idBook, int idTariff, QString* error)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare("UPDATE books SET id_tariff = :id_tariff WHERE id_book = :id_book");
    query.bindValue(":id_tariff", idTariff);
    query.bindValue(":id_book", idBook);

    if (!query.exec()) {
        setBookError(error, query);
        return false;
    }
    return true;
}

QVector<BookCopy> BookRepository::getCopiesByBook(int idBook)
{
    QVector<BookCopy> copies;
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(
        "SELECT id_copy, id_book, inventory_number, copy_status, copy_condition "
        "FROM book_copies WHERE id_book = :id_book ORDER BY inventory_number"
    );
    query.bindValue(":id_book", idBook);

    if (!query.exec()) {
        qDebug() << "getCopiesByBook error:" << query.lastError().text();
        return copies;
    }

    while (query.next()) {
        BookCopy c;
        c.idCopy = query.value("id_copy").toInt();
        c.idBook = query.value("id_book").toInt();
        c.inventoryNumber = query.value("inventory_number").toString();
        c.copyStatus = query.value("copy_status").toString();
        c.copyCondition = query.value("copy_condition").toString();
        copies.append(c);
    }
    return copies;
}

bool BookRepository::addCopy(const BookCopy& copy, QString* error)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(
        "INSERT INTO book_copies (id_book, inventory_number, copy_status, copy_condition) "
        "VALUES (:id_book, :inventory_number, 'доступен', :copy_condition)"
    );
    query.bindValue(":id_book", copy.idBook);
    query.bindValue(":inventory_number", copy.inventoryNumber);
    query.bindValue(":copy_condition", copy.copyCondition);

    if (!query.exec()) {
        setBookError(error, query);
        return false;
    }
    return true;
}

bool BookRepository::updateCopy(const BookCopy& copy, QString* error)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(
        "UPDATE book_copies SET inventory_number = :inventory_number, "
        "copy_status = :copy_status, copy_condition = :copy_condition "
        "WHERE id_copy = :id_copy"
    );
    query.bindValue(":inventory_number", copy.inventoryNumber);
    query.bindValue(":copy_status", copy.copyStatus);
    query.bindValue(":copy_condition", copy.copyCondition);
    query.bindValue(":id_copy", copy.idCopy);

    if (!query.exec()) {
        setBookError(error, query);
        return false;
    }
    return true;
}

bool BookRepository::deleteCopy(int idCopy, QString* error)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare("DELETE FROM book_copies WHERE id_copy = :id_copy");
    query.bindValue(":id_copy", idCopy);

    if (!query.exec()) {
        setBookError(error, query);
        return false;
    }
    return true;
}

QVector<AvailableCopyInfo> BookRepository::getAvailableCopies(const QString& searchText)
{
    QVector<AvailableCopyInfo> copies;
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(
        "SELECT bc.id_copy, bc.inventory_number, b.title, b.author, b.genre, "
        "t.deposit_amount, t.min_cost, t.cost_per_day "
        "FROM book_copies bc "
        "JOIN books b ON bc.id_book = b.id_book "
        "JOIN tariffs t ON b.id_tariff = t.id_tariff "
        "WHERE bc.copy_status = 'доступен' "
        "AND (:search_text = '' OR b.title ILIKE :like_text OR b.author ILIKE :like_text OR bc.inventory_number ILIKE :like_text) "
        "ORDER BY b.title, bc.inventory_number"
    );
    QString trimmed = searchText.trimmed();
    query.bindValue(":search_text", trimmed);
    query.bindValue(":like_text", "%" + trimmed + "%");

    if (!query.exec()) {
        qDebug() << "getAvailableCopies error:" << query.lastError().text();
        return copies;
    }

    while (query.next()) {
        AvailableCopyInfo c;
        c.idCopy = query.value("id_copy").toInt();
        c.inventoryNumber = query.value("inventory_number").toString();
        c.title = query.value("title").toString();
        c.author = query.value("author").toString();
        c.genre = query.value("genre").toString();
        c.depositAmount = query.value("deposit_amount").toDouble();
        c.minCost = query.value("min_cost").toDouble();
        c.costPerDay = query.value("cost_per_day").toDouble();
        copies.append(c);
    }
    return copies;
}
