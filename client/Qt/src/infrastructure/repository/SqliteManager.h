#ifndef SQLITEMANAGER_H
#define SQLITEMANAGER_H

#include <QString>
#include <QSqlQuery>

class SqliteManager {
public:
    SqliteManager();
    
    void init(const QString& dbPath);
    bool isConnected() const;
    
    QSqlQuery query(const QString& sql);
    
private:
    void createTables(QSqlDatabase& db);
};

#endif // SQLITEMANAGER_H