#ifndef READERCONTROLLER_H
#define READERCONTROLLER_H
#include <QVector>
#include <QString>
#include "../models/Reader.h"
#include "../repositories/ReaderRepository.h"
class ReaderController { public: QVector<Reader> loadReaders(); QVector<Reader> searchReaders(const QString& text); bool addReader(const Reader& reader, QString* error=nullptr); bool updateReader(const Reader& reader, QString* error=nullptr); bool deleteReader(int idReader, QString* error=nullptr); private: ReaderRepository repo; };
#endif
