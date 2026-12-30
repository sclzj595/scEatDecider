#ifndef IHISTORY_SERVICE_H
#define IHISTORY_SERVICE_H

#include "../../domain/models/HistoryRecord.h"
#include <functional>
#include <QString>
#include <QList>

namespace eatdecider {
namespace application {

class IHistoryService {
public:
    virtual ~IHistoryService() = default;
    
    virtual void getHistory(int page, int limit,
                            std::function<void(bool, const QList<domain::HistoryRecord>&)> callback) = 0;
    
    virtual void getHistoryById(const QString& id,
                                std::function<void(bool, const domain::HistoryRecord&)> callback) = 0;
    
    virtual void submitFeedback(const QString& historyId, int feedback,
                                std::function<void(bool)> callback) = 0;
    
    virtual void addRecord(const domain::HistoryRecord& record,
                           std::function<void(bool)> callback) = 0;
    
    virtual void clearHistory(std::function<void(bool)> callback) = 0;
};

}
}

#endif