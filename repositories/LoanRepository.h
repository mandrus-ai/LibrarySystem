#ifndef LOANREPOSITORY_H
#define LOANREPOSITORY_H

#include <QVector>
#include <QDate>
#include <QString>

#include "../models/InfoModels.h"

class LoanRepository
{
public:
    LoanRepository();

    QVector<ActiveLoanInfo> getActiveLoans(const QString& searchText = QString());
    bool createLoan(int idCopy, int idReader, const QDate& issueDate, const QDate& plannedReturnDate, double depositPaid, QString* error = nullptr);
};

#endif // LOANREPOSITORY_H
