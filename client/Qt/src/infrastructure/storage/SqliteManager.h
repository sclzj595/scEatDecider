#ifndef SQLITEMANAGER_H
#define SQLITEMANAGER_H

#include <QString>
#include <QSqlDatabase>

class SqliteManager
{
public:
    SqliteManager();
    ~SqliteManager();

    bool init(const QString& dbPath);
    bool execute(const QString& sql);
    QSqlQuery query(const QString& sql);
    bool isConnected() const;

private:
    QSqlDatabase m_db;
};

#endif // SQLITEMANAGER_H