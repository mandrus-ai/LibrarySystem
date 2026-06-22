# LibrarySystem Project

Qt Widgets + PostgreSQL project for a library book rental course project.

## Before launch

Open `database/DatabaseManager.cpp` and check:

```cpp
m_database.setHostName("127.0.0.1");
m_database.setPort(2200);
m_database.setDatabaseName("library_rental_db");
m_database.setUserName("postgres");
m_database.setPassword("YOUR_POSTGRES_PASSWORD");
```

The project uses the PostgreSQL driver `QPSQL`. PostgreSQL `bin` must be available in PATH for Qt Creator run environment.

## Test users

If the database was filled with the prepared test data and password hashes:

- `admin_user` / `Admin123!`
- `librarian_user` / `Librarian123!`
- `accountant_user` / `Accountant123!`

## Main fixes in this version

- Reader IDs are hidden in the UI; gaps in identity values are normal for PostgreSQL after failed inserts.
- `Refresh` buttons now mean reloading data from PostgreSQL.
- Book copies can be edited without changing their ID; copies with status `выдан` are protected from manual editing.
- Loan creation has search by reader and by available book/copy.
- Active loans and returns can be searched by reader, phone, book title or inventory number.
- Return history is moved to a separate tab and is visible to the accountant.
- Loan issue date cannot be earlier than the current date.
- Account menu contains profile data update and logout.
- Accountant can manage tariffs and assign a tariff to a book.
- Financial formulas use `(cost_per_day * rental_days + min_cost) * (1 - discount_percent / 100) + penalties`.
- Primary admin `admin_user` and current user are protected from unsafe role changes/deletion.
