#include "ReaderController.h"
QVector<Reader> ReaderController::loadReaders(){return repo.getAllReaders();}
QVector<Reader> ReaderController::searchReaders(const QString& text){return repo.searchReaders(text);}
bool ReaderController::addReader(const Reader& reader, QString* error){return repo.addReader(reader,error);} 
bool ReaderController::updateReader(const Reader& reader, QString* error){return repo.updateReader(reader,error);} 
bool ReaderController::deleteReader(int idReader, QString* error){return repo.deleteReader(idReader,error);} 
