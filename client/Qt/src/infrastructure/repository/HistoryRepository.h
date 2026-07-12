#ifndef HISTORY_REPOSITORY_H
#define HISTORY_REPOSITORY_H

#include <vector>
#include <string>
#include <QString>
#include <QDate>
#include "soul/base/base_repository.h"
#include "../../domain/models/HistoryRecord.h"

namespace eatdecider {
namespace infrastructure {

class HistoryRepository : public sc::IRepository<domain::HistoryRecord> {
public:
    HistoryRepository(const QString& dbPath);
    
    bool init();
    sc::Result<domain::HistoryRecord> findById(const std::string& id) override;
    sc::Result<std::vector<domain::HistoryRecord>> findAll() override;
    bool save(const domain::HistoryRecord& record) override;
    bool remove(const std::string& id) override;
    
    std::vector<domain::HistoryRecord> findByDate(const QDate& date);
    bool updateFeedback(const std::string& id, domain::HistoryRecord::FeedbackType feedback);
    int count();

private:
    QString m_dbPath;
};

}
}

#endif