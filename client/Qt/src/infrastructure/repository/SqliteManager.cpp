#include "SqliteManager.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QString>

SqliteManager::SqliteManager() {}

void SqliteManager::init(const QString& dbPath) {
    static int connectionCount = 0;
    QString connectionName = QString("EatDecider_%1").arg(++connectionCount);
    
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", connectionName);
    db.setDatabaseName(dbPath);
    
    if (!db.open()) {
        return;
    }
    
    createTables(db);
}

void SqliteManager::createTables(QSqlDatabase& db) {
    QSqlQuery query(db);
    
    query.exec(R"(
        CREATE TABLE IF NOT EXISTS history_records (
            id TEXT PRIMARY KEY,
            poiId TEXT,
            poiName TEXT,
            poiCategory TEXT,
            poiDistance INTEGER,
            poiRating REAL,
            poiAvgPrice REAL,
            decisionTime TEXT,
            feedback INTEGER DEFAULT 0,
            poiLat REAL DEFAULT 0,
            poiLng REAL DEFAULT 0
        )
    )");
    
    query.exec(R"(
        CREATE TABLE IF NOT EXISTS preferences (
            id TEXT PRIMARY KEY,
            userId TEXT UNIQUE,
            favoriteCategory TEXT DEFAULT '全部',
            preferredBudget INTEGER DEFAULT -1,
            maxDistance INTEGER DEFAULT -1,
            enableNotification INTEGER DEFAULT 1,
            notificationTime TEXT DEFAULT '11:30'
        )
    )");
}

bool SqliteManager::isConnected() const {
    QSqlDatabase db = QSqlDatabase::database();
    return db.isOpen();
}

QSqlQuery SqliteManager::query(const QString& sql) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        return QSqlQuery();
    }
    QSqlQuery query(db);
    query.exec(sql);
    return query;
}