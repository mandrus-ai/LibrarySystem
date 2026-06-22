#include "ReportController.h"

FinancialSummary ReportController::loadFinancialSummary(const QDate& from, const QDate& to)
{
    return repo.getFinancialSummary(from, to);
}

QVector<BookIncomeInfo> ReportController::loadBookIncomeTop(const QDate& from, const QDate& to, int limit)
{
    return repo.getBookIncomeTop(from, to, limit);
}

QVector<PenaltyReportInfo> ReportController::loadPenaltyReport(const QDate& from, const QDate& to)
{
    return repo.getPenaltyReport(from, to);
}

QVector<DiscountReportInfo> ReportController::loadDiscountReport(const QDate& from, const QDate& to)
{
    return repo.getDiscountReport(from, to);
}
