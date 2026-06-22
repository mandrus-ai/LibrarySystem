#include "DatabaseManager.h"

#include <QSqlError>

DatabaseManager& DatabaseManager::instance()
{
    static DatabaseManager instance;
    return instance;
}

DatabaseManager::DatabaseManager()
{
}

DatabaseManager::~DatabaseManager()
{
    if (m_database.isOpen()) {
        m_database.close();
    }
}

bool DatabaseManager::connectToDatabase()
{
    if (QSqlDatabase::contains("main_connection")) {
        m_database = QSqlDatabase::database("main_connection");
    } else {
        m_database = QSqlDatabase::addDatabase("QPSQL", "main_connection");
    }

    // Проверь эти параметры под свою локальную PostgreSQL.
    m_database.setHostName("127.0.0.1");
    m_database.setPort(2200);
    m_database.setDatabaseName("library_db");
    m_database.setUserName("postgres");
    m_database.setPassword("ТВОЙ_ПАРОЛЬ");

    if (!m_database.open()) {
        m_lastError = m_database.lastError().text();
        return false;
    }

    m_lastError.clear();
    return true;
}

QSqlDatabase DatabaseManager::database() const
{
    return m_database;
}

QString DatabaseManager::lastError() const
{
    return m_lastError;
}
