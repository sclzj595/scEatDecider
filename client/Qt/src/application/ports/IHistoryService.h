#ifndef IHistoryService_H
#define IHistoryService_H

#include <vector>
#include <string>
#include "../../domain/models/HistoryRecord.h"

namespace eatdecider {
namespace application {

class IHistoryService {
public:
    virtual ~IHistoryService() = default;
    
    virtual std::vector<domain::HistoryRecord> getAllHistory() = 0;
    virtual std::vector<domain::HistoryRecord> getHistoryByDate(const std::string& date) = 0;
    virtual bool saveHistoryRecord(const domain::HistoryRecord& record) = 0;
    virtual bool submitFeedback(const std::string& recordId, domain::HistoryRecord::FeedbackType feedback) = 0;
    virtual bool deleteRecord(const std::string& recordId) = 0;
    virtual int count() = 0;
};

}
}

#endif