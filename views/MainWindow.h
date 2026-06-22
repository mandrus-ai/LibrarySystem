#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include <QTableWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QDateEdit>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QPushButton>
#include <QLabel>

#include "../models/User.h"
#include "../controllers/UserController.h"
#include "../controllers/ReaderController.h"
#include "../controllers/BookController.h"
#include "../controllers/LoanReturnController.h"
#include "../controllers/ReportController.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(const User& currentUser, QWidget* parent = nullptr);

private slots:
    void openProfileDialog();
    void logout();

    void loadUsers();
    void updateSelectedUserRole();
    void deleteSelectedUser();

    void loadReaders();
    void searchReaders();
    void addReader();
    void editReader();
    void deleteReader();

    void loadBooks();
    void loadCopiesForSelectedBook();
    void addBook();
    void deleteBook();
    void addCopy();
    void editCopy();
    void deleteCopy();

    void loadTariffs();
    void addTariff();
    void editTariff();
    void deleteTariff();
    void assignSelectedTariffToSelectedBook();

    void loadLoanData();
    void searchAvailableCopies();
    void searchActiveLoans();
    void createLoan();
    void createReturn();

    void loadReturnsHistory();
    void addPenaltyToSelectedReturn();
    void addDiscountToSelectedReturn();
    void loadCategoriesForSelectedReturn();

    void loadFinancialSummary();
    void loadBookIncomeTop();
    void loadPenaltyReport();
    void loadDiscountReport();

private:
    void setupWindow();
    void setupTabsByRole();
    QWidget* createUsersTab();
    QWidget* createReadersTab();
    QWidget* createBooksTab();
    QWidget* createTariffsTab();
    QWidget* createLoansTab();
    QWidget* createReturnsHistoryTab();
    QWidget* createReportsTab();

    void setTableHeaders(QTableWidget* table, const QStringList& headers);
    int selectedId(QTableWidget* table, int column = 0) const;
    QString selectedText(QTableWidget* table, int column) const;
    QString hashPassword(const QString& password) const;
    bool isStrongPassword(const QString& password) const;
    void showError(const QString& text);
    void showInfo(const QString& text);

private:
    User m_currentUser;
    QTabWidget* m_tabWidget;

    UserController m_userController;
    ReaderController m_readerController;
    BookController m_bookController;
    LoanReturnController m_loanReturnController;
    ReportController m_reportController;

    QTableWidget* m_usersTable = nullptr;
    QComboBox* m_rolesCombo = nullptr;

    QTableWidget* m_readersTable = nullptr;
    QLineEdit* m_readerSearchEdit = nullptr;

    QTableWidget* m_booksTable = nullptr;
    QTableWidget* m_copiesTable = nullptr;

    QTableWidget* m_tariffsTable = nullptr;
    QTableWidget* m_tariffBooksTable = nullptr;

    QTableWidget* m_availableCopiesTable = nullptr;
    QLineEdit* m_copySearchEdit = nullptr;
    QTableWidget* m_loanReadersTable = nullptr;
    QLineEdit* m_loanReaderSearchEdit = nullptr;
    QLineEdit* m_activeLoanSearchEdit = nullptr;
    QDateEdit* m_issueDateEdit = nullptr;
    QDateEdit* m_plannedReturnDateEdit = nullptr;
    QDoubleSpinBox* m_depositSpin = nullptr;
    QTableWidget* m_activeLoansTable = nullptr;
    QDateEdit* m_actualReturnDateEdit = nullptr;

    QTableWidget* m_returnsTable = nullptr;
    QLineEdit* m_returnSearchEdit = nullptr;
    QComboBox* m_penaltiesCombo = nullptr;
    QComboBox* m_categoriesCombo = nullptr;

    QDateEdit* m_reportFromDate = nullptr;
    QDateEdit* m_reportToDate = nullptr;
    QSpinBox* m_topLimitSpin = nullptr;
    QTableWidget* m_reportTable = nullptr;
};

#endif // MAINWINDOW_H
