#include "HistoryRepository.h"
#include "SqliteManager.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDateTime>

namespace eatdecider {
namespace infrastructure {

HistoryRepository::HistoryRepository(SqliteManager* sqlite) : m_sqlite(sqlite) {}

bool HistoryRepository::save(const domain::HistoryRecord& entity) {
    if (!m_sqlite || !m_sqlite->isConnected()) {
        return false;
    }

    QSqlQuery query;
    query.prepare(R"(
        INSERT OR REPLACE INTO history_records 
        (id, poiId, poiName, poiCategory, poiDistance, poiRating, poiAvgPrice, decisionTime, feedback, poiLat, poiLng)
        VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    )");
    
    query.addBindValue(entity.id());
    query.addBindValue(entity.poiId());
    query.addBindValue(entity.poiName());
    query.addBindValue(entity.category());
    query.addBindValue(entity.distance());
    query.addBindValue(entity.rating());
    query.addBindValue(entity.pricePerPerson());
    query.addBindValue(entity.chooseTime().toString(Qt::ISODate));
    query.addBindValue(static_cast<int>(entity.feedback()));
    query.addBindValue(entity.location().lat());
    query.addBindValue(entity.location().lng());
    
    return query.exec();
}

bool HistoryRepository::remove(const QString& id) {
    if (!m_sqlite || !m_sqlite->isConnected()) {
        return false;
    }

    QSqlQuery query;
    query.prepare("DELETE FROM history_records WHERE id = ?");
    query.addBindValue(id);
    return query.exec();
}

domain::HistoryRecord HistoryRepository::findById(const QString& id) {
    if (!m_sqlite || !m_sqlite->isConnected()) {
        return domain::HistoryRecord();
    }

    QSqlQuery query;
    query.prepare("SELECT * FROM history_records WHERE id = ?");
    query.addBindValue(id);
    
    if (!query.exec() || !query.next()) {
        return domain::HistoryRecord();
    }

    domain::Location loc(query.value("poiLat").toDouble(), query.value("poiLng").toDouble());
    return domain::HistoryRecord(
        query.value("id").toString(),
        "",
        query.value("poiId").toString(),
        query.value("poiName").toString(),
        query.value("poiCategory").toString(),
        loc,
        query.value("poiRating").toDouble(),
        query.value("poiDistance").toInt(),
        query.value("poiAvgPrice").toDouble(),
        QDateTime::fromString(query.value("decisionTime").toString(), Qt::ISODate),
        static_cast<domain::HistoryRecord::FeedbackType>(query.value("feedback").toInt())
    );
}

QList<domain::HistoryRecord> HistoryRepository::findAll() {
    QList<domain::HistoryRecord> records;
    
    if (!m_sqlite || !m_sqlite->isConnected()) {
        return records;
    }

    QSqlQuery query;
    query.prepare("SELECT * FROM history_records ORDER BY decisionTime DESC");
    
    if (!query.exec()) {
        return records;
    }
    
    while (query.next()) {
        domain::Location loc(query.value("poiLat").toDouble(), query.value("poiLng").toDouble());
        records.append(domain::HistoryRecord(
            query.value("id").toString(),
            "",
            query.value("poiId").toString(),
            query.value("poiName").toString(),
            query.value("poiCategory").toString(),
            loc,
            query.value("poiRating").toDouble(),
            query.value("poiDistance").toInt(),
            query.value("poiAvgPrice").toDouble(),
            QDateTime::fromString(query.value("decisionTime").toString(), Qt::ISODate),
            static_cast<domain::HistoryRecord::FeedbackType>(query.value("feedback").toInt())
        ));
    }

    return records;
}

}
}