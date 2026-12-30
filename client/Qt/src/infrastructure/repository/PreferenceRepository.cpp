#include "PreferenceRepository.h"
#include "SqliteManager.h"
#include <QSqlQuery>
#include <QSqlError>

namespace eatdecider {
namespace infrastructure {

PreferenceRepository::PreferenceRepository(SqliteManager* sqlite) : m_sqlite(sqlite) {}

bool PreferenceRepository::save(const PreferenceData& data) {
    if (!m_sqlite || !m_sqlite->isConnected()) {
        return false;
    }

    QSqlQuery query;
    query.prepare(R"(
        INSERT OR REPLACE INTO preferences 
        (id, userId, favoriteCategory, preferredBudget, maxDistance, enableNotification, notificationTime)
        VALUES (?, ?, ?, ?, ?, ?, ?)
    )");
    
    query.addBindValue(data.userId);
    query.addBindValue(data.userId);
    query.addBindValue(data.defaultCategory);
    
    if (data.defaultBudget >= 0) {
        query.addBindValue(data.defaultBudget);
    } else {
        query.addBindValue(QVariant());
    }
    
    if (data.defaultDistance >= 0) {
        query.addBindValue(data.defaultDistance);
    } else {
        query.addBindValue(QVariant());
    }
    
    query.addBindValue(data.enableNotification ? 1 : 0);
    query.addBindValue("11:30");
    
    return query.exec();
}

PreferenceData PreferenceRepository::findById(const QString& userId) {
    PreferenceData data;
    
    if (!m_sqlite || !m_sqlite->isConnected()) {
        return data;
    }

    QSqlQuery query;
    query.prepare("SELECT * FROM preferences WHERE userId = ?");
    query.addBindValue(userId);
    
    if (!query.exec() || !query.next()) {
        return data;
    }

    data.userId = query.value("userId").toString();
    data.defaultCategory = query.value("favoriteCategory").toString();
    data.defaultBudget = query.value("preferredBudget").toInt();
    data.defaultDistance = query.value("maxDistance").toInt();
    data.enableNotification = query.value("enableNotification").toInt() == 1;
    
    return data;
}

bool PreferenceRepository::exists(const QString& userId) {
    if (!m_sqlite || !m_sqlite->isConnected()) {
        return false;
    }

    QSqlQuery query;
    query.prepare("SELECT COUNT(*) FROM preferences WHERE userId = ?");
    query.addBindValue(userId);
    
    if (!query.exec() || !query.next()) {
        return false;
    }

    return query.value(0).toInt() > 0;
}

}
}