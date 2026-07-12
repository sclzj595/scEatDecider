#include "HistoryViewModel.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

namespace eatdecider {
namespace application {

std::string timePointToString(const std::chrono::system_clock::time_point& tp) {
    auto timeT = std::chrono::system_clock::to_time_t(tp);
    std::tm tm = *std::localtime(&timeT);
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

HistoryViewModel::HistoryViewModel(QObject* parent) : sc::BaseViewModel(parent) {}

void HistoryViewModel::setHistoryService(HistoryService* service) {
    m_historyService = service;
}

QVariantList HistoryViewModel::historyList() const {
    QVariantList list;
    for (const auto& record : m_historyRecords) {
        list.append(recordToVariant(record));
    }
    return list;
}

std::vector<domain::HistoryRecord> HistoryViewModel::getHistoryRecords() const {
    return m_historyRecords;
}

bool HistoryViewModel::isLoading() const {
    return getValue<bool>("isLoading", false);
}

void HistoryViewModel::loadHistory() {
    if (!m_historyService) {
        emitError("Service not initialized");
        return;
    }
    
    setLoading(true);
    m_historyRecords = m_historyService->getAllHistory();
    setLoading(false);
    emit historyListChanged();
}

void HistoryViewModel::submitFeedback(const QString& recordId, int feedbackType) {
    if (!m_historyService) {
        emitError("Service not initialized");
        return;
    }
    
    bool success = m_historyService->submitFeedback(recordId.toStdString(), 
        static_cast<domain::HistoryRecord::FeedbackType>(feedbackType));
    
    if (success) {
        loadHistory();
    } else {
        emitError("Failed to submit feedback");
    }
}

void HistoryViewModel::deleteRecord(const QString& recordId) {
    if (!m_historyService) {
        emitError("Service not initialized");
        return;
    }
    
    bool success = m_historyService->deleteRecord(recordId.toStdString());
    
    if (success) {
        loadHistory();
    } else {
        emitError("Failed to delete record");
    }
}

QVariant HistoryViewModel::recordToVariant(const domain::HistoryRecord& record) const {
    QVariantMap map;
    map["id"] = QString::fromStdString(record.id());
    map["poiId"] = QString::fromStdString(record.poiId());
    map["poiName"] = QString::fromStdString(record.poiName());
    map["poiCategory"] = QString::fromStdString(record.poiCategory());
    map["poiDistance"] = record.poiDistance();
    map["poiRating"] = record.poiRating();
    map["poiAvgPrice"] = record.poiAvgPrice();
    map["decisionTime"] = QString::fromStdString(timePointToString(record.decisionTime()));
    map["feedback"] = static_cast<int>(record.feedback());
    return map;
}

}
}