#ifndef IHISTORYSERVICE_H
#define IHISTORYSERVICE_H

#include <QString>
#include <functional>
#include "HistoryRecord.h"

class IHistoryService
{
public:
    virtual ~IHistoryService() = default;

    virtual void getHistory(std::function<void(bool, const QList<HistoryRecord>&)> callback) = 0;
    virtual void submitFeedback(const QString& historyId, HistoryRecord::FeedbackType feedback,
                               std::function<void(bool)> callback) = 0;
    virtual void saveRecord(const HistoryRecord& record) = 0;
};

#endif // IHISTORYSERVICE_H