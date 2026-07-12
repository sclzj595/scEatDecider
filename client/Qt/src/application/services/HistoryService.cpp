#include "HistoryService.h"
#include <QDate>

namespace eatdecider {
namespace application {

HistoryService::HistoryService(QObject* parent) : QObject(parent) {}

void HistoryService::init(const QString& dbPath) {
    m_historyRepository = new infrastructure::HistoryRepository(dbPath);
    m_historyRepository->init();
}

std::vector<domain::HistoryRecord> HistoryService::getAllHistory() {
    if (!m_historyRepository) return {};
    auto result = m_historyRepository->findAll();
    if (result.isOk()) {
        return result.unwrap();
    }
    return {};
}

std::vector<domain::HistoryRecord> HistoryService::getHistoryByDate(const std::string& date) {
    if (!m_historyRepository) return {};
    QDate qDate = QDate::fromString(QString::fromStdString(date), "yyyy-MM-dd");
    return m_historyRepository->findByDate(qDate);
}

bool HistoryService::saveHistoryRecord(const domain::HistoryRecord& record) {
    if (!m_historyRepository) return false;
    return m_historyRepository->save(record);
}

bool HistoryService::submitFeedback(const std::string& recordId, domain::HistoryRecord::FeedbackType feedback) {
    if (!m_historyRepository) return false;
    return m_historyRepository->updateFeedback(recordId, feedback);
}

bool HistoryService::deleteRecord(const std::string& recordId) {
    if (!m_historyRepository) return false;
    return m_historyRepository->remove(recordId);
}

int HistoryService::count() {
    if (!m_historyRepository) return 0;
    return m_historyRepository->count();
}

}
}