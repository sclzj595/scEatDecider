#include "HistoryRepository.h"
#include "../../common/constants/AppConstants.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDate>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

namespace eatdecider {
namespace infrastructure {

using namespace eatdecider::common;

HistoryRepository::HistoryRepository(const QString& dbPath) : m_dbPath(dbPath) {}

bool HistoryRepository::init() {
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", "history_db");
    db.setDatabaseName(m_dbPath);
    
    if (!db.open()) {
        return false;
    }
    
    QSqlQuery query(db);
    QString sql = QString(R"(
        CREATE TABLE IF NOT EXISTS %1 (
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
    )").arg(AppConstants::DB_TABLE_HISTORY);
    
    return query.exec();
}

std::string timePointToString(const std::chrono::system_clock::time_point& tp) {
    auto timeT = std::chrono::system_clock::to_time_t(tp);
    std::tm tm = *std::localtime(&timeT);
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%dT%H:%M:%S");
    return oss.str();
}

std::chrono::system_clock::time_point stringToTimePoint(const std::string& str) {
    std::tm tm = {};
    std::istringstream iss(str);
    iss >> std::get_time(&tm, "%Y-%m-%dT%H:%M:%S");
    return std::chrono::system_clock::from_time_t(std::mktime(&tm));
}

sc::Result<domain::HistoryRecord> HistoryRepository::findById(const std::string& id) {
    QSqlDatabase db = QSqlDatabase::database("history_db");
    if (!db.isOpen()) {
        if (!db.open()) return sc::Result<domain::HistoryRecord>(sc::Error(sc::ErrorCode::InternalError, "Failed to open database"));
    }
    
    QSqlQuery query(db);
    QString sql = QString("SELECT * FROM %1 WHERE id = ?").arg(AppConstants::DB_TABLE_HISTORY);
    
    query.prepare(sql);
    query.addBindValue(QString::fromStdString(id));
    
    if (!query.exec() || !query.next()) {
        return sc::Result<domain::HistoryRecord>(sc::Error(sc::ErrorCode::NotFound, "Record not found"));
    }
    
    domain::HistoryRecord record;
    record.setId(query.value("id").toString().toStdString());
    record.setPoiId(query.value("poiId").toString().toStdString());
    record.setPoiName(query.value("poiName").toString().toStdString());
    record.setPoiCategory(query.value("poiCategory").toString().toStdString());
    record.setPoiDistance(query.value("poiDistance").toDouble());
    record.setPoiRating(query.value("poiRating").toDouble());
    record.setPoiAvgPrice(query.value("poiAvgPrice").toDouble());
    record.setDecisionTime(stringToTimePoint(query.value("decisionTime").toString().toStdString()));
    record.setFeedback(static_cast<domain::HistoryRecord::FeedbackType>(query.value("feedback").toInt()));
    
    return sc::Result<domain::HistoryRecord>(std::move(record));
}

sc::Result<std::vector<domain::HistoryRecord>> HistoryRepository::findAll() {
    QSqlDatabase db = QSqlDatabase::database("history_db");
    if (!db.isOpen()) {
        if (!db.open()) return sc::Result<std::vector<domain::HistoryRecord>>(sc::Error(sc::ErrorCode::InternalError, "Failed to open database"));
    }
    
    QSqlQuery query(db);
    QString sql = QString("SELECT * FROM %1 ORDER BY decisionTime DESC").arg(AppConstants::DB_TABLE_HISTORY);
    
    if (!query.exec()) {
        return sc::Result<std::vector<domain::HistoryRecord>>(sc::Error(sc::ErrorCode::InternalError, query.lastError().text().toStdString()));
    }
    
    std::vector<domain::HistoryRecord> records;
    while (query.next()) {
        domain::HistoryRecord record;
        record.setId(query.value("id").toString().toStdString());
        record.setPoiId(query.value("poiId").toString().toStdString());
        record.setPoiName(query.value("poiName").toString().toStdString());
        record.setPoiCategory(query.value("poiCategory").toString().toStdString());
        record.setPoiDistance(query.value("poiDistance").toDouble());
        record.setPoiRating(query.value("poiRating").toDouble());
        record.setPoiAvgPrice(query.value("poiAvgPrice").toDouble());
        record.setDecisionTime(stringToTimePoint(query.value("decisionTime").toString().toStdString()));
        record.setFeedback(static_cast<domain::HistoryRecord::FeedbackType>(query.value("feedback").toInt()));
        records.push_back(record);
    }
    
    return sc::Result<std::vector<domain::HistoryRecord>>(std::move(records));
}

bool HistoryRepository::save(const domain::HistoryRecord& record) {
    QSqlDatabase db = QSqlDatabase::database("history_db");
    if (!db.isOpen()) {
        if (!db.open()) return false;
    }
    
    QSqlQuery query(db);
    QString sql = QString(R"(
        INSERT OR REPLACE INTO %1 
        (id, poiId, poiName, poiCategory, poiDistance, poiRating, poiAvgPrice, decisionTime, feedback)
        VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)
    )").arg(AppConstants::DB_TABLE_HISTORY);
    
    query.prepare(sql);
    query.addBindValue(QString::fromStdString(record.id()));
    query.addBindValue(QString::fromStdString(record.poiId()));
    query.addBindValue(QString::fromStdString(record.poiName()));
    query.addBindValue(QString::fromStdString(record.poiCategory()));
    query.addBindValue(record.poiDistance());
    query.addBindValue(record.poiRating());
    query.addBindValue(record.poiAvgPrice());
    query.addBindValue(QString::fromStdString(timePointToString(record.decisionTime())));
    query.addBindValue(static_cast<int>(record.feedback()));
    
    return query.exec();
}

bool HistoryRepository::remove(const std::string& id) {
    QSqlDatabase db = QSqlDatabase::database("history_db");
    if (!db.isOpen()) {
        if (!db.open()) return false;
    }
    
    QSqlQuery query(db);
    QString sql = QString("DELETE FROM %1 WHERE id = ?").arg(AppConstants::DB_TABLE_HISTORY);
    
    query.prepare(sql);
    query.addBindValue(QString::fromStdString(id));
    
    return query.exec();
}

std::vector<domain::HistoryRecord> HistoryRepository::findByDate(const QDate& date) {
    QSqlDatabase db = QSqlDatabase::database("history_db");
    if (!db.isOpen()) {
        if (!db.open()) return {};
    }
    
    QSqlQuery query(db);
    QString sql = QString(R"(
        SELECT * FROM %1 
        WHERE DATE(decisionTime) = ? 
        ORDER BY decisionTime DESC
    )").arg(AppConstants::DB_TABLE_HISTORY);
    
    query.prepare(sql);
    query.addBindValue(date.toString(Qt::ISODate));
    
    if (!query.exec()) {
        return {};
    }
    
    std::vector<domain::HistoryRecord> records;
    while (query.next()) {
        domain::HistoryRecord record;
        record.setId(query.value("id").toString().toStdString());
        record.setPoiId(query.value("poiId").toString().toStdString());
        record.setPoiName(query.value("poiName").toString().toStdString());
        record.setPoiCategory(query.value("poiCategory").toString().toStdString());
        record.setPoiDistance(query.value("poiDistance").toDouble());
        record.setPoiRating(query.value("poiRating").toDouble());
        record.setPoiAvgPrice(query.value("poiAvgPrice").toDouble());
        record.setDecisionTime(stringToTimePoint(query.value("decisionTime").toString().toStdString()));
        record.setFeedback(static_cast<domain::HistoryRecord::FeedbackType>(query.value("feedback").toInt()));
        records.push_back(record);
    }
    
    return records;
}

bool HistoryRepository::updateFeedback(const std::string& id, domain::HistoryRecord::FeedbackType feedback) {
    QSqlDatabase db = QSqlDatabase::database("history_db");
    if (!db.isOpen()) {
        if (!db.open()) return false;
    }
    
    QSqlQuery query(db);
    QString sql = QString("UPDATE %1 SET feedback = ? WHERE id = ?").arg(AppConstants::DB_TABLE_HISTORY);
    
    query.prepare(sql);
    query.addBindValue(static_cast<int>(feedback));
    query.addBindValue(QString::fromStdString(id));
    
    return query.exec();
}

int HistoryRepository::count() {
    QSqlDatabase db = QSqlDatabase::database("history_db");
    if (!db.isOpen()) {
        if (!db.open()) return 0;
    }
    
    QSqlQuery query(db);
    QString sql = QString("SELECT COUNT(*) FROM %1").arg(AppConstants::DB_TABLE_HISTORY);
    
    if (!query.exec() || !query.next()) {
        return 0;
    }
    
    return query.value(0).toInt();
}

}
}