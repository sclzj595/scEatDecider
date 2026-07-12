#include "PreferenceRepository.h"
#include "../../common/constants/AppConstants.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>

namespace eatdecider {
namespace infrastructure {

using namespace eatdecider::common;

PreferenceRepository::PreferenceRepository(const QString& dbPath) : m_dbPath(dbPath) {}

bool PreferenceRepository::init() {
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", "preference_db");
    db.setDatabaseName(m_dbPath);
    
    if (!db.open()) {
        return false;
    }
    
    QSqlQuery query(db);
    QString sql = QString(R"(
        CREATE TABLE IF NOT EXISTS %1 (
            id TEXT PRIMARY KEY,
            userId TEXT,
            favoriteCategory TEXT,
            preferredBudget TEXT,
            maxDistance REAL,
            enableNotification INTEGER,
            notificationTime TEXT
        )
    )").arg(AppConstants::DB_TABLE_PREFERENCE);
    
    return query.exec();
}

bool PreferenceRepository::save(const domain::Preference& preference) {
    QSqlDatabase db = QSqlDatabase::database("preference_db");
    if (!db.isOpen()) {
        if (!db.open()) return false;
    }
    
    QSqlQuery query(db);
    QString sql = QString(R"(
        INSERT OR REPLACE INTO %1 
        (id, userId, favoriteCategory, preferredBudget, maxDistance, enableNotification, notificationTime)
        VALUES (?, ?, ?, ?, ?, ?, ?)
    )").arg(AppConstants::DB_TABLE_PREFERENCE);
    
    query.prepare(sql);
    query.addBindValue(QString::fromStdString(preference.id()));
    query.addBindValue(QString::fromStdString(preference.userId()));
    query.addBindValue(QString::fromStdString(preference.favoriteCategory()));
    query.addBindValue(QString::fromStdString(preference.preferredBudget()));
    query.addBindValue(preference.maxDistance());
    query.addBindValue(preference.enableNotification() ? 1 : 0);
    query.addBindValue(QString::fromStdString(preference.notificationTime()));
    
    return query.exec();
}

sc::Result<domain::Preference> PreferenceRepository::findById(const std::string& id) {
    QSqlDatabase db = QSqlDatabase::database("preference_db");
    if (!db.isOpen()) {
        if (!db.open()) return sc::Result<domain::Preference>(sc::Error(sc::ErrorCode::InternalError, "Failed to open database"));
    }
    
    QSqlQuery query(db);
    QString sql = QString("SELECT * FROM %1 WHERE id = ?").arg(AppConstants::DB_TABLE_PREFERENCE);
    
    query.prepare(sql);
    query.addBindValue(QString::fromStdString(id));
    
    if (!query.exec() || !query.next()) {
        return sc::Result<domain::Preference>(sc::Error(sc::ErrorCode::NotFound, "Preference not found"));
    }
    
    domain::Preference pref;
    pref.setId(query.value("id").toString().toStdString());
    pref.setUserId(query.value("userId").toString().toStdString());
    pref.setFavoriteCategory(query.value("favoriteCategory").toString().toStdString());
    pref.setPreferredBudget(query.value("preferredBudget").toString().toStdString());
    pref.setMaxDistance(query.value("maxDistance").toDouble());
    pref.setEnableNotification(query.value("enableNotification").toInt() == 1);
    pref.setNotificationTime(query.value("notificationTime").toString().toStdString());
    
    return sc::Result<domain::Preference>(std::move(pref));
}

sc::Result<std::vector<domain::Preference>> PreferenceRepository::findAll() {
    QSqlDatabase db = QSqlDatabase::database("preference_db");
    if (!db.isOpen()) {
        if (!db.open()) return sc::Result<std::vector<domain::Preference>>(sc::Error(sc::ErrorCode::InternalError, "Failed to open database"));
    }
    
    QSqlQuery query(db);
    QString sql = QString("SELECT * FROM %1").arg(AppConstants::DB_TABLE_PREFERENCE);
    
    if (!query.exec()) {
        return sc::Result<std::vector<domain::Preference>>(sc::Error(sc::ErrorCode::InternalError, query.lastError().text().toStdString()));
    }
    
    std::vector<domain::Preference> preferences;
    while (query.next()) {
        domain::Preference pref;
        pref.setId(query.value("id").toString().toStdString());
        pref.setUserId(query.value("userId").toString().toStdString());
        pref.setFavoriteCategory(query.value("favoriteCategory").toString().toStdString());
        pref.setPreferredBudget(query.value("preferredBudget").toString().toStdString());
        pref.setMaxDistance(query.value("maxDistance").toDouble());
        pref.setEnableNotification(query.value("enableNotification").toInt() == 1);
        pref.setNotificationTime(query.value("notificationTime").toString().toStdString());
        preferences.push_back(pref);
    }
    
    return sc::Result<std::vector<domain::Preference>>(std::move(preferences));
}

domain::Preference PreferenceRepository::findByUserId(const std::string& userId) {
    QSqlDatabase db = QSqlDatabase::database("preference_db");
    if (!db.isOpen()) {
        if (!db.open()) return domain::Preference();
    }
    
    QSqlQuery query(db);
    QString sql = QString("SELECT * FROM %1 WHERE userId = ?").arg(AppConstants::DB_TABLE_PREFERENCE);
    
    query.prepare(sql);
    query.addBindValue(QString::fromStdString(userId));
    
    if (!query.exec() || !query.next()) {
        return domain::Preference();
    }
    
    domain::Preference pref;
    pref.setId(query.value("id").toString().toStdString());
    pref.setUserId(query.value("userId").toString().toStdString());
    pref.setFavoriteCategory(query.value("favoriteCategory").toString().toStdString());
    pref.setPreferredBudget(query.value("preferredBudget").toString().toStdString());
    pref.setMaxDistance(query.value("maxDistance").toDouble());
    pref.setEnableNotification(query.value("enableNotification").toInt() == 1);
    pref.setNotificationTime(query.value("notificationTime").toString().toStdString());
    
    return pref;
}

bool PreferenceRepository::remove(const std::string& id) {
    QSqlDatabase db = QSqlDatabase::database("preference_db");
    if (!db.isOpen()) {
        if (!db.open()) return false;
    }
    
    QSqlQuery query(db);
    QString sql = QString("DELETE FROM %1 WHERE id = ?").arg(AppConstants::DB_TABLE_PREFERENCE);
    
    query.prepare(sql);
    query.addBindValue(QString::fromStdString(id));
    
    return query.exec();
}

}
}