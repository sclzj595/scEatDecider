#ifndef HISTORY_SERVICE_H
#define HISTORY_SERVICE_H

#include <QObject>
#include <vector>
#include <string>
#include "../../domain/models/HistoryRecord.h"
#include "../../infrastructure/repository/HistoryRepository.h"
#include "../ports/IHistoryService.h"

namespace eatdecider {
namespace application {

class HistoryService : public QObject, public IHistoryService {
    Q_OBJECT
public:
    explicit HistoryService(QObject* parent = nullptr);
    
    void init(const QString& dbPath);
    
    std::vector<domain::HistoryRecord> getAllHistory() override;
    std::vector<domain::HistoryRecord> getHistoryByDate(const std::string& date) override;
    bool saveHistoryRecord(const domain::HistoryRecord& record) override;
    bool submitFeedback(const std::string& recordId, domain::HistoryRecord::FeedbackType feedback) override;
    bool deleteRecord(const std::string& recordId) override;
    int count() override;

private:
    infrastructure::HistoryRepository* m_historyRepository = nullptr;
};

}
}

#endif