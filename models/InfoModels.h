#ifndef INFOMODELS_H
#define INFOMODELS_H

#include <QString>
#include <QDate>

class AvailableCopyInfo
{
public:
    int idCopy = 0;
    QString inventoryNumber;
    QString title;
    QString author;
    QString genre;
    double depositAmount = 0.0;
    double minCost = 0.0;
    double costPerDay = 0.0;
};

class ActiveLoanInfo
{
public:
    int idLoan = 0;
    int idReader = 0;
    QString lastName;
    QString firstName;
    QString phone;
    QString title;
    QString author;
    QString inventoryNumber;
    QDate issueDate;
    QDate plannedReturnDate;
    double depositPaid = 0.0;
};

class ReturnInfo
{
public:
    int idReturn = 0;
    int idLoan = 0;
    QString lastName;
    QString firstName;
    QString phone;
    QString title;
    QString author;
    QString inventoryNumber;
    QDate issueDate;
    QDate plannedReturnDate;
    QDate actualReturnDate;
    int rentalDays = 0;
    double costPerDay = 0.0;
    double minCost = 0.0;
    double rentalCostBeforeDiscount = 0.0;
    double discountPercent = 0.0;
    double discountAmount = 0.0;
    double penaltyAmount = 0.0;
    double totalCost = 0.0;
};

class Penalty
{
public:
    int idPenalty = 0;
    QString penaltyType;
    double amount = 0.0;
    QString description;
};

class Category
{
public:
    int idCategory = 0;
    QString categoryName;
    double discountPercent = 0.0;
};

class FinancialSummary
{
public:
    int returnsCount = 0;
    int totalRentalDays = 0;
    double rentalIncomeBeforeDiscount = 0.0;
    double discountLoss = 0.0;
    double rentalIncomeAfterDiscount = 0.0;
    double penaltyIncome = 0.0;
    double totalIncome = 0.0;
};

class BookIncomeInfo
{
public:
    int idBook = 0;
    QString title;
    QString author;
    int returnsCount = 0;
    int totalRentalDays = 0;
    double rentalIncome = 0.0;
    double penaltyIncome = 0.0;
    double totalIncome = 0.0;
};

class PenaltyReportInfo
{
public:
    QString penaltyType;
    QString penaltyDescription;
    int penaltyCount = 0;
    double totalPenaltyAmount = 0.0;
};

class DiscountReportInfo
{
public:
    QString categoryName;
    double discountPercent = 0.0;
    int usageCount = 0;
    double totalDiscountAmount = 0.0;
};

#endif // INFOMODELS_H
