#ifndef READERREPOSITORY_H
#define READERREPOSITORY_H

#include <QVector>
#include <QString>

#include "../models/Reader.h"

class ReaderRepository
{
public:
    ReaderRepository();

    QVector<Reader> getAllReaders();
    QVector<Reader> searchReaders(const QString& text);
    bool addReader(const Reader& reader, QString* error = nullptr);
    bool updateReader(const Reader& reader, QString* error = nullptr);
    bool deleteReader(int idReader, QString* error = nullptr);
};

#endif // READERREPOSITORY_H
