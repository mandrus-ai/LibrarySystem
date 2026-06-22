#ifndef REPORTCONTROLLER_H
#define REPORTCONTROLLER_H

#include <QVector>
#include <QDate>

#include "../models/InfoModels.h"
#include "../repositories/ReportRepository.h"

class ReportController
{
public:
    FinancialSummary loadFinancialSummary(const QDate& from, const QDate& to);
    QVector<BookIncomeInfo> loadBookIncomeTop(const QDate& from, const QDate& to, int limit);
    QVector<PenaltyReportInfo> loadPenaltyReport(const QDate& from, const QDate& to);
    QVector<DiscountReportInfo> loadDiscountReport(const QDate& from, const QDate& to);

private:
    ReportRepository repo;
};

#endif
