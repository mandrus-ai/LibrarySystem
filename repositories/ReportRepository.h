#ifndef REPORTREPOSITORY_H
#define REPORTREPOSITORY_H

#include <QVector>
#include <QDate>

#include "../models/InfoModels.h"

class ReportRepository
{
public:
    ReportRepository();

    FinancialSummary getFinancialSummary(const QDate& dateFrom, const QDate& dateTo);
    QVector<BookIncomeInfo> getBookIncomeTop(const QDate& dateFrom, const QDate& dateTo, int limit);
    QVector<PenaltyReportInfo> getPenaltyReport(const QDate& dateFrom, const QDate& dateTo);
    QVector<DiscountReportInfo> getDiscountReport(const QDate& dateFrom, const QDate& dateTo);
};

#endif // REPORTREPOSITORY_H
