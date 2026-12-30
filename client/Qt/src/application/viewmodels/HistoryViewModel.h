#ifndef HISTORY_VIEW_MODEL_H
#define HISTORY_VIEW_MODEL_H

#include <QString>
#include <QVariantList>
#include <vector>
#include "../../domain/models/HistoryRecord.h"
#include "../services/HistoryService.h"
#include "soul/base/base_view_model.h"

namespace eatdecider {
namespace application {

class HistoryViewModel : public sc::BaseViewModel {
    Q_OBJECT
    Q_PROPERTY(QVariantList historyList READ historyList NOTIFY historyListChanged)
    
public:
    explicit HistoryViewModel(QObject* parent = nullptr);
    explicit HistoryViewModel(HistoryService* service, QObject* parent = nullptr);
    
    void setHistoryService(HistoryService* service);
    
    QVariantList historyList() const;
    std::vector<domain::HistoryRecord> getHistoryRecords() const;
    bool isLoading() const;
    
    Q_INVOKABLE void loadHistory();
    Q_INVOKABLE void submitFeedback(const QString& recordId, int feedbackType);
    Q_INVOKABLE void deleteRecord(const QString& recordId);

signals:
    void historyListChanged();

private:
    HistoryService* m_historyService = nullptr;
    std::vector<domain::HistoryRecord> m_historyRecords;
    
    QVariant recordToVariant(const domain::HistoryRecord& record) const;
};

}
}

#endif