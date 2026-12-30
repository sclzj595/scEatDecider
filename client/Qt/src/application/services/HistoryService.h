#ifndef HISTORYSERVICE_H
#define HISTORYSERVICE_H

#include "IHistoryService.h"
#include "../../infrastructure/http/ApiClient.h"
#include "../../infrastructure/repository/HistoryRepository.h"

namespace eatdecider {
namespace application {

class HistoryService : public IHistoryService {
public:
    HistoryService();
    ~HistoryService() override = default;
    
    void init(const QString& dbPath);

    void getHistory(int page, int limit,
                    std::function<void(bool, const QList<domain::HistoryRecord>&)> callback) override;
    void getHistoryById(const QString& id,
                        std::function<void(bool, const domain::HistoryRecord&)> callback) override;
    void submitFeedback(const QString& historyId, int feedback,
                        std::function<void(bool)> callback) override;
    void addRecord(const domain::HistoryRecord& record,
                   std::function<void(bool)> callback) override;
    void clearHistory(std::function<void(bool)> callback) override;

private:
    infrastructure::ApiClient* m_apiClient = nullptr;
    infrastructure::HistoryRepository* m_repository = nullptr;
};

}
}

#endif