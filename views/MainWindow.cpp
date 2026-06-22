#include "MainWindow.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QDialog>
#include <QDialogButtonBox>
#include <QMessageBox>
#include <QInputDialog>
#include <QHeaderView>
#include <QMenuBar>
#include <QApplication>
#include <QCryptographicHash>
#include <QRegularExpression>

MainWindow::MainWindow(const User& currentUser, QWidget* parent)
    : QMainWindow(parent), m_currentUser(currentUser)
{
    setupWindow();
    setupTabsByRole();
}

void MainWindow::setupWindow()
{
    setWindowTitle("Library System — " + m_currentUser.login + " (" + m_currentUser.roleName + ")");
    resize(1250, 760);

    QMenu* accountMenu = menuBar()->addMenu("Аккаунт");
    QAction* profileAction = accountMenu->addAction("Изменить регистрационные данные");
    QAction* logoutAction = accountMenu->addAction("Выйти из учетной записи");
    connect(profileAction, &QAction::triggered, this, &MainWindow::openProfileDialog);
    connect(logoutAction, &QAction::triggered, this, &MainWindow::logout);

    m_tabWidget = new QTabWidget(this);
    setCentralWidget(m_tabWidget);
}

void MainWindow::setupTabsByRole()
{
    const QString role = m_currentUser.roleName;
    if (role == "admin") {
        m_tabWidget->addTab(createUsersTab(), "Пользователи");
        m_tabWidget->addTab(createReadersTab(), "Читатели");
        m_tabWidget->addTab(createBooksTab(), "Книги");
        m_tabWidget->addTab(createTariffsTab(), "Тарифы");
        m_tabWidget->addTab(createLoansTab(), "Выдачи");
        m_tabWidget->addTab(createReturnsHistoryTab(), "Возвраты");
        m_tabWidget->addTab(createReportsTab(), "Отчеты");
    } else if (role == "librarian") {
        m_tabWidget->addTab(createReadersTab(), "Читатели");
        m_tabWidget->addTab(createBooksTab(), "Книги");
        m_tabWidget->addTab(createLoansTab(), "Выдачи");
        m_tabWidget->addTab(createReturnsHistoryTab(), "Возвраты");
    } else if (role == "accountant") {
        m_tabWidget->addTab(createReturnsHistoryTab(), "История возвратов");
        m_tabWidget->addTab(createTariffsTab(), "Тарифы");
        m_tabWidget->addTab(createReportsTab(), "Отчеты");
    }
}

void MainWindow::setTableHeaders(QTableWidget* table, const QStringList& headers)
{
    table->setColumnCount(headers.size());
    table->setHorizontalHeaderLabels(headers);
    for (int i = 0; i < headers.size(); ++i) {
        table->showColumn(i);
    }
    table->horizontalHeader()->setStretchLastSection(true);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
}

int MainWindow::selectedId(QTableWidget* table, int column) const
{
    if (!table || table->currentRow() < 0) return 0;
    QTableWidgetItem* item = table->item(table->currentRow(), column);
    return item ? item->text().toInt() : 0;
}

QString MainWindow::selectedText(QTableWidget* table, int column) const
{
    if (!table || table->currentRow() < 0) return QString();
    QTableWidgetItem* item = table->item(table->currentRow(), column);
    return item ? item->text() : QString();
}

QString MainWindow::hashPassword(const QString& password) const
{
    return QString(QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256).toHex());
}

bool MainWindow::isStrongPassword(const QString& password) const
{
    QRegularExpression re("^(?=.*[A-ZА-Я])(?=.*\\d)(?=.*[!@#$%^&*()_+\\-=\\[\\]{};':\"\\\\|,.<>\\/?]).{8,}$");
    return re.match(password).hasMatch();
}

void MainWindow::showError(const QString& text){ QMessageBox::critical(this, "Ошибка", text); }
void MainWindow::showInfo(const QString& text){ QMessageBox::information(this, "Информация", text); }

void MainWindow::logout()
{
    QApplication::exit(100);
}

void MainWindow::openProfileDialog()
{
    QDialog d(this);
    d.setWindowTitle("Изменение регистрационных данных");
    QFormLayout form(&d);

    QLineEdit login(m_currentUser.login);
    QLineEdit password;
    QLineEdit repeatPassword;
    password.setEchoMode(QLineEdit::Password);
    repeatPassword.setEchoMode(QLineEdit::Password);

    form.addRow("Новый логин:", &login);
    form.addRow("Новый пароль:", &password);
    form.addRow("Повтор пароля:", &repeatPassword);

    QLabel hint("Пароль: минимум 8 символов, цифра, заглавная буква и спецсимвол.");
    hint.setWordWrap(true);
    form.addRow(&hint);

    QDialogButtonBox buttons(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    form.addRow(&buttons);
    connect(&buttons, &QDialogButtonBox::accepted, &d, &QDialog::accept);
    connect(&buttons, &QDialogButtonBox::rejected, &d, &QDialog::reject);

    if (d.exec() != QDialog::Accepted) return;
    if (login.text().trimmed().isEmpty()) return showError("Логин не может быть пустым.");
    if (password.text() != repeatPassword.text()) return showError("Пароли не совпадают.");
    if (!isStrongPassword(password.text())) return showError("Пароль не соответствует требованиям сложности.");

    QString error;
    if (!m_userController.updateUser(m_currentUser.idUser, login.text().trimmed(), hashPassword(password.text()), &error)) {
        return showError(error);
    }
    m_currentUser.login = login.text().trimmed();
    setWindowTitle("Library System — " + m_currentUser.login + " (" + m_currentUser.roleName + ")");
    showInfo("Регистрационные данные изменены.");
}

QWidget* MainWindow::createUsersTab()
{
    QWidget* tab = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(tab);
    m_usersTable = new QTableWidget(tab);
    setTableHeaders(m_usersTable, {"ID", "Логин", "ID роли", "Роль"});
    m_usersTable->hideColumn(0);
    m_usersTable->hideColumn(2);

    m_rolesCombo = new QComboBox(tab);
    QPushButton* refresh = new QPushButton("Обновить список", tab);
    QPushButton* updateRole = new QPushButton("Изменить роль", tab);
    QPushButton* del = new QPushButton("Удалить пользователя", tab);

    QHBoxLayout* controls = new QHBoxLayout();
    controls->addWidget(new QLabel("Новая роль:"));
    controls->addWidget(m_rolesCombo);
    controls->addWidget(refresh);
    controls->addWidget(updateRole);
    controls->addWidget(del);

    layout->addLayout(controls);
    layout->addWidget(m_usersTable);

    connect(refresh, &QPushButton::clicked, this, &MainWindow::loadUsers);
    connect(updateRole, &QPushButton::clicked, this, &MainWindow::updateSelectedUserRole);
    connect(del, &QPushButton::clicked, this, &MainWindow::deleteSelectedUser);
    loadUsers();
    return tab;
}

void MainWindow::loadUsers()
{
    if (!m_usersTable) return;
    QVector<User> users = m_userController.loadUsers();
    m_usersTable->setRowCount(users.size());
    for (int i = 0; i < users.size(); ++i) {
        m_usersTable->setItem(i, 0, new QTableWidgetItem(QString::number(users[i].idUser)));
        m_usersTable->setItem(i, 1, new QTableWidgetItem(users[i].login));
        m_usersTable->setItem(i, 2, new QTableWidgetItem(QString::number(users[i].idRole)));
        m_usersTable->setItem(i, 3, new QTableWidgetItem(users[i].roleName));
    }
    if (m_rolesCombo && m_rolesCombo->count() == 0) {
        for (const Role& role : m_userController.loadRoles()) {
            m_rolesCombo->addItem(role.roleName, role.idRole);
        }
    }
}

void MainWindow::updateSelectedUserRole()
{
    int idUser = selectedId(m_usersTable, 0);
    QString login = selectedText(m_usersTable, 1);
    QString currentRole = selectedText(m_usersTable, 3);
    if (!idUser) return showError("Выберите пользователя.");
    if (idUser == m_currentUser.idUser) return showError("Нельзя изменить собственную роль.");
    if (login == "admin_user") return showError("Нельзя изменить роль первичного администратора.");
    if (currentRole == "admin") return showError("Нельзя изменять роль другого администратора.");

    int idRole = m_rolesCombo->currentData().toInt();
    QString error;
    if (!m_userController.updateUserRole(idUser, idRole, &error)) return showError(error);
    loadUsers();
}

void MainWindow::deleteSelectedUser()
{
    int idUser = selectedId(m_usersTable, 0);
    QString login = selectedText(m_usersTable, 1);
    QString currentRole = selectedText(m_usersTable, 3);
    if (!idUser) return showError("Выберите пользователя.");
    if (idUser == m_currentUser.idUser) return showError("Нельзя удалить текущего пользователя.");
    if (login == "admin_user") return showError("Нельзя удалить первичного администратора.");
    if (currentRole == "admin") return showError("Нельзя удалить администратора.");
    if (QMessageBox::question(this, "Удаление", "Удалить пользователя?") != QMessageBox::Yes) return;
    QString error;
    if (!m_userController.deleteUser(idUser, &error)) return showError(error);
    loadUsers();
}

static void fillReadersTable(QTableWidget* table, const QVector<Reader>& readers)
{
    table->setRowCount(readers.size());
    for (int i = 0; i < readers.size(); ++i) {
        table->setItem(i, 0, new QTableWidgetItem(QString::number(readers[i].idReader)));
        table->setItem(i, 1, new QTableWidgetItem(readers[i].lastName));
        table->setItem(i, 2, new QTableWidgetItem(readers[i].firstName));
        table->setItem(i, 3, new QTableWidgetItem(readers[i].middleName));
        table->setItem(i, 4, new QTableWidgetItem(readers[i].address));
        table->setItem(i, 5, new QTableWidgetItem(readers[i].phone));
    }
    table->hideColumn(0);
}

QWidget* MainWindow::createReadersTab()
{
    QWidget* tab = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(tab);
    m_readerSearchEdit = new QLineEdit(tab);
    m_readerSearchEdit->setPlaceholderText("Фамилия, имя или телефон");
    QPushButton* search = new QPushButton("Найти", tab);
    QPushButton* refresh = new QPushButton("Обновить список", tab);
    QPushButton* add = new QPushButton("Добавить", tab);
    QPushButton* edit = new QPushButton("Изменить", tab);
    QPushButton* del = new QPushButton("Удалить", tab);
    QHBoxLayout* controls = new QHBoxLayout();
    controls->addWidget(m_readerSearchEdit);
    controls->addWidget(search);
    controls->addWidget(refresh);
    controls->addWidget(add);
    controls->addWidget(edit);
    controls->addWidget(del);

    m_readersTable = new QTableWidget(tab);
    setTableHeaders(m_readersTable, {"ID", "Фамилия", "Имя", "Отчество", "Адрес", "Телефон"});
    m_readersTable->hideColumn(0);
    layout->addLayout(controls);
    layout->addWidget(m_readersTable);

    connect(search, &QPushButton::clicked, this, &MainWindow::searchReaders);
    connect(m_readerSearchEdit, &QLineEdit::returnPressed, this, &MainWindow::searchReaders);
    connect(refresh, &QPushButton::clicked, this, &MainWindow::loadReaders);
    connect(add, &QPushButton::clicked, this, &MainWindow::addReader);
    connect(edit, &QPushButton::clicked, this, &MainWindow::editReader);
    connect(del, &QPushButton::clicked, this, &MainWindow::deleteReader);
    loadReaders();
    return tab;
}

void MainWindow::loadReaders(){ fillReadersTable(m_readersTable, m_readerController.loadReaders()); }
void MainWindow::searchReaders(){ fillReadersTable(m_readersTable, m_readerController.searchReaders(m_readerSearchEdit->text())); }

static bool readerDialog(QWidget* parent, Reader& r, const QString& title)
{
    QDialog d(parent);
    d.setWindowTitle(title);
    QFormLayout form(&d);
    QLineEdit last(r.lastName), first(r.firstName), middle(r.middleName), address(r.address), phone(r.phone);
    form.addRow("Фамилия:", &last);
    form.addRow("Имя:", &first);
    form.addRow("Отчество:", &middle);
    form.addRow("Адрес:", &address);
    form.addRow("Телефон:", &phone);
    QDialogButtonBox buttons(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    form.addRow(&buttons);
    QObject::connect(&buttons, &QDialogButtonBox::accepted, &d, &QDialog::accept);
    QObject::connect(&buttons, &QDialogButtonBox::rejected, &d, &QDialog::reject);
    if (d.exec() != QDialog::Accepted) return false;
    r.lastName = last.text();
    r.firstName = first.text();
    r.middleName = middle.text();
    r.address = address.text();
    r.phone = phone.text();
    return true;
}

void MainWindow::addReader()
{
    Reader r;
    if (!readerDialog(this, r, "Добавление читателя")) return;
    QString error;
    if (!m_readerController.addReader(r, &error)) return showError(error);
    loadReaders();
}

void MainWindow::editReader()
{
    int row = m_readersTable->currentRow();
    if (row < 0) return showError("Выберите читателя.");
    Reader r;
    r.idReader = m_readersTable->item(row,0)->text().toInt();
    r.lastName = m_readersTable->item(row,1)->text();
    r.firstName = m_readersTable->item(row,2)->text();
    r.middleName = m_readersTable->item(row,3)->text();
    r.address = m_readersTable->item(row,4)->text();
    r.phone = m_readersTable->item(row,5)->text();
    if (!readerDialog(this, r, "Изменение читателя")) return;
    QString error;
    if (!m_readerController.updateReader(r, &error)) return showError(error);
    loadReaders();
}

void MainWindow::deleteReader()
{
    int id = selectedId(m_readersTable);
    if (!id) return showError("Выберите читателя.");
    if (QMessageBox::question(this, "Удаление", "Удалить читателя?") != QMessageBox::Yes) return;
    QString error;
    if (!m_readerController.deleteReader(id, &error)) return showError(error);
    loadReaders();
}

QWidget* MainWindow::createBooksTab()
{
    QWidget* tab = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(tab);
    QHBoxLayout* buttons = new QHBoxLayout();
    QPushButton* refresh = new QPushButton("Обновить список", tab);
    QPushButton* addBookBtn = new QPushButton("Добавить книгу", tab);
    QPushButton* delBookBtn = new QPushButton("Удалить книгу", tab);
    QPushButton* addCopyBtn = new QPushButton("Добавить экземпляр", tab);
    QPushButton* editCopyBtn = new QPushButton("Изменить экземпляр", tab);
    QPushButton* delCopyBtn = new QPushButton("Удалить экземпляр", tab);
    buttons->addWidget(refresh);
    buttons->addWidget(addBookBtn);
    buttons->addWidget(delBookBtn);
    buttons->addWidget(addCopyBtn);
    buttons->addWidget(editCopyBtn);
    buttons->addWidget(delCopyBtn);

    m_booksTable = new QTableWidget(tab);
    setTableHeaders(m_booksTable, {"ID", "ID тарифа", "Название", "Автор", "Жанр", "Тариф", "Мин. стоимость", "Цена/день"});
    m_booksTable->hideColumn(0);
    m_booksTable->hideColumn(1);
    m_copiesTable = new QTableWidget(tab);
    setTableHeaders(m_copiesTable, {"ID", "ID книги", "Инв. номер", "Статус", "Состояние"});
    m_copiesTable->hideColumn(0);
    m_copiesTable->hideColumn(1);
    layout->addLayout(buttons);
    layout->addWidget(new QLabel("Книги:"));
    layout->addWidget(m_booksTable);
    layout->addWidget(new QLabel("Экземпляры выбранной книги:"));
    layout->addWidget(m_copiesTable);

    connect(refresh, &QPushButton::clicked, this, &MainWindow::loadBooks);
    connect(addBookBtn, &QPushButton::clicked, this, &MainWindow::addBook);
    connect(delBookBtn, &QPushButton::clicked, this, &MainWindow::deleteBook);
    connect(addCopyBtn, &QPushButton::clicked, this, &MainWindow::addCopy);
    connect(editCopyBtn, &QPushButton::clicked, this, &MainWindow::editCopy);
    connect(delCopyBtn, &QPushButton::clicked, this, &MainWindow::deleteCopy);
    connect(m_booksTable, &QTableWidget::itemSelectionChanged, this, &MainWindow::loadCopiesForSelectedBook);
    loadBooks();
    return tab;
}

void MainWindow::loadBooks()
{
    QVector<Book> books = m_bookController.loadBooks();
    if (m_booksTable) {
        m_booksTable->setRowCount(books.size());
        for (int i = 0; i < books.size(); ++i) {
            m_booksTable->setItem(i,0,new QTableWidgetItem(QString::number(books[i].idBook)));
            m_booksTable->setItem(i,1,new QTableWidgetItem(QString::number(books[i].idTariff)));
            m_booksTable->setItem(i,2,new QTableWidgetItem(books[i].title));
            m_booksTable->setItem(i,3,new QTableWidgetItem(books[i].author));
            m_booksTable->setItem(i,4,new QTableWidgetItem(books[i].genre));
            m_booksTable->setItem(i,5,new QTableWidgetItem(books[i].tariffName));
            m_booksTable->setItem(i,6,new QTableWidgetItem(QString::number(books[i].minCost, 'f', 2)));
            m_booksTable->setItem(i,7,new QTableWidgetItem(QString::number(books[i].costPerDay, 'f', 2)));
        }
        if (!books.isEmpty()) m_booksTable->selectRow(0);
        loadCopiesForSelectedBook();
    }
    if (m_tariffBooksTable) {
        m_tariffBooksTable->setRowCount(books.size());
        for (int i = 0; i < books.size(); ++i) {
            m_tariffBooksTable->setItem(i,0,new QTableWidgetItem(QString::number(books[i].idBook)));
            m_tariffBooksTable->setItem(i,1,new QTableWidgetItem(books[i].title));
            m_tariffBooksTable->setItem(i,2,new QTableWidgetItem(books[i].author));
            m_tariffBooksTable->setItem(i,3,new QTableWidgetItem(books[i].tariffName));
        }
        m_tariffBooksTable->hideColumn(0);
    }
}

void MainWindow::loadCopiesForSelectedBook()
{
    if (!m_copiesTable) return;
    int idBook = selectedId(m_booksTable);
    if (!idBook) { m_copiesTable->setRowCount(0); return; }
    QVector<BookCopy> copies = m_bookController.loadCopiesByBook(idBook);
    m_copiesTable->setRowCount(copies.size());
    for (int i = 0; i < copies.size(); ++i) {
        m_copiesTable->setItem(i,0,new QTableWidgetItem(QString::number(copies[i].idCopy)));
        m_copiesTable->setItem(i,1,new QTableWidgetItem(QString::number(copies[i].idBook)));
        m_copiesTable->setItem(i,2,new QTableWidgetItem(copies[i].inventoryNumber));
        m_copiesTable->setItem(i,3,new QTableWidgetItem(copies[i].copyStatus));
        m_copiesTable->setItem(i,4,new QTableWidgetItem(copies[i].copyCondition));
    }
}

void MainWindow::addBook()
{
    QDialog d(this);
    d.setWindowTitle("Добавление книги");
    QFormLayout form(&d);
    QLineEdit title, author, genre;
    QComboBox tariff;
    for (const Tariff& t : m_bookController.loadTariffs()) {
        tariff.addItem(t.tariffName + " / " + t.valueCategory, t.idTariff);
    }
    form.addRow("Название:", &title);
    form.addRow("Автор:", &author);
    form.addRow("Жанр:", &genre);
    form.addRow("Тариф:", &tariff);
    QDialogButtonBox buttons(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    form.addRow(&buttons);
    connect(&buttons,&QDialogButtonBox::accepted,&d,&QDialog::accept);
    connect(&buttons,&QDialogButtonBox::rejected,&d,&QDialog::reject);
    if (d.exec()!=QDialog::Accepted) return;
    Book b;
    b.idTariff=tariff.currentData().toInt();
    b.title=title.text();
    b.author=author.text();
    b.genre=genre.text();
    QString error;
    if (!m_bookController.addBook(b,&error)) return showError(error);
    loadBooks();
}

void MainWindow::deleteBook()
{
    int id = selectedId(m_booksTable);
    if(!id) return showError("Выберите книгу.");
    if(QMessageBox::question(this,"Удаление","Удалить книгу?")!=QMessageBox::Yes) return;
    QString error;
    if(!m_bookController.deleteBook(id,&error)) return showError(error);
    loadBooks();
}

void MainWindow::addCopy()
{
    int idBook = selectedId(m_booksTable);
    if(!idBook) return showError("Выберите книгу.");
    QDialog d(this);
    d.setWindowTitle("Добавление экземпляра");
    QFormLayout form(&d);
    QLineEdit inv;
    QComboBox cond;
    cond.addItems({"отличное","хорошее","удовлетворительное","повреждено"});
    form.addRow("Инвентарный номер:", &inv);
    form.addRow("Состояние:", &cond);
    QDialogButtonBox buttons(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);
    form.addRow(&buttons);
    connect(&buttons,&QDialogButtonBox::accepted,&d,&QDialog::accept);
    connect(&buttons,&QDialogButtonBox::rejected,&d,&QDialog::reject);
    if(d.exec()!=QDialog::Accepted) return;
    BookCopy c;
    c.idBook=idBook;
    c.inventoryNumber=inv.text();
    c.copyCondition=cond.currentText();
    QString error;
    if(!m_bookController.addCopy(c,&error)) return showError(error);
    loadCopiesForSelectedBook();
    loadLoanData();
}

void MainWindow::editCopy()
{
    int row = m_copiesTable->currentRow();
    if(row<0) return showError("Выберите экземпляр.");
    BookCopy c;
    c.idCopy=m_copiesTable->item(row,0)->text().toInt();
    c.idBook=m_copiesTable->item(row,1)->text().toInt();
    c.inventoryNumber=m_copiesTable->item(row,2)->text();
    c.copyStatus=m_copiesTable->item(row,3)->text();
    c.copyCondition=m_copiesTable->item(row,4)->text();
    if (c.copyStatus == "выдан") return showError("Нельзя вручную изменять экземпляр со статусом 'выдан'. Сначала оформите возврат.");

    QDialog d(this);
    d.setWindowTitle("Изменение экземпляра");
    QFormLayout form(&d);
    QLineEdit inv(c.inventoryNumber);
    QComboBox status;
    status.addItems({"доступен","списан","утерян"});
    status.setCurrentText(c.copyStatus);
    QComboBox cond;
    cond.addItems({"отличное","хорошее","удовлетворительное","повреждено"});
    cond.setCurrentText(c.copyCondition);
    form.addRow("Инв. номер:",&inv);
    form.addRow("Статус:",&status);
    form.addRow("Состояние:",&cond);
    QDialogButtonBox buttons(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);
    form.addRow(&buttons);
    connect(&buttons,&QDialogButtonBox::accepted,&d,&QDialog::accept);
    connect(&buttons,&QDialogButtonBox::rejected,&d,&QDialog::reject);
    if(d.exec()!=QDialog::Accepted) return;
    c.inventoryNumber=inv.text();
    c.copyStatus=status.currentText();
    c.copyCondition=cond.currentText();
    QString error;
    if(!m_bookController.updateCopy(c,&error)) return showError(error);
    loadCopiesForSelectedBook();
    loadLoanData();
}

void MainWindow::deleteCopy()
{
    int id=selectedId(m_copiesTable);
    if(!id) return showError("Выберите экземпляр.");
    if(QMessageBox::question(this,"Удаление","Удалить экземпляр?")!=QMessageBox::Yes) return;
    QString error;
    if(!m_bookController.deleteCopy(id,&error)) return showError(error);
    loadCopiesForSelectedBook();
    loadLoanData();
}

QWidget* MainWindow::createTariffsTab()
{
    QWidget* tab = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(tab);
    QHBoxLayout* controls = new QHBoxLayout();
    QPushButton* refresh = new QPushButton("Обновить список", tab);
    QPushButton* add = new QPushButton("Добавить тариф", tab);
    QPushButton* edit = new QPushButton("Изменить тариф", tab);
    QPushButton* del = new QPushButton("Удалить тариф", tab);
    QPushButton* assign = new QPushButton("Назначить тариф выбранной книге", tab);
    controls->addWidget(refresh);
    controls->addWidget(add);
    controls->addWidget(edit);
    controls->addWidget(del);
    controls->addWidget(assign);

    m_tariffsTable = new QTableWidget(tab);
    setTableHeaders(m_tariffsTable, {"ID", "Название", "Ценность", "Залог", "Мин. стоимость", "Цена/день"});
    m_tariffsTable->hideColumn(0);
    m_tariffBooksTable = new QTableWidget(tab);
    setTableHeaders(m_tariffBooksTable, {"ID", "Книга", "Автор", "Текущий тариф"});
    m_tariffBooksTable->hideColumn(0);

    layout->addLayout(controls);
    layout->addWidget(new QLabel("Тарифы:"));
    layout->addWidget(m_tariffsTable);
    layout->addWidget(new QLabel("Назначение тарифа книге:"));
    layout->addWidget(m_tariffBooksTable);

    connect(refresh,&QPushButton::clicked,this,&MainWindow::loadTariffs);
    connect(add,&QPushButton::clicked,this,&MainWindow::addTariff);
    connect(edit,&QPushButton::clicked,this,&MainWindow::editTariff);
    connect(del,&QPushButton::clicked,this,&MainWindow::deleteTariff);
    connect(assign,&QPushButton::clicked,this,&MainWindow::assignSelectedTariffToSelectedBook);
    loadTariffs();
    return tab;
}

void MainWindow::loadTariffs()
{
    if (m_tariffsTable) {
        QVector<Tariff> tariffs = m_bookController.loadTariffs();
        m_tariffsTable->setRowCount(tariffs.size());
        for (int i=0;i<tariffs.size();++i) {
            m_tariffsTable->setItem(i,0,new QTableWidgetItem(QString::number(tariffs[i].idTariff)));
            m_tariffsTable->setItem(i,1,new QTableWidgetItem(tariffs[i].tariffName));
            m_tariffsTable->setItem(i,2,new QTableWidgetItem(tariffs[i].valueCategory));
            m_tariffsTable->setItem(i,3,new QTableWidgetItem(QString::number(tariffs[i].depositAmount,'f',2)));
            m_tariffsTable->setItem(i,4,new QTableWidgetItem(QString::number(tariffs[i].minCost,'f',2)));
            m_tariffsTable->setItem(i,5,new QTableWidgetItem(QString::number(tariffs[i].costPerDay,'f',2)));
        }
    }
    loadBooks();
}

static bool tariffDialog(QWidget* parent, Tariff& t, const QString& title)
{
    QDialog d(parent);
    d.setWindowTitle(title);
    QFormLayout form(&d);
    QLineEdit name(t.tariffName), value(t.valueCategory);
    QDoubleSpinBox deposit, minCost, costPerDay;
    for (QDoubleSpinBox* s : {&deposit, &minCost, &costPerDay}) { s->setMaximum(1000000); s->setDecimals(2); }
    deposit.setValue(t.depositAmount);
    minCost.setValue(t.minCost);
    costPerDay.setValue(t.costPerDay);
    form.addRow("Название:", &name);
    form.addRow("Ценность:", &value);
    form.addRow("Залог:", &deposit);
    form.addRow("Минимальная стоимость:", &minCost);
    form.addRow("Стоимость дня:", &costPerDay);
    QDialogButtonBox buttons(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);
    form.addRow(&buttons);
    QObject::connect(&buttons,&QDialogButtonBox::accepted,&d,&QDialog::accept);
    QObject::connect(&buttons,&QDialogButtonBox::rejected,&d,&QDialog::reject);
    if (d.exec()!=QDialog::Accepted) return false;
    t.tariffName = name.text();
    t.valueCategory = value.text();
    t.depositAmount = deposit.value();
    t.minCost = minCost.value();
    t.costPerDay = costPerDay.value();
    return true;
}

void MainWindow::addTariff()
{
    Tariff t;
    if (!tariffDialog(this, t, "Добавление тарифа")) return;
    QString error;
    if (!m_bookController.addTariff(t, &error)) return showError(error);
    loadTariffs();
}

void MainWindow::editTariff()
{
    int row = m_tariffsTable->currentRow();
    if (row < 0) return showError("Выберите тариф.");
    Tariff t;
    t.idTariff = m_tariffsTable->item(row,0)->text().toInt();
    t.tariffName = m_tariffsTable->item(row,1)->text();
    t.valueCategory = m_tariffsTable->item(row,2)->text();
    t.depositAmount = m_tariffsTable->item(row,3)->text().toDouble();
    t.minCost = m_tariffsTable->item(row,4)->text().toDouble();
    t.costPerDay = m_tariffsTable->item(row,5)->text().toDouble();
    if (!tariffDialog(this, t, "Изменение тарифа")) return;
    QString error;
    if (!m_bookController.updateTariff(t, &error)) return showError(error);
    loadTariffs();
}

void MainWindow::deleteTariff()
{
    int id = selectedId(m_tariffsTable);
    if (!id) return showError("Выберите тариф.");
    if(QMessageBox::question(this,"Удаление","Удалить тариф? Если он используется книгами, база запретит удаление.")!=QMessageBox::Yes) return;
    QString error;
    if (!m_bookController.deleteTariff(id, &error)) return showError(error);
    loadTariffs();
}

void MainWindow::assignSelectedTariffToSelectedBook()
{
    int idTariff = selectedId(m_tariffsTable);
    int idBook = selectedId(m_tariffBooksTable);
    if (!idTariff || !idBook) return showError("Выберите тариф и книгу.");
    QString error;
    if (!m_bookController.updateBookTariff(idBook, idTariff, &error)) return showError(error);
    loadTariffs();
    loadBooks();
}

QWidget* MainWindow::createLoansTab()
{
    QWidget* tab = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(tab);

    QHBoxLayout* readerControls = new QHBoxLayout();
    m_loanReaderSearchEdit = new QLineEdit(tab);
    m_loanReaderSearchEdit->setPlaceholderText("Поиск читателя: фамилия, имя или телефон");
    QPushButton* searchReaderBtn = new QPushButton("Найти читателя", tab);
    QPushButton* refreshBtn = new QPushButton("Обновить списки", tab);
    readerControls->addWidget(m_loanReaderSearchEdit);
    readerControls->addWidget(searchReaderBtn);
    readerControls->addWidget(refreshBtn);

    m_loanReadersTable = new QTableWidget(tab);
    setTableHeaders(m_loanReadersTable,{"ID","Фамилия","Имя","Отчество","Адрес","Телефон"});
    m_loanReadersTable->hideColumn(0);

    QHBoxLayout* copyControls = new QHBoxLayout();
    m_copySearchEdit = new QLineEdit(tab);
    m_copySearchEdit->setPlaceholderText("Поиск книги: название, автор или инвентарный номер");
    QPushButton* searchCopyBtn = new QPushButton("Найти книгу", tab);
    copyControls->addWidget(m_copySearchEdit);
    copyControls->addWidget(searchCopyBtn);

    m_availableCopiesTable = new QTableWidget(tab);
    setTableHeaders(m_availableCopiesTable,{"ID экземпляра","Инв. номер","Название","Автор","Жанр","Мин. стоимость","Цена/день","Залог"});
    m_availableCopiesTable->hideColumn(0);

    QHBoxLayout* activeControls = new QHBoxLayout();
    m_activeLoanSearchEdit = new QLineEdit(tab);
    m_activeLoanSearchEdit->setPlaceholderText("Поиск активной выдачи: читатель, телефон, книга, инв. номер");
    QPushButton* searchLoanBtn = new QPushButton("Найти выдачу", tab);
    activeControls->addWidget(m_activeLoanSearchEdit);
    activeControls->addWidget(searchLoanBtn);

    m_activeLoansTable = new QTableWidget(tab);
    setTableHeaders(m_activeLoansTable,{"ID выдачи","ID читателя","Фамилия","Имя","Телефон","Книга","Автор","Инв. номер","Дата выдачи","План возврата","Залог"});
    m_activeLoansTable->hideColumn(0);
    m_activeLoansTable->hideColumn(1);

    QHBoxLayout* forms = new QHBoxLayout();
    m_issueDateEdit = new QDateEdit(QDate::currentDate(), tab);
    m_issueDateEdit->setCalendarPopup(true);
    m_issueDateEdit->setMinimumDate(QDate::currentDate());
    m_plannedReturnDateEdit = new QDateEdit(QDate::currentDate().addDays(7), tab);
    m_plannedReturnDateEdit->setCalendarPopup(true);
    m_plannedReturnDateEdit->setMinimumDate(QDate::currentDate());
    connect(m_issueDateEdit, &QDateEdit::dateChanged, this, [this](const QDate& d){
        m_plannedReturnDateEdit->setMinimumDate(d);
        if (m_plannedReturnDateEdit->date() < d) m_plannedReturnDateEdit->setDate(d);
    });
    m_depositSpin = new QDoubleSpinBox(tab);
    m_depositSpin->setMaximum(1000000);
    m_depositSpin->setDecimals(2);
    QPushButton* createLoanBtn = new QPushButton("Оформить выдачу", tab);
    m_actualReturnDateEdit = new QDateEdit(QDate::currentDate(), tab);
    m_actualReturnDateEdit->setCalendarPopup(true);
    QPushButton* createReturnBtn = new QPushButton("Оформить возврат", tab);
    forms->addWidget(new QLabel("Дата выдачи:")); forms->addWidget(m_issueDateEdit);
    forms->addWidget(new QLabel("План возврата:")); forms->addWidget(m_plannedReturnDateEdit);
    forms->addWidget(new QLabel("Залог:")); forms->addWidget(m_depositSpin);
    forms->addWidget(createLoanBtn);
    forms->addSpacing(20);
    forms->addWidget(new QLabel("Факт возврата:")); forms->addWidget(m_actualReturnDateEdit);
    forms->addWidget(createReturnBtn);

    layout->addLayout(readerControls);
    layout->addWidget(new QLabel("Читатели:")); layout->addWidget(m_loanReadersTable);
    layout->addLayout(copyControls);
    layout->addWidget(new QLabel("Доступные экземпляры:")); layout->addWidget(m_availableCopiesTable);
    layout->addLayout(forms);
    layout->addLayout(activeControls);
    layout->addWidget(new QLabel("Активные выдачи:")); layout->addWidget(m_activeLoansTable);

    connect(searchReaderBtn,&QPushButton::clicked,[this](){ fillReadersTable(m_loanReadersTable, m_readerController.searchReaders(m_loanReaderSearchEdit->text())); });
    connect(m_loanReaderSearchEdit,&QLineEdit::returnPressed,[this](){ fillReadersTable(m_loanReadersTable, m_readerController.searchReaders(m_loanReaderSearchEdit->text())); });
    connect(searchCopyBtn,&QPushButton::clicked,this,&MainWindow::searchAvailableCopies);
    connect(m_copySearchEdit,&QLineEdit::returnPressed,this,&MainWindow::searchAvailableCopies);
    connect(searchLoanBtn,&QPushButton::clicked,this,&MainWindow::searchActiveLoans);
    connect(m_activeLoanSearchEdit,&QLineEdit::returnPressed,this,&MainWindow::searchActiveLoans);
    connect(refreshBtn,&QPushButton::clicked,this,&MainWindow::loadLoanData);
    connect(createLoanBtn,&QPushButton::clicked,this,&MainWindow::createLoan);
    connect(createReturnBtn,&QPushButton::clicked,this,&MainWindow::createReturn);

    loadLoanData();
    return tab;
}

void MainWindow::loadLoanData()
{
    if (m_loanReadersTable) fillReadersTable(m_loanReadersTable, m_readerController.loadReaders());
    searchAvailableCopies();
    searchActiveLoans();
    if (m_penaltiesCombo && m_penaltiesCombo->count()==0) {
        for(const Penalty& p:m_loanReturnController.loadPenalties()) m_penaltiesCombo->addItem(p.penaltyType + " / " + QString::number(p.amount,'f',2), p.idPenalty);
    }
    loadReturnsHistory();
}

void MainWindow::searchAvailableCopies()
{
    if (!m_availableCopiesTable) return;
    QVector<AvailableCopyInfo> copies = m_bookController.loadAvailableCopies(m_copySearchEdit ? m_copySearchEdit->text() : QString());
    m_availableCopiesTable->setRowCount(copies.size());
    for(int i=0;i<copies.size();++i){
        m_availableCopiesTable->setItem(i,0,new QTableWidgetItem(QString::number(copies[i].idCopy)));
        m_availableCopiesTable->setItem(i,1,new QTableWidgetItem(copies[i].inventoryNumber));
        m_availableCopiesTable->setItem(i,2,new QTableWidgetItem(copies[i].title));
        m_availableCopiesTable->setItem(i,3,new QTableWidgetItem(copies[i].author));
        m_availableCopiesTable->setItem(i,4,new QTableWidgetItem(copies[i].genre));
        m_availableCopiesTable->setItem(i,5,new QTableWidgetItem(QString::number(copies[i].minCost,'f',2)));
        m_availableCopiesTable->setItem(i,6,new QTableWidgetItem(QString::number(copies[i].costPerDay,'f',2)));
        m_availableCopiesTable->setItem(i,7,new QTableWidgetItem(QString::number(copies[i].depositAmount,'f',2)));
    }
}

void MainWindow::searchActiveLoans()
{
    if (!m_activeLoansTable) return;
    QVector<ActiveLoanInfo> loans=m_loanReturnController.loadActiveLoans(m_activeLoanSearchEdit ? m_activeLoanSearchEdit->text() : QString());
    m_activeLoansTable->setRowCount(loans.size());
    for(int i=0;i<loans.size();++i){
        m_activeLoansTable->setItem(i,0,new QTableWidgetItem(QString::number(loans[i].idLoan)));
        m_activeLoansTable->setItem(i,1,new QTableWidgetItem(QString::number(loans[i].idReader)));
        m_activeLoansTable->setItem(i,2,new QTableWidgetItem(loans[i].lastName));
        m_activeLoansTable->setItem(i,3,new QTableWidgetItem(loans[i].firstName));
        m_activeLoansTable->setItem(i,4,new QTableWidgetItem(loans[i].phone));
        m_activeLoansTable->setItem(i,5,new QTableWidgetItem(loans[i].title));
        m_activeLoansTable->setItem(i,6,new QTableWidgetItem(loans[i].author));
        m_activeLoansTable->setItem(i,7,new QTableWidgetItem(loans[i].inventoryNumber));
        m_activeLoansTable->setItem(i,8,new QTableWidgetItem(loans[i].issueDate.toString("yyyy-MM-dd")));
        m_activeLoansTable->setItem(i,9,new QTableWidgetItem(loans[i].plannedReturnDate.toString("yyyy-MM-dd")));
        m_activeLoansTable->setItem(i,10,new QTableWidgetItem(QString::number(loans[i].depositPaid,'f',2)));
    }
}

void MainWindow::createLoan()
{
    int idReader=selectedId(m_loanReadersTable);
    int idCopy=selectedId(m_availableCopiesTable);
    if(!idReader || !idCopy) return showError("Выберите читателя и доступный экземпляр.");
    if (m_issueDateEdit->date() < QDate::currentDate()) return showError("Нельзя оформлять выдачу задним числом.");
    if (m_plannedReturnDateEdit->date() < m_issueDateEdit->date()) return showError("Плановая дата возврата не может быть раньше даты выдачи.");
    QString error;
    if(!m_loanReturnController.createLoan(idCopy,idReader,m_issueDateEdit->date(),m_plannedReturnDateEdit->date(),m_depositSpin->value(),&error)) return showError(error);
    showInfo("Выдача оформлена.");
    loadLoanData();
    loadBooks();
}

void MainWindow::createReturn()
{
    int idLoan=selectedId(m_activeLoansTable);
    if(!idLoan) return showError("Выберите активную выдачу.");
    QString error;
    if(!m_loanReturnController.createReturn(idLoan,m_actualReturnDateEdit->date(),&error)) return showError(error);
    showInfo("Возврат оформлен.");
    loadLoanData();
    loadBooks();
}

QWidget* MainWindow::createReturnsHistoryTab()
{
    QWidget* tab = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(tab);
    QHBoxLayout* searchLayout = new QHBoxLayout();
    m_returnSearchEdit = new QLineEdit(tab);
    m_returnSearchEdit->setPlaceholderText("Поиск возврата: читатель, телефон, книга, инв. номер");
    QPushButton* searchBtn = new QPushButton("Найти", tab);
    QPushButton* refreshBtn = new QPushButton("Обновить список", tab);
    searchLayout->addWidget(m_returnSearchEdit);
    searchLayout->addWidget(searchBtn);
    searchLayout->addWidget(refreshBtn);

    m_returnsTable = new QTableWidget(tab);
    setTableHeaders(m_returnsTable,{"ID возврата","Фамилия","Имя","Телефон","Книга","Автор","Инв. номер","Дата выдачи","Факт возврата","Дней","До скидки","Скидка %","Сумма скидки","Штрафы","Итого"});
    m_returnsTable->hideColumn(0);

    layout->addLayout(searchLayout);
    layout->addWidget(m_returnsTable);

    if (m_currentUser.roleName != "accountant") {
        QHBoxLayout* retControls = new QHBoxLayout();
        m_penaltiesCombo = new QComboBox(tab);
        m_categoriesCombo = new QComboBox(tab);
        QPushButton* addPenaltyBtn = new QPushButton("Добавить штраф", tab);
        QPushButton* loadCatsBtn = new QPushButton("Загрузить скидки", tab);
        QPushButton* addDiscountBtn = new QPushButton("Добавить скидку", tab);
        retControls->addWidget(new QLabel("Штраф:")); retControls->addWidget(m_penaltiesCombo);
        retControls->addWidget(addPenaltyBtn);
        retControls->addWidget(loadCatsBtn);
        retControls->addWidget(new QLabel("Скидка:")); retControls->addWidget(m_categoriesCombo);
        retControls->addWidget(addDiscountBtn);
        layout->addLayout(retControls);

        connect(addPenaltyBtn,&QPushButton::clicked,this,&MainWindow::addPenaltyToSelectedReturn);
        connect(loadCatsBtn,&QPushButton::clicked,this,&MainWindow::loadCategoriesForSelectedReturn);
        connect(addDiscountBtn,&QPushButton::clicked,this,&MainWindow::addDiscountToSelectedReturn);
    }

    connect(searchBtn,&QPushButton::clicked,this,&MainWindow::loadReturnsHistory);
    connect(m_returnSearchEdit,&QLineEdit::returnPressed,this,&MainWindow::loadReturnsHistory);
    connect(refreshBtn,&QPushButton::clicked,this,&MainWindow::loadReturnsHistory);

    loadReturnsHistory();
    return tab;
}

void MainWindow::loadReturnsHistory()
{
    if (!m_returnsTable) return;
    QVector<ReturnInfo> ret=m_loanReturnController.loadReturns(m_returnSearchEdit ? m_returnSearchEdit->text() : QString());
    m_returnsTable->setRowCount(ret.size());
    for(int i=0;i<ret.size();++i){
        m_returnsTable->setItem(i,0,new QTableWidgetItem(QString::number(ret[i].idReturn)));
        m_returnsTable->setItem(i,1,new QTableWidgetItem(ret[i].lastName));
        m_returnsTable->setItem(i,2,new QTableWidgetItem(ret[i].firstName));
        m_returnsTable->setItem(i,3,new QTableWidgetItem(ret[i].phone));
        m_returnsTable->setItem(i,4,new QTableWidgetItem(ret[i].title));
        m_returnsTable->setItem(i,5,new QTableWidgetItem(ret[i].author));
        m_returnsTable->setItem(i,6,new QTableWidgetItem(ret[i].inventoryNumber));
        m_returnsTable->setItem(i,7,new QTableWidgetItem(ret[i].issueDate.toString("yyyy-MM-dd")));
        m_returnsTable->setItem(i,8,new QTableWidgetItem(ret[i].actualReturnDate.toString("yyyy-MM-dd")));
        m_returnsTable->setItem(i,9,new QTableWidgetItem(QString::number(ret[i].rentalDays)));
        m_returnsTable->setItem(i,10,new QTableWidgetItem(QString::number(ret[i].rentalCostBeforeDiscount,'f',2)));
        m_returnsTable->setItem(i,11,new QTableWidgetItem(QString::number(ret[i].discountPercent,'f',2)));
        m_returnsTable->setItem(i,12,new QTableWidgetItem(QString::number(ret[i].discountAmount,'f',2)));
        m_returnsTable->setItem(i,13,new QTableWidgetItem(QString::number(ret[i].penaltyAmount,'f',2)));
        m_returnsTable->setItem(i,14,new QTableWidgetItem(QString::number(ret[i].totalCost,'f',2)));
    }
    if (m_penaltiesCombo && m_penaltiesCombo->count()==0) {
        for(const Penalty& p:m_loanReturnController.loadPenalties()) m_penaltiesCombo->addItem(p.penaltyType + " / " + QString::number(p.amount,'f',2), p.idPenalty);
    }
}

void MainWindow::addPenaltyToSelectedReturn()
{
    int idReturn=selectedId(m_returnsTable);
    if(!idReturn) return showError("Выберите возврат.");
    int idPenalty=m_penaltiesCombo->currentData().toInt();
    QString error;
    if(!m_loanReturnController.addPenaltyToReturn(idReturn,idPenalty,&error)) return showError(error);
    showInfo("Штраф добавлен.");
    loadReturnsHistory();
}

void MainWindow::loadCategoriesForSelectedReturn()
{
    m_categoriesCombo->clear();
    int idReturn=selectedId(m_returnsTable);
    if(!idReturn) return showError("Выберите возврат.");
    for(const Category& c: m_loanReturnController.loadAvailableCategoriesForReturn(idReturn)) {
        m_categoriesCombo->addItem(c.categoryName + " ("+QString::number(c.discountPercent)+"%)", c.idCategory);
    }
}

void MainWindow::addDiscountToSelectedReturn()
{
    int idReturn=selectedId(m_returnsTable);
    if(!idReturn) return showError("Выберите возврат.");
    int idCategory=m_categoriesCombo->currentData().toInt();
    if(!idCategory) return showError("Сначала загрузите и выберите скидочную категорию.");
    QString error;
    if(!m_loanReturnController.addCategoryToReturn(idReturn,idCategory,&error)) return showError(error);
    showInfo("Скидка добавлена.");
    loadReturnsHistory();
}

QWidget* MainWindow::createReportsTab()
{
    QWidget* tab = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(tab);
    QHBoxLayout* controls = new QHBoxLayout();
    m_reportFromDate = new QDateEdit(QDate::currentDate().addYears(-1), tab);
    m_reportFromDate->setCalendarPopup(true);
    m_reportToDate = new QDateEdit(QDate::currentDate(), tab);
    m_reportToDate->setCalendarPopup(true);
    m_topLimitSpin = new QSpinBox(tab);
    m_topLimitSpin->setMinimum(1);
    m_topLimitSpin->setMaximum(100);
    m_topLimitSpin->setValue(10);
    QPushButton* summaryBtn = new QPushButton("Финансовая сводка", tab);
    QPushButton* topBtn = new QPushButton("Топ книг", tab);
    QPushButton* penaltiesBtn = new QPushButton("Штрафы", tab);
    QPushButton* discountsBtn = new QPushButton("Скидки", tab);
    controls->addWidget(new QLabel("С:")); controls->addWidget(m_reportFromDate);
    controls->addWidget(new QLabel("По:")); controls->addWidget(m_reportToDate);
    controls->addWidget(new QLabel("Топ N:")); controls->addWidget(m_topLimitSpin);
    controls->addWidget(summaryBtn); controls->addWidget(topBtn); controls->addWidget(penaltiesBtn); controls->addWidget(discountsBtn);

    m_reportTable = new QTableWidget(tab);
    layout->addLayout(controls);
    layout->addWidget(m_reportTable);

    connect(summaryBtn,&QPushButton::clicked,this,&MainWindow::loadFinancialSummary);
    connect(topBtn,&QPushButton::clicked,this,&MainWindow::loadBookIncomeTop);
    connect(penaltiesBtn,&QPushButton::clicked,this,&MainWindow::loadPenaltyReport);
    connect(discountsBtn,&QPushButton::clicked,this,&MainWindow::loadDiscountReport);
    loadFinancialSummary();
    return tab;
}

void MainWindow::loadFinancialSummary()
{
    setTableHeaders(m_reportTable,{"Показатель","Значение"});
    FinancialSummary s=m_reportController.loadFinancialSummary(m_reportFromDate->date(),m_reportToDate->date());
    QStringList names = {"Количество возвратов", "Всего дней проката", "Начислено до скидок", "Сумма скидок", "Прокат после скидок", "Штрафы", "Итоговый доход"};
    QStringList values = {QString::number(s.returnsCount), QString::number(s.totalRentalDays), QString::number(s.rentalIncomeBeforeDiscount,'f',2), QString::number(s.discountLoss,'f',2), QString::number(s.rentalIncomeAfterDiscount,'f',2), QString::number(s.penaltyIncome,'f',2), QString::number(s.totalIncome,'f',2)};
    m_reportTable->setRowCount(names.size());
    for (int i=0;i<names.size();++i) {
        m_reportTable->setItem(i,0,new QTableWidgetItem(names[i]));
        m_reportTable->setItem(i,1,new QTableWidgetItem(values[i]));
    }
}

void MainWindow::loadBookIncomeTop()
{
    setTableHeaders(m_reportTable,{"ID книги","Название","Автор","Возвратов","Дней","Прокат","Штрафы","Итого"});
    m_reportTable->hideColumn(0);
    QVector<BookIncomeInfo> rows=m_reportController.loadBookIncomeTop(m_reportFromDate->date(),m_reportToDate->date(),m_topLimitSpin->value());
    m_reportTable->setRowCount(rows.size());
    for(int i=0;i<rows.size();++i){
        m_reportTable->setItem(i,0,new QTableWidgetItem(QString::number(rows[i].idBook)));
        m_reportTable->setItem(i,1,new QTableWidgetItem(rows[i].title));
        m_reportTable->setItem(i,2,new QTableWidgetItem(rows[i].author));
        m_reportTable->setItem(i,3,new QTableWidgetItem(QString::number(rows[i].returnsCount)));
        m_reportTable->setItem(i,4,new QTableWidgetItem(QString::number(rows[i].totalRentalDays)));
        m_reportTable->setItem(i,5,new QTableWidgetItem(QString::number(rows[i].rentalIncome,'f',2)));
        m_reportTable->setItem(i,6,new QTableWidgetItem(QString::number(rows[i].penaltyIncome,'f',2)));
        m_reportTable->setItem(i,7,new QTableWidgetItem(QString::number(rows[i].totalIncome,'f',2)));
    }
}

void MainWindow::loadPenaltyReport()
{
    setTableHeaders(m_reportTable,{"Тип штрафа","Описание","Количество","Сумма"});
    QVector<PenaltyReportInfo> rows=m_reportController.loadPenaltyReport(m_reportFromDate->date(),m_reportToDate->date());
    m_reportTable->setRowCount(rows.size());
    for(int i=0;i<rows.size();++i){
        m_reportTable->setItem(i,0,new QTableWidgetItem(rows[i].penaltyType));
        m_reportTable->setItem(i,1,new QTableWidgetItem(rows[i].penaltyDescription));
        m_reportTable->setItem(i,2,new QTableWidgetItem(QString::number(rows[i].penaltyCount)));
        m_reportTable->setItem(i,3,new QTableWidgetItem(QString::number(rows[i].totalPenaltyAmount,'f',2)));
    }
}

void MainWindow::loadDiscountReport()
{
    setTableHeaders(m_reportTable,{"Категория","Процент","Количество","Сумма скидок"});
    QVector<DiscountReportInfo> rows=m_reportController.loadDiscountReport(m_reportFromDate->date(),m_reportToDate->date());
    m_reportTable->setRowCount(rows.size());
    for(int i=0;i<rows.size();++i){
        m_reportTable->setItem(i,0,new QTableWidgetItem(rows[i].categoryName));
        m_reportTable->setItem(i,1,new QTableWidgetItem(QString::number(rows[i].discountPercent,'f',2)));
        m_reportTable->setItem(i,2,new QTableWidgetItem(QString::number(rows[i].usageCount)));
        m_reportTable->setItem(i,3,new QTableWidgetItem(QString::number(rows[i].totalDiscountAmount,'f',2)));
    }
}
