#include "ReturnRepository.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>

#include "../database/DatabaseManager.h"

static void setReturnError(QString* target, const QSqlQuery& query)
{
    if (target) {
        *target = query.lastError().text();
    }
}

ReturnRepository::ReturnRepository()
{
}

bool ReturnRepository::createReturn(int idLoan, const QDate& actualReturnDate, QString* error)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare("INSERT INTO book_returns (id_loan, actual_return_date) VALUES (:id_loan, :actual_return_date)");
    query.bindValue(":id_loan", idLoan);
    query.bindValue(":actual_return_date", actualReturnDate);
    if (!query.exec()) {
        setReturnError(error, query);
        return false;
    }
    return true;
}

QVector<ReturnInfo> ReturnRepository::getReturns(const QString& searchText)
{
    QVector<ReturnInfo> returns;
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
        ") "
        "SELECT br.id_return, bl.id_loan, r.last_name, r.first_name, r.phone, b.title, b.author, "
        "bc.inventory_number, bl.issue_date, bl.planned_return_date, br.actual_return_date, "
        "GREATEST((br.actual_return_date - bl.issue_date), 1) AS rental_days, "
        "t.cost_per_day, t.min_cost, "
        "(GREATEST((br.actual_return_date - bl.issue_date), 1) * t.cost_per_day + t.min_cost) AS rental_cost_before_discount, "
        "COALESCE(rds.discount_percent, 0) AS discount_percent, "
        "((GREATEST((br.actual_return_date - bl.issue_date), 1) * t.cost_per_day + t.min_cost) * COALESCE(rds.discount_percent, 0) / 100) AS discount_amount, "
        "COALESCE(rps.penalty_amount, 0) AS penalty_amount, "
        "((GREATEST((br.actual_return_date - bl.issue_date), 1) * t.cost_per_day + t.min_cost) * (1 - COALESCE(rds.discount_percent, 0) / 100) + COALESCE(rps.penalty_amount, 0)) AS total_cost "
        "FROM book_returns br "
        "JOIN book_loans bl ON br.id_loan = bl.id_loan "
        "JOIN readers r ON bl.id_reader = r.id_reader "
        "JOIN book_copies bc ON bl.id_copy = bc.id_copy "
        "JOIN books b ON bc.id_book = b.id_book "
        "JOIN tariffs t ON b.id_tariff = t.id_tariff "
        "LEFT JOIN return_discount_sums rds ON br.id_return = rds.id_return "
        "LEFT JOIN return_penalty_sums rps ON br.id_return = rps.id_return "
        "WHERE (:search_text = '' OR r.last_name ILIKE :like_text OR r.first_name ILIKE :like_text OR r.phone ILIKE :like_text OR b.title ILIKE :like_text OR bc.inventory_number ILIKE :like_text) "
        "ORDER BY br.actual_return_date DESC, br.id_return DESC"
    );
    QString trimmed = searchText.trimmed();
    query.bindValue(":search_text", trimmed);
    query.bindValue(":like_text", "%" + trimmed + "%");
    if (!query.exec()) {
        qDebug() << "getReturns error:" << query.lastError().text();
        return returns;
    }
    while (query.next()) {
        ReturnInfo r;
        r.idReturn = query.value("id_return").toInt();
        r.idLoan = query.value("id_loan").toInt();
        r.lastName = query.value("last_name").toString();
        r.firstName = query.value("first_name").toString();
        r.phone = query.value("phone").toString();
        r.title = query.value("title").toString();
        r.author = query.value("author").toString();
        r.inventoryNumber = query.value("inventory_number").toString();
        r.issueDate = query.value("issue_date").toDate();
        r.plannedReturnDate = query.value("planned_return_date").toDate();
        r.actualReturnDate = query.value("actual_return_date").toDate();
        r.rentalDays = query.value("rental_days").toInt();
        r.costPerDay = query.value("cost_per_day").toDouble();
        r.minCost = query.value("min_cost").toDouble();
        r.rentalCostBeforeDiscount = query.value("rental_cost_before_discount").toDouble();
        r.discountPercent = query.value("discount_percent").toDouble();
        r.discountAmount = query.value("discount_amount").toDouble();
        r.penaltyAmount = query.value("penalty_amount").toDouble();
        r.totalCost = query.value("total_cost").toDouble();
        returns.append(r);
    }
    return returns;
}

QVector<Penalty> ReturnRepository::getPenalties()
{
    QVector<Penalty> penalties;
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare("SELECT id_penalty, penalty_type, amount, penalty_description FROM penalties ORDER BY penalty_type");
    if (!query.exec()) return penalties;
    while (query.next()) {
        Penalty p;
        p.idPenalty = query.value("id_penalty").toInt();
        p.penaltyType = query.value("penalty_type").toString();
        p.amount = query.value("amount").toDouble();
        p.description = query.value("penalty_description").toString();
        penalties.append(p);
    }
    return penalties;
}

bool ReturnRepository::addPenaltyToReturn(int idReturn, int idPenalty, QString* error)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare("INSERT INTO return_penalties (id_return, id_penalty) VALUES (:id_return, :id_penalty)");
    query.bindValue(":id_return", idReturn);
    query.bindValue(":id_penalty", idPenalty);
    if (!query.exec()) {
        setReturnError(error, query);
        return false;
    }
    return true;
}

QVector<Category> ReturnRepository::getAvailableCategoriesForReturn(int idReturn)
{
    QVector<Category> categories;
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(
        "SELECT c.id_category, c.category_name, c.discount_percent "
        "FROM book_returns br "
        "JOIN book_loans bl ON br.id_loan = bl.id_loan "
        "JOIN reader_categories rc ON bl.id_reader = rc.id_reader "
        "JOIN categories c ON rc.id_category = c.id_category "
        "WHERE br.id_return = :id_return "
        "ORDER BY c.category_name"
    );
    query.bindValue(":id_return", idReturn);
    if (!query.exec()) return categories;
    while (query.next()) {
        Category c;
        c.idCategory = query.value("id_category").toInt();
        c.categoryName = query.value("category_name").toString();
        c.discountPercent = query.value("discount_percent").toDouble();
        categories.append(c);
    }
    return categories;
}

bool ReturnRepository::addCategoryToReturn(int idReturn, int idCategory, QString* error)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare("INSERT INTO return_categories (id_return, id_category) VALUES (:id_return, :id_category)");
    query.bindValue(":id_return", idReturn);
    query.bindValue(":id_category", idCategory);
    if (!query.exec()) {
        setReturnError(error, query);
        return false;
    }
    return true;
}
