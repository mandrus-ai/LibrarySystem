#ifndef RETURNREPOSITORY_H
#define RETURNREPOSITORY_H

#include <QVector>
#include <QDate>
#include <QString>

#include "../models/InfoModels.h"

class ReturnRepository
{
public:
    ReturnRepository();

    bool createReturn(int idLoan, const QDate& actualReturnDate, QString* error = nullptr);
    QVector<ReturnInfo> getReturns(const QString& searchText = QString());
    QVector<Penalty> getPenalties();
    bool addPenaltyToReturn(int idReturn, int idPenalty, QString* error = nullptr);
    QVector<Category> getAvailableCategoriesForReturn(int idReturn);
    bool addCategoryToReturn(int idReturn, int idCategory, QString* error = nullptr);
};

#endif // RETURNREPOSITORY_H
