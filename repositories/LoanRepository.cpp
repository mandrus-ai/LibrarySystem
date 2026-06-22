#include "LoanRepository.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>

#include "../database/DatabaseManager.h"

static void setLoanError(QString* target, const QSqlQuery& query)
{
    if (target) {
        *target = query.lastError().text();
    }
}

LoanRepository::LoanRepository()
{
}

QVector<ActiveLoanInfo> LoanRepository::getActiveLoans(const QString& searchText)
{
    QVector<ActiveLoanInfo> loans;
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(
        "SELECT bl.id_loan, r.id_reader, r.last_name, r.first_name, r.phone, "
        "b.title, b.author, bc.inventory_number, bl.issue_date, bl.planned_return_date, bl.deposit_paid "
        "FROM book_loans bl "
        "JOIN readers r ON bl.id_reader = r.id_reader "
        "JOIN book_copies bc ON bl.id_copy = bc.id_copy "
        "JOIN books b ON bc.id_book = b.id_book "
        "LEFT JOIN book_returns br ON bl.id_loan = br.id_loan "
        "WHERE br.id_return IS NULL "
        "AND (:search_text = '' OR r.last_name ILIKE :like_text OR r.first_name ILIKE :like_text OR r.phone ILIKE :like_text OR b.title ILIKE :like_text OR bc.inventory_number ILIKE :like_text) "
        "ORDER BY bl.issue_date DESC, r.last_name, r.first_name"
    );
    QString trimmed = searchText.trimmed();
    query.bindValue(":search_text", trimmed);
    query.bindValue(":like_text", "%" + trimmed + "%");

    if (!query.exec()) {
        qDebug() << "getActiveLoans error:" << query.lastError().text();
        return loans;
    }

    while (query.next()) {
        ActiveLoanInfo l;
        l.idLoan = query.value("id_loan").toInt();
        l.idReader = query.value("id_reader").toInt();
        l.lastName = query.value("last_name").toString();
        l.firstName = query.value("first_name").toString();
        l.phone = query.value("phone").toString();
        l.title = query.value("title").toString();
        l.author = query.value("author").toString();
        l.inventoryNumber = query.value("inventory_number").toString();
        l.issueDate = query.value("issue_date").toDate();
        l.plannedReturnDate = query.value("planned_return_date").toDate();
        l.depositPaid = query.value("deposit_paid").toDouble();
        loans.append(l);
    }
    return loans;
}

bool LoanRepository::createLoan(int idCopy, int idReader, const QDate& issueDate, const QDate& plannedReturnDate, double depositPaid, QString* error)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(
        "INSERT INTO book_loans (id_copy, id_reader, issue_date, planned_return_date, deposit_paid) "
        "VALUES (:id_copy, :id_reader, :issue_date, :planned_return_date, :deposit_paid)"
    );
    query.bindValue(":id_copy", idCopy);
    query.bindValue(":id_reader", idReader);
    query.bindValue(":issue_date", issueDate);
    query.bindValue(":planned_return_date", plannedReturnDate);
    query.bindValue(":deposit_paid", depositPaid);

    if (!query.exec()) {
        setLoanError(error, query);
        return false;
    }
    return true;
}
