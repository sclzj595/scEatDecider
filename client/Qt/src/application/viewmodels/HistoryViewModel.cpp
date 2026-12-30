#include "HistoryViewModel.h"
#include <QDateTime>

namespace eatdecider {
namespace application {

HistoryViewModel::HistoryViewModel(QObject* parent) : sc::BaseViewModel(parent) {}

HistoryViewModel::HistoryViewModel(HistoryService* service, QObject* parent) 
    : sc::BaseViewModel(parent), m_historyService(service) {}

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
    m_historyService->getHistory(1, 20, [this](bool success, const QList<domain::HistoryRecord>& records) {
        if (success) {
            m_historyRecords.clear();
            for (const auto& record : records) {
                m_historyRecords.push_back(record);
            }
        }
        setLoading(false);
        emit historyListChanged();
    });
}

void HistoryViewModel::submitFeedback(const QString& recordId, int feedbackType) {
    if (!m_historyService) {
        emitError("Service not initialized");
        return;
    }
    
    m_historyService->submitFeedback(recordId, feedbackType, [this](bool success) {
        if (success) {
            loadHistory();
        } else {
            emitError("Failed to submit feedback");
        }
    });
}

void HistoryViewModel::deleteRecord(const QString& recordId) {
    emitError("Delete not supported");
}

QVariant HistoryViewModel::recordToVariant(const domain::HistoryRecord& record) const {
    QVariantMap map;
    map["id"] = record.id();
    map["poiId"] = record.poiId();
    map["poiName"] = record.poiName();
    map["category"] = record.category();
    map["distance"] = record.distance();
    map["rating"] = record.rating();
    map["pricePerPerson"] = record.pricePerPerson();
    map["chooseTime"] = record.chooseTime().toString(Qt::ISODate);
    map["feedback"] = static_cast<int>(record.feedback());
    map["address"] = record.location().address();
    return map;
}

}
}