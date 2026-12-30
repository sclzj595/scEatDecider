#include "HistoryService.h"
#include "../../common/utils/Logger.h"
#include "../../infrastructure/repository/SqliteManager.h"

namespace eatdecider {
namespace application {

HistoryService::HistoryService() {}

void HistoryService::init(const QString& dbPath) {
    m_apiClient = new infrastructure::ApiClient("");
    
    auto* sqlite = new SqliteManager();
    sqlite->init(dbPath);
    m_repository = new infrastructure::HistoryRepository(sqlite);
}

void HistoryService::getHistory(int page, int limit,
                               std::function<void(bool, const QList<domain::HistoryRecord>&)> callback)
{
    m_apiClient->getHistory([callback](bool success, const QList<domain::HistoryRecord>& records) {
        callback(success, records);
    });
}

void HistoryService::getHistoryById(const QString& id,
                                   std::function<void(bool, const domain::HistoryRecord&)> callback)
{
    Q_UNUSED(id);
    callback(false, domain::HistoryRecord());
}

void HistoryService::submitFeedback(const QString& historyId, int feedback,
                                   std::function<void(bool)> callback)
{
    m_apiClient->submitFeedback(historyId, static_cast<domain::HistoryRecord::FeedbackType>(feedback), [historyId, feedback, callback](bool success) {
        if (success) {
            LOG_INFO(QString("Submitted feedback %1 for history %2").arg(feedback).arg(historyId));
        } else {
            LOG_ERROR(QString("Failed to submit feedback for history %1").arg(historyId));
        }
        callback(success);
    });
}

void HistoryService::addRecord(const domain::HistoryRecord& record,
                              std::function<void(bool)> callback)
{
    bool success = m_repository->save(record);
    callback(success);
}

void HistoryService::clearHistory(std::function<void(bool)> callback) {
    Q_UNUSED(callback);
}

}
}