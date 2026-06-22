#include "ReportRepository.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>

#include "../database/DatabaseManager.h"

ReportRepository::ReportRepository()
{
}

FinancialSummary ReportRepository::getFinancialSummary(const QDate& dateFrom, const QDate& dateTo)
{
    FinancialSummary summary;
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(
        "WITH return_discount_sums AS ( "
        "    SELECT rc.id_return, LEAST(SUM(c.discount_percent), 100) AS discount_percent "
        "    FROM return_categories rc JOIN categories c ON rc.id_category = c.id_category "
        "    GROUP BY rc.id_return "
        "), return_penalty_sums AS ( "
        "    SELECT rp.id_return, SUM(p.amount) AS penalty_amount "
        "    FROM return_penalties rp JOIN penalties p ON rp.id_penalty = p.id_penalty "
        "    GROUP BY rp.id_return "
        "), return_finance AS ( "
        "    SELECT br.id_return, "
        "    GREATEST((br.actual_return_date - bl.issue_date), 1) AS rental_days, "
        "    (GREATEST((br.actual_return_date - bl.issue_date), 1) * t.cost_per_day + t.min_cost) AS rental_cost, "
        "    ((GREATEST((br.actual_return_date - bl.issue_date), 1) * t.cost_per_day + t.min_cost) * COALESCE(rds.discount_percent, 0) / 100) AS discount_amount, "
        "    ((GREATEST((br.actual_return_date - bl.issue_date), 1) * t.cost_per_day + t.min_cost) * (1 - COALESCE(rds.discount_percent, 0) / 100)) AS rental_income_after_discount, "
        "    COALESCE(rps.penalty_amount, 0) AS penalty_amount "
        "    FROM book_returns br "
        "    JOIN book_loans bl ON br.id_loan = bl.id_loan "
        "    JOIN book_copies bc ON bl.id_copy = bc.id_copy "
        "    JOIN books b ON bc.id_book = b.id_book "
        "    JOIN tariffs t ON b.id_tariff = t.id_tariff "
        "    LEFT JOIN return_discount_sums rds ON br.id_return = rds.id_return "
        "    LEFT JOIN return_penalty_sums rps ON br.id_return = rps.id_return "
        "    WHERE br.actual_return_date BETWEEN :date_from AND :date_to "
        ") SELECT COUNT(id_return) AS returns_count, "
        "COALESCE(SUM(rental_days), 0) AS total_rental_days, "
        "COALESCE(SUM(rental_cost), 0) AS rental_income_before_discount, "
        "COALESCE(SUM(discount_amount), 0) AS discount_loss, "
        "COALESCE(SUM(rental_income_after_discount), 0) AS rental_income_after_discount, "
        "COALESCE(SUM(penalty_amount), 0) AS penalty_income, "
        "COALESCE(SUM(rental_income_after_discount + penalty_amount), 0) AS total_income "
        "FROM return_finance"
    );
    query.bindValue(":date_from", dateFrom);
    query.bindValue(":date_to", dateTo);

    if (!query.exec()) {
        qDebug() << "getFinancialSummary error:" << query.lastError().text();
        return summary;
    }
    if (query.next()) {
        summary.returnsCount = query.value("returns_count").toInt();
        summary.totalRentalDays = query.value("total_rental_days").toInt();
        summary.rentalIncomeBeforeDiscount = query.value("rental_income_before_discount").toDouble();
        summary.discountLoss = query.value("discount_loss").toDouble();
        summary.rentalIncomeAfterDiscount = query.value("rental_income_after_discount").toDouble();
        summary.penaltyIncome = query.value("penalty_income").toDouble();
        summary.totalIncome = query.value("total_income").toDouble();
    }
    return summary;
}

QVector<BookIncomeInfo> ReportRepository::getBookIncomeTop(const QDate& dateFrom, const QDate& dateTo, int limit)
{
    QVector<BookIncomeInfo> result;
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(
        "WITH return_discount_sums AS ( "
        "    SELECT rc.id_return, LEAST(SUM(c.discount_percent), 100) AS discount_percent "
        "    FROM return_categories rc JOIN categories c ON rc.id_category = c.id_category GROUP BY rc.id_return "
        "), return_penalty_sums AS ( "
        "    SELECT rp.id_return, SUM(p.amount) AS penalty_amount "
        "    FROM return_penalties rp JOIN penalties p ON rp.id_penalty = p.id_penalty GROUP BY rp.id_return "
        ") SELECT b.id_book, b.title, b.author, COUNT(br.id_return) AS returns_count, "
        "SUM(GREATEST((br.actual_return_date - bl.issue_date), 1)) AS total_rental_days, "
        "SUM((GREATEST((br.actual_return_date - bl.issue_date), 1) * t.cost_per_day + t.min_cost) * (1 - COALESCE(rds.discount_percent, 0) / 100)) AS rental_income, "
        "SUM(COALESCE(rps.penalty_amount, 0)) AS penalty_income, "
        "SUM((GREATEST((br.actual_return_date - bl.issue_date), 1) * t.cost_per_day + t.min_cost) * (1 - COALESCE(rds.discount_percent, 0) / 100) + COALESCE(rps.penalty_amount, 0)) AS total_income "
        "FROM book_returns br "
        "JOIN book_loans bl ON br.id_loan = bl.id_loan "
        "JOIN book_copies bc ON bl.id_copy = bc.id_copy "
        "JOIN books b ON bc.id_book = b.id_book "
        "JOIN tariffs t ON b.id_tariff = t.id_tariff "
        "LEFT JOIN return_discount_sums rds ON br.id_return = rds.id_return "
        "LEFT JOIN return_penalty_sums rps ON br.id_return = rps.id_return "
        "WHERE br.actual_return_date BETWEEN :date_from AND :date_to "
        "GROUP BY b.id_book, b.title, b.author ORDER BY total_income DESC LIMIT :limit"
    );
    query.bindValue(":date_from", dateFrom);
    query.bindValue(":date_to", dateTo);
    query.bindValue(":limit", limit);
    if (!query.exec()) {
        qDebug() << "getBookIncomeTop error:" << query.lastError().text();
        return result;
    }
    while (query.next()) {
        BookIncomeInfo i;
        i.idBook = query.value("id_book").toInt();
        i.title = query.value("title").toString();
        i.author = query.value("author").toString();
        i.returnsCount = query.value("returns_count").toInt();
        i.totalRentalDays = query.value("total_rental_days").toInt();
        i.rentalIncome = query.value("rental_income").toDouble();
        i.penaltyIncome = query.value("penalty_income").toDouble();
        i.totalIncome = query.value("total_income").toDouble();
        result.append(i);
    }
    return result;
}

QVector<PenaltyReportInfo> ReportRepository::getPenaltyReport(const QDate& dateFrom, const QDate& dateTo)
{
    QVector<PenaltyReportInfo> result;
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(
        "SELECT p.penalty_type, p.penalty_description, COUNT(rp.id_penalty) AS penalty_count, SUM(p.amount) AS total_penalty_amount "
        "FROM return_penalties rp "
        "JOIN penalties p ON rp.id_penalty = p.id_penalty "
        "JOIN book_returns br ON rp.id_return = br.id_return "
        "WHERE br.actual_return_date BETWEEN :date_from AND :date_to "
        "GROUP BY p.penalty_type, p.penalty_description ORDER BY total_penalty_amount DESC"
    );
    query.bindValue(":date_from", dateFrom);
    query.bindValue(":date_to", dateTo);
    if (!query.exec()) return result;
    while (query.next()) {
        PenaltyReportInfo i;
        i.penaltyType = query.value("penalty_type").toString();
        i.penaltyDescription = query.value("penalty_description").toString();
        i.penaltyCount = query.value("penalty_count").toInt();
        i.totalPenaltyAmount = query.value("total_penalty_amount").toDouble();
        result.append(i);
    }
    return result;
}

QVector<DiscountReportInfo> ReportRepository::getDiscountReport(const QDate& dateFrom, const QDate& dateTo)
{
    QVector<DiscountReportInfo> result;
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(
        "SELECT c.category_name, c.discount_percent, COUNT(rc.id_category) AS usage_count, "
        "SUM((GREATEST((br.actual_return_date - bl.issue_date), 1) * t.cost_per_day + t.min_cost) * c.discount_percent / 100) AS total_discount_amount "
        "FROM return_categories rc "
        "JOIN categories c ON rc.id_category = c.id_category "
        "JOIN book_returns br ON rc.id_return = br.id_return "
        "JOIN book_loans bl ON br.id_loan = bl.id_loan "
        "JOIN book_copies bc ON bl.id_copy = bc.id_copy "
        "JOIN books b ON bc.id_book = b.id_book "
        "JOIN tariffs t ON b.id_tariff = t.id_tariff "
        "WHERE br.actual_return_date BETWEEN :date_from AND :date_to "
        "GROUP BY c.category_name, c.discount_percent ORDER BY total_discount_amount DESC"
    );
    query.bindValue(":date_from", dateFrom);
    query.bindValue(":date_to", dateTo);
    if (!query.exec()) return result;
    while (query.next()) {
        DiscountReportInfo i;
        i.categoryName = query.value("category_name").toString();
        i.discountPercent = query.value("discount_percent").toDouble();
        i.usageCount = query.value("usage_count").toInt();
        i.totalDiscountAmount = query.value("total_discount_amount").toDouble();
        result.append(i);
    }
    return result;
}
