#ifndef LOANRETURNCONTROLLER_H
#define LOANRETURNCONTROLLER_H

#include <QVector>
#include <QDate>
#include <QString>

#include "../models/InfoModels.h"
#include "../repositories/LoanRepository.h"
#include "../repositories/ReturnRepository.h"

class LoanReturnController
{
public:
    QVector<ActiveLoanInfo> loadActiveLoans(const QString& searchText = QString());
    bool createLoan(int idCopy, int idReader, const QDate& issueDate, const QDate& plannedReturnDate, double depositPaid, QString* error = nullptr);
    bool createReturn(int idLoan, const QDate& actualReturnDate, QString* error = nullptr);
    QVector<ReturnInfo> loadReturns(const QString& searchText = QString());
    QVector<Penalty> loadPenalties();
    bool addPenaltyToReturn(int idReturn, int idPenalty, QString* error = nullptr);
    QVector<Category> loadAvailableCategoriesForReturn(int idReturn);
    bool addCategoryToReturn(int idReturn, int idCategory, QString* error = nullptr);

private:
    LoanRepository loanRepo;
    ReturnRepository returnRepo;
};

#endif
