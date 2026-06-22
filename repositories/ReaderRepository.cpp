#include "ReaderRepository.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>

#include "../database/DatabaseManager.h"

static Reader readReader(QSqlQuery& query)
{
    Reader reader;
    reader.idReader = query.value("id_reader").toInt();
    reader.lastName = query.value("last_name").toString();
    reader.firstName = query.value("first_name").toString();
    reader.middleName = query.value("middle_name").toString();
    reader.address = query.value("address").toString();
    reader.phone = query.value("phone").toString();
    return reader;
}

static void setReaderError(QString* target, const QSqlQuery& query)
{
    if (target) {
        *target = query.lastError().text();
    }
}

ReaderRepository::ReaderRepository()
{
}

QVector<Reader> ReaderRepository::getAllReaders()
{
    QVector<Reader> readers;
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(
        "SELECT id_reader, last_name, first_name, middle_name, address, phone "
        "FROM readers ORDER BY last_name, first_name"
    );

    if (!query.exec()) {
        qDebug() << "getAllReaders error:" << query.lastError().text();
        return readers;
    }

    while (query.next()) {
        readers.append(readReader(query));
    }
    return readers;
}

QVector<Reader> ReaderRepository::searchReaders(const QString& text)
{
    QVector<Reader> readers;
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(
        "SELECT id_reader, last_name, first_name, middle_name, address, phone "
        "FROM readers "
        "WHERE last_name ILIKE :search_text "
        "   OR first_name ILIKE :search_text "
        "   OR phone ILIKE :search_text "
        "ORDER BY last_name, first_name"
    );
    query.bindValue(":search_text", "%" + text + "%");

    if (!query.exec()) {
        qDebug() << "searchReaders error:" << query.lastError().text();
        return readers;
    }

    while (query.next()) {
        readers.append(readReader(query));
    }
    return readers;
}

bool ReaderRepository::addReader(const Reader& reader, QString* error)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(
        "INSERT INTO readers (last_name, first_name, middle_name, address, phone) "
        "VALUES (:last_name, :first_name, :middle_name, :address, :phone)"
    );
    query.bindValue(":last_name", reader.lastName);
    query.bindValue(":first_name", reader.firstName);
    query.bindValue(":middle_name", reader.middleName);
    query.bindValue(":address", reader.address);
    query.bindValue(":phone", reader.phone);

    if (!query.exec()) {
        setReaderError(error, query);
        return false;
    }
    return true;
}

bool ReaderRepository::updateReader(const Reader& reader, QString* error)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(
        "UPDATE readers SET last_name = :last_name, first_name = :first_name, "
        "middle_name = :middle_name, address = :address, phone = :phone "
        "WHERE id_reader = :id_reader"
    );
    query.bindValue(":last_name", reader.lastName);
    query.bindValue(":first_name", reader.firstName);
    query.bindValue(":middle_name", reader.middleName);
    query.bindValue(":address", reader.address);
    query.bindValue(":phone", reader.phone);
    query.bindValue(":id_reader", reader.idReader);

    if (!query.exec()) {
        setReaderError(error, query);
        return false;
    }
    return true;
}

bool ReaderRepository::deleteReader(int idReader, QString* error)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare("DELETE FROM readers WHERE id_reader = :id_reader");
    query.bindValue(":id_reader", idReader);

    if (!query.exec()) {
        setReaderError(error, query);
        return false;
    }
    return true;
}
