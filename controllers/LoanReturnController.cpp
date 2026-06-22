#include "LoanReturnController.h"

QVector<ActiveLoanInfo> LoanReturnController::loadActiveLoans(const QString& searchText)
{
    return loanRepo.getActiveLoans(searchText);
}

bool LoanReturnController::createLoan(int idCopy, int idReader, const QDate& issueDate, const QDate& plannedReturnDate, double depositPaid, QString* error)
{
    return loanRepo.createLoan(idCopy, idReader, issueDate, plannedReturnDate, depositPaid, error);
}

bool LoanReturnController::createReturn(int idLoan, const QDate& actualReturnDate, QString* error)
{
    return returnRepo.createReturn(idLoan, actualReturnDate, error);
}

QVector<ReturnInfo> LoanReturnController::loadReturns(const QString& searchText)
{
    return returnRepo.getReturns(searchText);
}

QVector<Penalty> LoanReturnController::loadPenalties()
{
    return returnRepo.getPenalties();
}

bool LoanReturnController::addPenaltyToReturn(int idReturn, int idPenalty, QString* error)
{
    return returnRepo.addPenaltyToReturn(idReturn, idPenalty, error);
}

QVector<Category> LoanReturnController::loadAvailableCategoriesForReturn(int idReturn)
{
    return returnRepo.getAvailableCategoriesForReturn(idReturn);
}

bool LoanReturnController::addCategoryToReturn(int idReturn, int idCategory, QString* error)
{
    return returnRepo.addCategoryToReturn(idReturn, idCategory, error);
}
