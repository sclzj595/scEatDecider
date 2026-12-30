#include "SqliteManager.h"
#include <QSqlError>
#include <QSqlQuery>

SqliteManager::SqliteManager()
{
}

SqliteManager::~SqliteManager()
{
    if (m_db.isOpen()) {
        m_db.close();
    }
}

bool SqliteManager::init(const QString& dbPath)
{
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName(dbPath);
    
    if (!m_db.open()) {
        return false;
    }

    QSqlQuery query(m_db);
    QString historyTable = R"(
        CREATE TABLE IF NOT EXISTS history (
            id TEXT PRIMARY KEY,
            poiId TEXT,
            poiName TEXT,
            poiCategory TEXT,
            poiDistance REAL,
            poiRating REAL,
            poiAvgPrice REAL,
            decisionTime TEXT,
            feedback INTEGER
        )
    )";
    
    QString preferenceTable = R"(
        CREATE TABLE IF NOT EXISTS preference (
            id TEXT PRIMARY KEY,
            userId TEXT,
            favoriteCategory TEXT,
            preferredBudget TEXT,
            maxDistance REAL,
            enableNotification INTEGER,
            notificationTime TEXT
        )
    )";

    return query.exec(historyTable) && query.exec(preferenceTable);
}

bool SqliteManager::execute(const QString& sql)
{
    if (!m_db.isOpen()) {
        return false;
    }
    QSqlQuery query(m_db);
    return query.exec(sql);
}

QSqlQuery SqliteManager::query(const QString& sql)
{
    QSqlQuery query(m_db);
    query.exec(sql);
    return query;
}

bool SqliteManager::isConnected() const
{
    return m_db.isOpen();
}